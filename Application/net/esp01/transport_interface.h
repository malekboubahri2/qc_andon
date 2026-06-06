/**
 * @file transport_interface.h
 * @brief Minimal coreMQTT transport-interface shim for the HTTP-only build.
 *
 * The ESP-01 driver (esp01_transport.h) includes "transport_interface.h" — a
 * coreMQTT header. The andon board talks plain HTTP over the driver's TCP layer
 * and does NOT pull in coreMQTT, so this provides just the types the driver
 * references. It is source-compatible with coreMQTT's real header: if you later
 * add coreMQTT to the project, delete this file and let coreMQTT's win on the
 * include path.
 */
#ifndef TRANSPORT_INTERFACE_H
#define TRANSPORT_INTERFACE_H

#include <stdint.h>
#include <stddef.h>

struct NetworkContext;
typedef struct NetworkContext NetworkContext_t;

typedef int32_t (*TransportRecv_t)(NetworkContext_t* pNetworkContext,
                                   void* pBuffer, size_t bytesToRecv);

typedef int32_t (*TransportSend_t)(NetworkContext_t* pNetworkContext,
                                   const void* pBuffer, size_t bytesToSend);

typedef struct TransportOutVector
{
    const void* iov_base;
    size_t      iov_len;
} TransportOutVector_t;

typedef int32_t (*TransportWritev_t)(NetworkContext_t* pNetworkContext,
                                     TransportOutVector_t* pIoVec, size_t ioVecCount);

typedef struct TransportInterface
{
    TransportRecv_t   recv;
    TransportSend_t   send;
    TransportWritev_t writev;
    NetworkContext_t* pNetworkContext;
} TransportInterface_t;

#endif /* TRANSPORT_INTERFACE_H */
