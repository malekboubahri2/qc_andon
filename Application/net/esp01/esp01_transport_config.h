/**
 * @file esp01_transport_config.h
 * @brief Example porting config for the ESP01 coreMQTT transport.
 *
 * Copy this file onto your project's include path. The driver auto-includes it
 * (via __has_include) — you do NOT add it to esp01_transport.h. Override only
 * what your platform needs; every macro has a sane default in the driver header.
 *
 * This example targets an STM32H7 + FreeRTOS (CMSIS-RTOS2) project.
 */
#ifndef ESP01_TRANSPORT_CONFIG_H
#define ESP01_TRANSPORT_CONFIG_H

/* 1. HAL header for your STM32 family. */
#define ESP01_HAL_INCLUDE       "stm32h7xx_hal.h"

/* 2. Yielding delay under an RTOS so the AT-response polling loops don't
 *    busy-block other tasks. Bare-metal projects can omit this (defaults to
 *    HAL_Delay). */
#include "cmsis_os2.h"
#define ESP01_DELAY_MS( ms )    osDelay( ( uint32_t )( ms ) )

/* 3. Route the driver's logs into the shared app_log (NET layer), so the ESP-01
 *    transport shares one format and one set of controls with the rest of the
 *    firmware. Driver ERROR maps to app ERROR, everything else to INFO. */
#include "app_log.h"
#define ESP01_LOG( level, ... )                                            \
    app_log_emit( APP_LAYER_NET,                                           \
                  ( ( level ) <= ESP01_LOG_LEVEL_ERROR ) ? APP_LOG_ERROR   \
                                                         : APP_LOG_INFO,   \
                  __VA_ARGS__ )
#define ESP01_LOG_LEVEL         ESP01_LOG_LEVEL_DEBUG

/* 4. Cortex-M7 D-cache maintenance for the DMA RX buffer is auto-detected from
 *    __DCACHE_PRESENT. Force it on/off only if you know better, e.g. when the
 *    DMA buffer lives in a non-cacheable MPU region: */
/* #define ESP01_USE_DCACHE     0 */

/* 5. Optional buffer / timing overrides (defaults shown). */
/* #define ESP01_RX_RING_SIZE          4096U */
/* #define ESP01_TX_COALESCE_BUF_SIZE  2048U */
/* #define ESP01_WIFI_JOIN_TIMEOUT_MS  30000U */

#endif /* ESP01_TRANSPORT_CONFIG_H */
