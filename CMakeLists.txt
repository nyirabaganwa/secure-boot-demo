cmake_minimum_required(VERSION 3.16)

project(secure_boot_demo
    VERSION 1.0
    LANGUAGES C
)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

find_package(OpenSSL REQUIRED)

add_library(firmware
    src/firmware.c
)

target_include_directories(firmware
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(firmware
    PUBLIC
        OpenSSL::Crypto
)

target_compile_options(firmware
    PRIVATE
        -Wall
        -Wextra
        -Wpedantic
        -Werror
)

enable_testing()

add_executable(firmware_tests
    tests/test_firmware.c
)

target_link_libraries(firmware_tests
    PRIVATE
        firmware
)

add_test(
    NAME firmware_tests
    COMMAND firmware_tests
)
