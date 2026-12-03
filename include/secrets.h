/*
 * Minimal secrets.h stub for OpenOrbis toolchain
 * Provides declarations for PS4 secrets/crypto functionality
 * Original from PS4 SDK / Itemzflow project
 */

#ifndef SECRETS_H
#define SECRETS_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// Secrets/crypto constants
#define SECRETS_KEY_SIZE 32
#define SECRETS_IV_SIZE 16
#define SECRETS_MAX_DATA_SIZE (1024 * 1024)

// Function declarations (stubs)
int secrets_init(void);
void secrets_fini(void);
int secrets_decrypt(const uint8_t* key, const uint8_t* iv, const uint8_t* input, size_t input_len, uint8_t* output, size_t* output_len);
int secrets_encrypt(const uint8_t* key, const uint8_t* iv, const uint8_t* input, size_t input_len, uint8_t* output, size_t* output_len);
int secrets_generate_key(uint8_t* key, size_t key_size);
int secrets_derive_key(const char* passphrase, uint8_t* key, size_t key_size);

// Fake PKG related
int secrets_fpkg_sign(const char* pkg_path, const char* output_path);
int secrets_fpkg_verify(const char* pkg_path);

#ifdef __cplusplus
}
#endif

#endif // SECRETS_H