#ifndef FIRMWARE_H
#define FIRMWARE_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define FIRMWARE_VERSION_MAX 32

typedef struct {
    const uint8_t *image;
    size_t image_size;
    uint32_t version;
    uint8_t signature[32];
} firmware_image_t;

/*
 * Calculate a digest of the firmware image.
 *
 * This project uses a simplified demonstration algorithm.
 * A production implementation should use a standardized
 * cryptographic hash such as SHA-256.
 */
void firmware_calculate_digest(const uint8_t *data,
                               size_t size,
                               uint8_t digest[32]);

/*
 * Verify the firmware image before execution.
 */
bool firmware_verify(const firmware_image_t *firmware,
                     uint32_t minimum_version);

#endif /* FIRMWARE_H */
