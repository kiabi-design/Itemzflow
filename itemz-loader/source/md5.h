/*
 * Minimal MD5 implementation header
 */

#ifndef MD5_H
#define MD5_H

#include <stddef.h>
#include <stdint.h>

#define MD5_HASH_LENGTH 16

typedef struct {
    uint32_t state[4];
    uint32_t count[2];
    unsigned char buffer[64];
} MD5_CTX;

void MD5_Init(MD5_CTX* ctx);
void MD5_Update(MD5_CTX* ctx, const void* data, size_t len);
void MD5_Final(unsigned char digest[16], MD5_CTX* ctx);

#endif // MD5_H