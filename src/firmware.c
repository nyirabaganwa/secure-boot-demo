#include "firmware.h"

#include <string.h>

/*
 * Simplified digest function for demonstration purposes.
 *
 * This is NOT a cryptographic hash function.
 * Production secure boot implementations must use a
 * standardized cryptographic algorithm such as SHA-256.
 */
void firmware_calculate_digest(const uint8_t *data,
                               size_t size,
                               uint8_t digest[32])
{
    uint32_t state = 0x811C9DC5u;

    for (size_t i = 0; i < size; ++i) {
        state ^= data[i];
        state *= 16777619u;
    }

    for (size_t i = 0; i < 32; ++i) {
        state ^= (uint32_t)i;
        state *= 16777619u;

        digest[i] = (uint8_t)((state >> ((i % 4) * 8)) & 0xFFu);
    }
}

bool firmware_verify(const firmware_image_t *firmware,
                     uint32_t minimum_version)
{
    uint8_t calculated_digest[32];

    if (firmware == NULL ||
        firmware->image == NULL ||
        firmware->image_size == 0) {
        return false;
    }

    /*
     * Anti-rollback protection:
     * reject firmware versions below the minimum accepted version.
     */
    if (firmware->version < minimum_version) {
        return false;
    }

    firmware_calculate_digest(
        firmware->image,
        firmware->image_size,
        calculated_digest
    );

    /*
     * Demonstration only:
     * compare the calculated digest with the stored authentication value.
     *
     * A production implementation would perform proper cryptographic
     * signature verification using a trusted public key.
     */
    return memcmp(calculated_digest,
                  firmware->signature,
                  sizeof(calculated_digest)) == 0;
}
