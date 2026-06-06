#ifndef KPI_CLIENT_HPP
#define KPI_CLIENT_HPP

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Start the KPI fetch task.
 *
 * Brings up the ESP-01 + Wi-Fi, logs in once with the station credentials, then
 * polls GET /kpi/board every few seconds, parses the JSON, and pushes each
 * snapshot into the Model (via ModelRef). On any failure it flags the board
 * Offline and backs off. Call once after the RTOS kernel is running.
 *
 * Prerequisites (CubeMX / application):
 *   - configure the ESP-01 USART with DMA on RX (see kpi_config.h KPI_ESP01_UART);
 *   - forward HAL_UARTEx_RxEventCallback() to ESP01_UART_RxEventCallback();
 *   - provision Wi-Fi/server/station config (kpi_config.h, later Octo-SPI).
 */
void KpiClient_start(void);

#ifdef __cplusplus
}
#endif

#endif // KPI_CLIENT_HPP
