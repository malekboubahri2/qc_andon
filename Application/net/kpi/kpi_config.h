#ifndef KPI_CONFIG_H
#define KPI_CONFIG_H

/*
 * KPI client configuration.
 *
 * TODO: provision Wi-Fi + station credentials + server address from Octo-SPI
 * config flash at boot (ADR-020) instead of these build-time defaults. NEVER
 * commit real credentials — override these via build flags for a real device.
 */

/* ── Wi-Fi ──────────────────────────────────────────────────────────────────*/
#ifndef KPI_WIFI_SSID
#define KPI_WIFI_SSID         "QC-PLANT"
#endif
#ifndef KPI_WIFI_PASSWORD
#define KPI_WIFI_PASSWORD     "changeme"
#endif

/* ── Server (the RPi running the stack) ─────────────────────────────────────*/
/* The board talks plain HTTP straight to the FastAPI server (not via Caddy,
 * which redirects HTTP->HTTPS). Expose the server's HTTP port on the LAN. */
#ifndef KPI_SERVER_HOST
#define KPI_SERVER_HOST       "192.168.1.28"
#endif
#ifndef KPI_SERVER_PORT
#define KPI_SERVER_PORT       8000
#endif
#ifndef KPI_BOARD_PATH
#define KPI_BOARD_PATH        "/kpi/board"
#endif

/* ── Station credentials (role `station`) ───────────────────────────────────*/
#ifndef KPI_STATION_USER
#define KPI_STATION_USER      "station@qc.local"
#endif
#ifndef KPI_STATION_PASSWORD
#define KPI_STATION_PASSWORD  "changeme"
#endif

/* ── Timing (ms) ────────────────────────────────────────────────────────────*/
#ifndef KPI_POLL_MS
#define KPI_POLL_MS           2000u   /* keep-alive socket makes 2 s cheap */
#endif
#ifndef KPI_RETRY_MS
#define KPI_RETRY_MS          5000u
#endif
#ifndef KPI_HTTP_READ_TIMEOUT_MS
#define KPI_HTTP_READ_TIMEOUT_MS  8000u
#endif

/* ── Hardware ───────────────────────────────────────────────────────────────*/
/* UART wired to the ESP-01. Configure this USART + DMA-on-RX in CubeMX and
 * forward HAL_UARTEx_RxEventCallback() -> ESP01_UART_RxEventCallback(). */
#ifndef KPI_ESP01_UART
#define KPI_ESP01_UART        huart2
#endif

/* ── Buffers ────────────────────────────────────────────────────────────────*/
#ifndef KPI_HTTP_BUF_SIZE
#define KPI_HTTP_BUF_SIZE     2048u   /* must hold the largest HTTP response */
#endif
#ifndef KPI_TOKEN_SIZE
#define KPI_TOKEN_SIZE        600u    /* cached JWT */
#endif

#endif /* KPI_CONFIG_H */
