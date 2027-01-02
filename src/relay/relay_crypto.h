#ifndef RELAY_CRYPTO_H
#define RELAY_CRYPTO_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define RELAY_SECRET_SIZE 16U

/* Bytes that nobody can guess, from the system. Returns zero if it has none. */
int relay_random(void *bytes, size_t size);
/* SipHash-2-4. Without the secret, nobody can calculate it or find the secret. */
uint64_t relay_hash(const uint8_t *secret, const uint8_t *data, size_t size);

#ifdef __cplusplus
}
#endif

#endif
