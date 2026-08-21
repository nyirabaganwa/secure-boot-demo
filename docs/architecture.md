# Secure Boot Demo — Architecture

## 1. Purpose

This project demonstrates the main software concepts behind a secure boot process for an embedded system.

The bootloader is responsible for validating a firmware image before allowing it to execute.

The demonstration focuses on:

* Firmware integrity
* Firmware authentication concepts
* Secure boot flow
* Anti-rollback protection
* Cryptographic verification
* Security-oriented testing

## 2. Secure Boot Flow

```text
                    +----------------------+
                    |   Firmware Image     |
                    |                      |
                    |  Code                |
                    |  Version             |
                    |  Authentication Data |
                    +----------+-----------+
                               |
                               v
                    +----------------------+
                    |   Input Validation   |
                    +----------+-----------+
                               |
                               v
                    +----------------------+
                    |   Version Check      |
                    |   Anti-Rollback      |
                    +----------+-----------+
                               |
                               v
                    +----------------------+
                    |   SHA-256 Digest     |
                    |   Integrity Check     |
                    +----------+-----------+
                               |
                               v
                    +----------------------+
                    | Authentication       |
                    | Verification         |
                    +----------+-----------+
                               |
                    +----------+----------+
                    |                     |
                  VALID                 INVALID
                    |                     |
                    v                     v
             +-------------+       +-------------+
             | Boot / Run  |       | Reject      |
             | Firmware    |       | Firmware    |
             +-------------+       +-------------+
```

## 3. Firmware Image

The firmware image is represented by the `firmware_image_t` structure.

It contains:

* Firmware image data
* Image size
* Firmware version
* Authentication data

The version number is used to demonstrate anti-rollback protection.

## 4. Integrity Verification

The firmware image is processed using SHA-256.

The resulting digest provides a fixed-size representation of the firmware contents.

If the firmware is modified, the calculated digest changes and the image should no longer be accepted.

## 5. Anti-Rollback Protection

The bootloader compares the firmware version against a minimum accepted security version.

For example:

| Firmware | Minimum Version | Result |
| -------- | --------------: | ------ |
| 1        |               1 | Accept |
| 2        |               1 | Accept |
| 3        |               2 | Accept |
| 1        |               2 | Reject |

This prevents an attacker from intentionally installing an older firmware image containing a known security vulnerability.

## 6. Authentication Model

The current implementation uses the SHA-256 digest as a simplified authentication mechanism for demonstration purposes.

This is intentionally not presented as a production secure-boot implementation.

The planned production-oriented architecture is:

```text
Firmware Image
      |
      v
SHA-256 Digest
      |
      v
Digital Signature
      |
      v
Trusted Public Key
      |
      v
Signature Verification
      |
      v
Boot / Reject
```

A future implementation will replace the simplified digest comparison with standard public-key signature verification.

## 7. Trust Model

A production secure-boot system requires a hardware- or firmware-protected trust anchor.

A typical architecture includes:

* Immutable boot code
* Trusted public key or key hash
* Secure key storage
* Firmware signature verification
* Anti-rollback state
* Protected boot configuration

The trust anchor must not be replaceable by an untrusted firmware image.

## 8. Security Properties

The design aims to provide:

### Integrity

Detect unauthorized modification of the firmware image.

### Authenticity

Ensure that firmware originates from an authorized signing authority.

### Anti-Rollback

Prevent installation of firmware versions below the minimum accepted security level.

### Fail-Safe Boot

Reject firmware when validation fails rather than executing untrusted code.

## 9. Limitations

This project is an educational demonstration.

It does not currently implement:

* Hardware-backed key storage
* A hardware Root of Trust
* Secure key provisioning
* Production-grade signature verification
* Secure flash programming
* Fault-injection protection
* Side-channel countermeasures
* Secure recovery mechanisms

These limitations are intentionally documented to distinguish the demonstration from a production secure-boot implementation.

## 10. Future Improvements

Planned improvements include:

1. Public-key digital signature verification
2. Trusted key handling
3. Secure firmware metadata
4. Stronger anti-rollback mechanisms
5. Additional negative security tests
6. Automated static analysis
7. Code coverage reporting
8. Security-focused CI checks
