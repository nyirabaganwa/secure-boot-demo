#include "firmware.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

static void test_digest_is_deterministic(void)
{
    const uint8_t image[] = {
        0x10, 0x20, 0x30, 0x40
    };

    uint8_t digest1[FIRMWARE_DIGEST_SIZE];
    uint8_t digest2[FIRMWARE_DIGEST_SIZE];

    assert(firmware_calculate_digest(
        image,
        sizeof(image),
        digest1));

    assert(firmware_calculate_digest(
        image,
        sizeof(image),
        digest2));

    assert(memcmp(
        digest1,
        digest2,
        FIRMWARE_DIGEST_SIZE) == 0);
}

static void test_valid_firmware(void)
{
    const uint8_t image[] = {
        0x10, 0x20, 0x30, 0x40
    };

    uint8_t digest[FIRMWARE_DIGEST_SIZE];

    assert(firmware_calculate_digest(
        image,
        sizeof(image),
        digest));

    firmware_image_t firmware = {
        .image = image,
        .image_size = sizeof(image),
        .version = 2
    };

    memcpy(
        firmware.signature,
        digest,
        FIRMWARE_DIGEST_SIZE);

    assert(firmware_verify(&firmware, 1) == true);
}

static void test_modified_firmware_is_rejected(void)
{
    const uint8_t image[] = {
        0x10, 0x20, 0x30, 0x40
    };

    const uint8_t modified_image[] = {
        0x10, 0x20, 0x30, 0x41
    };

    uint8_t digest[FIRMWARE_DIGEST_SIZE];

    assert(firmware_calculate_digest(
        image,
        sizeof(image),
        digest));

    firmware_image_t firmware = {
        .image = modified_image,
        .image_size = sizeof(modified_image),
        .version = 2
    };

    memcpy(
        firmware.signature,
        digest,
        FIRMWARE_DIGEST_SIZE);

    assert(firmware_verify(&firmware, 1) == false);
}

static void test_rollback_is_rejected(void)
{
    const uint8_t image[] = {
        0x10, 0x20, 0x30, 0x40
    };

    uint8_t digest[FIRMWARE_DIGEST_SIZE];

    assert(firmware_calculate_digest(
        image,
        sizeof(image),
        digest));

    firmware_image_t firmware = {
        .image = image,
        .image_size = sizeof(image),
        .version = 1
    };

    memcpy(
        firmware.signature,
        digest,
        FIRMWARE_DIGEST_SIZE);

    assert(firmware_verify(&firmware, 2) == false);
}

static void test_null_firmware_is_rejected(void)
{
    assert(firmware_verify(NULL, 1) == false);
}

static void test_null_image_is_rejected(void)
{
    firmware_image_t firmware = {
        .image = NULL,
        .image_size = 10,
        .version = 1
    };

    assert(firmware_verify(&firmware, 1) == false);
}

static void test_empty_image_is_rejected(void)
{
    const uint8_t image[] = {
        0x10, 0x20
    };

    firmware_image_t firmware = {
        .image = image,
        .image_size = 0,
        .version = 1
    };

    assert(firmware_verify(&firmware, 1) == false);
}

static void test_null_digest_arguments_are_rejected(void)
{
    const uint8_t image[] = {
        0x10, 0x20
    };

    uint8_t digest[FIRMWARE_DIGEST_SIZE];

    assert(firmware_calculate_digest(
        NULL,
        sizeof(image),
        digest) == false);

    assert(firmware_calculate_digest(
        image,
        sizeof(image),
        NULL) == false);
}

int main(void)
{
    test_digest_is_deterministic();
    test_valid_firmware();
    test_modified_firmware_is_rejected();
    test_rollback_is_rejected();
    test_null_firmware_is_rejected();
    test_null_image_is_rejected();
    test_empty_image_is_rejected();
    test_null_digest_arguments_are_rejected();

    printf("All firmware verification tests passed.\n");

    return 0;
}
