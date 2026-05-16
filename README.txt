# C++ Crypto Vault

**A minimal, educational toy project to explore cryptography in modern C++**

> ⚠️ **Disclaimer:** This is an experimental student project built for learning purposes only. It has not been audited. **Do not use this to encrypt actual sensitive data!**

## Overview
A simple command-line tool that demonstrates how to securely encrypt files using the `libsodium` library. 

**Core concepts explored:**
* **Key Derivation:** Using **Argon2id** with random salts.
* **Authenticated Encryption:** Using **XChaCha20-Poly1305** to protect against tampering.

## Build Instructions (Ubuntu / Debian)

Ensure you have a C++20 compatible compiler, CMake, and the libsodium development headers installed.

```bash
# 1. Install dependencies
sudo apt install build-essential cmake libsodium-dev

# 2. Build the project
mkdir build && cd build
cmake ..
make

# 3. Run
./crypto_vault