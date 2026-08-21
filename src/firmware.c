#include "firmware.h"

#include <openssl/evp.h>
#include <string.h>

bool firmware_calculate_digest(const uint8_t *data,
                               size_t size,
                               uint8_t digest[FIRMWARE_DIGEST_SIZE])
{
    EVP_MD_CTX *ctx;
    unsigned int digest_length = 0;
    bool success = false;

    if (data == NULL || digest == NULL) {
        return false;
    }

    ctx = EVP_MD_CTX_new();

    if (ctx == NULL) {
        return false;
    }

    if (EVP_DigestInit_ex(ctx, EVP_sha256(), NULL) != 1) {
        goto cleanup;
    }

    if (EVP_DigestUpdate(ctx, data, size) != 1) {
        goto cleanup;
    }

    if (EVP_DigestFinal_ex(ctx, digest, &digest_length) != 1) {
        goto cleanup;
    }

    success = (digest_length == FIRMWARE_DIGEST_SIZE);

cleanup:
    EVP_MD_CTX_free(ctx);
    return success;
}

bool firmware_verify(const firmware_image_t *firmware,
                     uint32_t minimum_version)
{
    uint8_t calculated_digest[FIRMWARE_DIGEST_SIZE];

    if (firmware == NULL ||
        firmware->image == NULL ||
        firmware->image_size == 0) {
        return false;
    }

    /* Anti-rollback protection. */
    if (firmware->version < minimum_version) {
        return false;
    }

    if (!firmware_calculate_digest(
            firmware->image,
            firmware->image_size,
            calculated_digest)) {
        return false;
    }

    /*
     * Demonstration authentication model:
     * compare the calculated SHA-256 digest with the stored value.
     *
     * A production secure-boot implementation would normally
     * verify a digital signature using a trusted public key.
     */
    return memcmp(calculated_digest,
                  firmware->signature,
                  FIRMWARE_DIGEST_SIZE) == 0;
}
