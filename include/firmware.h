#ifndef FIRMWARE_H
#define FIRMWARE_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define FIRMWARE_DIGEST_SIZE 32

typedef struct {
    const uint8_t *image;
    size_t image_size;
    uint32_t version;
    uint8_t signature[FIRMWARE_DIGEST_SIZE];
} firmware_image_t;

/*
 * Calculate the SHA-256 digest of a firmware image.
 */
bool firmware_calculate_digest(const uint8_t *data,
                               size_t size,
                               uint8_t digest[FIRMWARE_DIGEST_SIZE]);

/*
 * Verify firmware integrity and minimum security version.
 */
bool firmware_verify(const firmware_image_t *firmware,
                     uint32_t minimum_version);

#endif /* FIRMWARE_H */
