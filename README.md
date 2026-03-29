# File Hash Checker

![C](https://img.shields.io/badge/-C-A8B9CC?style=flat-square&logo=c&logoColor=black)
![OpenSSL](https://img.shields.io/badge/-OpenSSL-721412?style=flat-square&logo=openssl&logoColor=white)
![Linux](https://img.shields.io/badge/-Linux-FCC624?style=flat-square&logo=linux&logoColor=black)

A CLI tool written in C to verify file integrity using MD5 or SHA-1. Computes the hash of any file using the OpenSSL EVP API and compares it against a reference hash — useful for verifying downloads, detecting tampering, or validating file transfers.

---

## Build & run

**Requirements:** Linux, GCC, OpenSSL development headers

```bash
# Install OpenSSL headers if needed
sudo apt install libssl-dev

git clone https://github.com/YOURPSEUDO/file-hash-checker
cd file-hash-checker
make
./hashcheck
```

**Example session:**
```
Entrez le fichier dont vous voulez calculer le hash :
> kali-linux-2024.iso

Avec quel type de hash voulez-vous comparer, choisissez le bon numéro: MD5 [1]  SHA-1 [2]
> 1

Entrez le hash de comparaison :
> d8a3f56e2b1c4790aef0e51c9b2d3a17

Hash calculé  : d8a3f56e2b1c4790aef0e51c9b2d3a17
Hash identique ✓
```

---

## How it works

The tool reads the target file in **4096-byte chunks** and feeds them incrementally into an OpenSSL digest context — meaning it can handle files of any size without loading them entirely into memory.

```
File on disk
    │
    ▼  fread() — 4096 bytes at a time
EVP_DigestUpdate()  ← accumulates hash state
    │
    ▼
EVP_DigestFinal_ex()  ← produces raw bytes
    │
    ▼
to_hex()  ← converts to lowercase hex string
    │
    ▼
strcmp() vs reference hash
```

**Algorithm selection:**
- `[1]` MD5 → 128-bit digest, 32 hex characters
- `[2]` SHA-1 → 160-bit digest, 40 hex characters

---

## Why EVP and not MD5() directly?

OpenSSL provides two APIs: the legacy direct functions (`MD5()`, `SHA1()`) and the modern **EVP (Envelope) API** (`EVP_DigestInit`, `EVP_DigestUpdate`, `EVP_DigestFinal`).

This project uses EVP because:
- It is **algorithm-agnostic** — swapping MD5 for SHA-256 or SHA-3 requires changing one argument, not rewriting the hashing logic
- It supports **streaming** — files are processed chunk by chunk, so memory usage stays constant regardless of file size
- It is the API recommended by OpenSSL for all new code — the direct functions are considered legacy

---

## A note on MD5 and SHA-1

Neither MD5 nor SHA-1 should be used for **security-critical** applications (password hashing, digital signatures) — both have known collision vulnerabilities. This tool uses them for **file integrity verification**, which is their appropriate use case: detecting accidental corruption or verifying a download matches a published checksum. Distributors that still publish MD5/SHA-1 checksums (many Linux distros, software vendors) do so for this purpose.

For tamper detection in adversarial contexts, SHA-256 is the correct choice.

---

## What I learned

- How the OpenSSL EVP API abstracts cryptographic algorithms behind a unified interface
- Streaming hash computation — why processing in chunks matters for large files
- The difference between collision resistance and integrity verification, and why MD5/SHA-1 are still valid for the latter
- Proper use of `fopen` in binary mode (`"rb"`) to avoid newline translation corrupting the hash on Windows-adjacent systems