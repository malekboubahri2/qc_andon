#include "kpi_client.hpp"
#include "kpi_config.h"
#include "board_json.hpp"
#include "esp01_transport.h"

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

/* Open the TCP connection, send a prepared request, read the whole response into
 * httpBuf. Returns the HTTP status code (or -1) and points body/bodyLen at the
 * payload inside httpBuf. */
int httpTxn(const char* request, int reqLen, const char** body, int* bodyLen)
{
    *body = 0;
    *bodyLen = 0;

    if (ESP01_Connect(&ctx, KPI_SERVER_HOST, (uint16_t)KPI_SERVER_PORT) != ESP01_SUCCESS)
    {
        return -1;
    }
    if (esp01_send(&ctx, request, (size_t)reqLen) < 0)
    {
        ESP01_Disconnect(&ctx);
        return -1;
    }

    int total = 0;
    uint32_t start = HAL_GetTick();
    while (((uint32_t)(HAL_GetTick() - start) < KPI_HTTP_READ_TIMEOUT_MS) &&
           (total < (int)KPI_HTTP_BUF_SIZE - 1))
    {
        int32_t n = esp01_recv(&ctx, &httpBuf[total], (size_t)((int)KPI_HTTP_BUF_SIZE - 1 - total));
        if (n > 0)
        {
            total += (int)n;
            start = HAL_GetTick();
        }
        else if (n < 0)
        {
            break; // server closed the connection (Connection: close)
        }
        else
        {
            osDelay(5);
        }
    }
    ESP01_Disconnect(&ctx);

    httpBuf[total] = '\0';
    if (total < 12)
    {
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
    return status;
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
                        "Connection: close\r\n\r\n%s",
                        KPI_SERVER_HOST, blen, reqBody);

    const char* body;
    int bodyLen;
    int status = httpTxn(req, rlen, &body, &bodyLen);
    if (status != 200 || body == 0)
    {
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
                        "Connection: close\r\n\r\n",
                        KPI_BOARD_PATH, KPI_SERVER_HOST, token);

    const char* body;
    int bodyLen;
    int status = httpTxn(req, rlen, &body, &bodyLen);

    if (status == 401)
    {
        haveToken = false; // token expired/invalid — re-login next round
        return false;
    }
    if (status != 200 || body == 0)
    {
        return false;
    }

    BoardSnapshot snap;
    if (!board_json_parse(body, bodyLen, snap))
    {
        return false;
    }
    submitSnapshot(snap);
    return true;
}

void kpiThread(void* arg)
{
    (void)arg;

    while (ESP01_Init(&ctx, &KPI_ESP01_UART) != ESP01_SUCCESS)
    {
        signalLinkLost();
        osDelay(KPI_RETRY_MS);
    }

    while (ESP01_WifiConnect(KPI_WIFI_SSID, KPI_WIFI_PASSWORD) != ESP01_SUCCESS)
    {
        signalLinkLost();
        osDelay(KPI_RETRY_MS);
    }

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
