#include "kpi_client.hpp"
#include "kpi_config.h"
#include "board_json.hpp"
#include "esp01_transport.h"
#include "app_log.h"

#include <gui/model/Model.hpp>
#include <gui/model/ModelRef.hpp>
#include <gui/common/BoardTypes.hpp>

#include "cmsis_os2.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* UART wired to the ESP-01 (configured in CubeMX). */
extern UART_HandleTypeDef KPI_ESP01_UART;

namespace
{

NetworkContext_t ctx;
char  httpBuf[KPI_HTTP_BUF_SIZE];
char  token[KPI_TOKEN_SIZE];
bool  haveToken = false;
bool  connected = false;   // kept-alive TCP socket reused across polls

void submitSnapshot(const BoardSnapshot& s)
{
    Model* m = ModelRef::get();
    if (m != 0)
    {
        m->submitBoard(s);
    }
}

void signalLinkLost(void)
{
    Model* m = ModelRef::get();
    if (m != 0)
    {
        m->submitLinkLost();
    }
}

void dropConnection(void)
{
    if (connected)
    {
        ESP01_Disconnect(&ctx);
        connected = false;
    }
}

/* Find "Content-Length" (case-insensitive) in the header block [buf,buf+len) and
 * return its value, or -1 if absent. */
int parseContentLength(const char* buf, int headerLen)
{
    static const char key[] = "content-length:";
    const int klen = (int)sizeof(key) - 1;
    for (int i = 0; i + klen <= headerLen; ++i)
    {
        int j = 0;
        for (; j < klen; ++j)
        {
            char c = buf[i + j];
            if (c >= 'A' && c <= 'Z') { c = (char)(c - 'A' + 'a'); }
            if (c != key[j]) { break; }
        }
        if (j == klen)
        {
            int k = i + klen;
            while (k < headerLen && (buf[k] == ' ' || buf[k] == '\t')) { ++k; }
            int v = 0;
            bool any = false;
            while (k < headerLen && buf[k] >= '0' && buf[k] <= '9')
            {
                v = v * 10 + (buf[k] - '0');
                ++k;
                any = true;
            }
            return any ? v : -1;
        }
    }
    return -1;
}

/* Send a prepared request over the kept-alive TCP socket (opening it if needed)
 * and read the response into httpBuf. With HTTP keep-alive the server does NOT
 * close the socket, so we stop once Content-Length body bytes have arrived
 * instead of waiting for a close — that's what removes the per-poll AT+CIPSTART.
 * The socket is reused across polls; a stale one (closed on the server's idle
 * timeout) is detected and transparently reconnected once. Returns the HTTP
 * status (or -1) and points body/bodyLen at the payload inside httpBuf. */
int httpTxn(const char* request, int reqLen, const char** body, int* bodyLen)
{
    *body = 0;
    *bodyLen = 0;

    for (int attempt = 0; attempt < 2; ++attempt)
    {
        if (!connected)
        {
            if (ESP01_Connect(&ctx, KPI_SERVER_HOST, (uint16_t)KPI_SERVER_PORT) != ESP01_SUCCESS)
            {
                return -1;  // can't open the socket — let the caller back off
            }
            connected = true;
        }

        if (esp01_send(&ctx, request, (size_t)reqLen) < 0)
        {
            dropConnection();
            continue;       // stale kept-alive socket? reconnect and retry once
        }

        int total      = 0;
        int headerLen  = -1;    // bytes up to and incl. the blank header line
        int contentLen = -1;    // body length once the headers are parsed
        bool closed    = false;
        uint32_t start = HAL_GetTick();

        for (;;)
        {
            if (headerLen >= 0 && contentLen >= 0 &&
                (total - headerLen) >= contentLen)
            {
                break;          // whole declared body in hand — don't await a close
            }
            if ((uint32_t)(HAL_GetTick() - start) >= KPI_HTTP_READ_TIMEOUT_MS) { break; }
            if (total >= (int)KPI_HTTP_BUF_SIZE - 1) { break; }

            int32_t n = esp01_recv(&ctx, &httpBuf[total],
                                   (size_t)((int)KPI_HTTP_BUF_SIZE - 1 - total));
            if (n > 0)
            {
                total += (int)n;
                start = HAL_GetTick();
                if (headerLen < 0)
                {
                    httpBuf[total] = '\0';
                    const char* sep = strstr(httpBuf, "\r\n\r\n");
                    if (sep != 0)
                    {
                        headerLen  = (int)((sep + 4) - httpBuf);
                        contentLen = parseContentLength(httpBuf, headerLen);
                        // No Content-Length (not expected for our JSON) leaves
                        // contentLen < 0, so we fall back to read-until-close.
                    }
                }
            }
            else if (n < 0)
            {
                closed = true;  // server closed the socket
                break;
            }
            else
            {
                osDelay(5);
            }
        }

        if (closed) { dropConnection(); }

        httpBuf[total] = '\0';
        if (total < 12)
        {
            dropConnection();           // nothing usable — likely a dead socket
            if (attempt == 0) { continue; }  // reconnect and try once more
            return -1;
        }

        int status = 0;
        const char* sp = strchr(httpBuf, ' ');
        if (sp != 0)
        {
            status = atoi(sp + 1);
        }

        const char* sep = strstr(httpBuf, "\r\n\r\n");
        if (sep != 0)
        {
            *body = sep + 4;
            *bodyLen = total - (int)((sep + 4) - httpBuf);
        }
        return status;          // socket stays open for the next poll
    }
    return -1;
}

/* POST /auth/login with the station credentials; cache the JWT. */
bool login(void)
{
    char reqBody[160];
    int blen = snprintf(reqBody, sizeof(reqBody),
                        "{\"email\":\"%s\",\"password\":\"%s\"}",
                        KPI_STATION_USER, KPI_STATION_PASSWORD);

    char req[512];
    int rlen = snprintf(req, sizeof(req),
                        "POST /auth/login HTTP/1.1\r\n"
                        "Host: %s\r\n"
                        "Content-Type: application/json\r\n"
                        "Content-Length: %d\r\n"
                        "Connection: keep-alive\r\n\r\n%s",
                        KPI_SERVER_HOST, blen, reqBody);

    const char* body;
    int bodyLen;
    int status = httpTxn(req, rlen, &body, &bodyLen);
    if (status != 200 || body == 0)
    {
        LOG_WARN(APP_LAYER_KPI, "login failed (status %d)\n", status);
        return false;
    }

    const char* t = strstr(body, "\"access_token\"");
    if (t == 0) { return false; }
    t = strchr(t, ':');  if (t == 0) { return false; }
    t = strchr(t, '"');  if (t == 0) { return false; }
    ++t; // first char of the token value

    int i = 0;
    while (t[i] != '\0' && t[i] != '"' && i < (int)KPI_TOKEN_SIZE - 1)
    {
        token[i] = t[i];
        ++i;
    }
    token[i] = '\0';
    haveToken = (i > 0);
    if (haveToken) { LOG_INFO(APP_LAYER_KPI, "logged in\n"); }
    else           { LOG_WARN(APP_LAYER_KPI, "login response had no token\n"); }
    return haveToken;
}

/* GET /kpi/board with the cached token; parse and publish. */
bool fetchBoard(void)
{
    char req[768];
    int rlen = snprintf(req, sizeof(req),
                        "GET %s HTTP/1.1\r\n"
                        "Host: %s\r\n"
                        "Authorization: Bearer %s\r\n"
                        "Connection: keep-alive\r\n\r\n",
                        KPI_BOARD_PATH, KPI_SERVER_HOST, token);

    const char* body;
    int bodyLen;
    int status = httpTxn(req, rlen, &body, &bodyLen);

    if (status == 401)
    {
        LOG_WARN(APP_LAYER_KPI, "board 401 - re-login\n");
        haveToken = false; // token expired/invalid — re-login next round
        return false;
    }
    if (status != 200 || body == 0)
    {
        LOG_WARN(APP_LAYER_KPI, "board fetch failed (status %d)\n", status);
        return false;
    }

    BoardSnapshot snap;
    if (!board_json_parse(body, bodyLen, snap))
    {
        LOG_ERR(APP_LAYER_KPI, "board json parse failed (%d bytes)\n", bodyLen);
        return false;
    }
    submitSnapshot(snap);
    LOG_INFO(APP_LAYER_KPI, "board ok: nc=%d.%d%%, %d products, %d defects\n",
             (int)(snap.ncRateX10 / 10), (int)(snap.ncRateX10 % 10),
             (int)snap.productCount, (int)snap.defectCount);
    return true;
}

void kpiThread(void* arg)
{
    (void)arg;

    LOG_INFO(APP_LAYER_KPI, "task started\n");

    while (ESP01_Init(&ctx, &KPI_ESP01_UART) != ESP01_SUCCESS)
    {
        LOG_ERR(APP_LAYER_KPI, "ESP-01 init failed, retrying\n");
        signalLinkLost();
        osDelay(KPI_RETRY_MS);
    }

    LOG_INFO(APP_LAYER_KPI, "joining wifi '%s'\n", KPI_WIFI_SSID);
    while (ESP01_WifiConnect(KPI_WIFI_SSID, KPI_WIFI_PASSWORD) != ESP01_SUCCESS)
    {
        LOG_ERR(APP_LAYER_KPI, "wifi join failed, retrying\n");
        signalLinkLost();
        osDelay(KPI_RETRY_MS);
    }
    LOG_INFO(APP_LAYER_KPI, "wifi up; polling %s:%d%s\n",
             KPI_SERVER_HOST, (int)KPI_SERVER_PORT, KPI_BOARD_PATH);

    for (;;)
    {
        bool ok = false;

        if (!haveToken)
        {
            login();
        }
        if (haveToken)
        {
            ok = fetchBoard();
        }

        if (ok)
        {
            osDelay(KPI_POLL_MS);
        }
        else
        {
            signalLinkLost();
            osDelay(KPI_RETRY_MS);
        }
    }
}

} // namespace

extern "C" void KpiClient_start(void)
{
    static const osThreadAttr_t attr =
    {
        "kpiClient",        // name
        osThreadDetached,   // attr_bits
        NULL,               // cb_mem
        0,                  // cb_size
        NULL,               // stack_mem
        4096,               // stack_size (bytes)
        osPriorityNormal,   // priority
        0,                  // tz_module
        0                   // reserved
    };
    osThreadNew(kpiThread, NULL, &attr);
}
