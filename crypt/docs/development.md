# Architecture, tests and origin

## Source layout

`crypt/__init__.tg` re-exports the public functions of `unixcrypt`, which holds the implementation: one file per scheme, plus Blowfish and the base64 alphabets. The file-by-file list is in [MODULE_MAP.md](../MODULE_MAP.md).

- The directory `unixcrypt/` stays at the repository root because it is a declared import of released versions.
- The four Blowfish S-boxes live in one `list[int]` of 1024 words and each block goes through a two-word list, so the key-schedule steps of bcrypt allocate nothing.
- sha-crypt and md5-crypt stream through `sha2.Hasher` and `md5`, reused from round to round in the main loop.

## Tests

With `tigr-sha256` and `tigr-yescrypt` next to the checkout (or given with `-Sha256` and `-Yescrypt`):

```sh
powershell -NoProfile -ExecutionPolicy Bypass -File tests/run_tests.ps1 -Daomai path\to\daomai.exe
```

`tests/test_crypt.tg` makes 686 checks: Drepper's published sha-crypt vectors, 225 vectors made with glibc/libxcrypt `crypt_r` (`tests/vectors/glibc.txt`), verification and rejection, bad settings, `gen_setting`, bcrypt base64 normalisation and the 72-byte rule.

The script builds for the host. For Linux, add `--target=linux` to a `daomai build` of the test file and run the result from the repository root.

## Cross-checks

Not part of the test run.

- `tests/generators/c/crypt_gen.c` writes the vector file with the system `crypt(3)` (gcc, Debian).
- `tests/generators/rust` (`cargo run --release -- ../../vectors/glibc.txt`), Rust `pwhash` 1.0.0: 177 agree, 0 differ, 48 skipped (yescrypt, and bcrypt passwords that are not UTF-8 or over 72 bytes).
- `tests/generators/go` (`go run . ../../vectors/glibc.txt`), Go `github.com/GehirnInc/crypt`, `golang.org/x/crypto/bcrypt` and `openwall/yescrypt-go`: 195 agree, 18 differ, 12 skipped (bcrypt over 72 bytes). All differences are sha-crypt with `rounds=1000`, where GehirnInc/crypt gives a different string from glibc; this was not investigated further.

## Origin

Implemented from the specifications: Drepper, "Unix crypt using SHA-256 and SHA-512" (sha-crypt); Poul-Henning Kamp's md5-crypt algorithm; Provos and Mazieres, "A Future-Adaptable Password Scheme" (bcrypt). Behaviour was compared with glibc/libxcrypt and with these libraries; no code was copied from them:

- Rust [`pwhash`](https://github.com/inejge/pwhash) 1.0.0 (MIT), `sha-crypt` 0.6.0 (MIT OR Apache-2.0, RustCrypto password-hashes), [`bcrypt`](https://github.com/Keats/rust-bcrypt) 0.19.3 (MIT).
- Go `github.com/GehirnInc/crypt` (BSD-2-Clause) and `golang.org/x/crypto/bcrypt`.

**Copied data:** the Blowfish initial P-array and S-boxes (digits of pi) in `unixcrypt/_bf_tables.tg` come from `golang.org/x/crypto` v0.61.0 `blowfish/const.go` (BSD-3-Clause, Copyright The Go Authors); the licence text is in [LICENSE-UPSTREAM](../LICENSE-UPSTREAM). The key schedule follows the structure of the same package.
