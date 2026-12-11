# tigr-crypt

Unix `crypt(3)` password hash strings for Tigr, the formats an operating system's login code reads from `/etc/shadow`: md5-crypt, sha256-crypt, sha512-crypt, bcrypt and yescrypt, with constant-time verification and salt generation from caller-supplied bytes.

## Capabilities

Install in the consumer project directory (`daomai install` does not fetch dependencies, so list them):

```sh
daomai install tigr-sha256-0.3.0
daomai install tigr-yescrypt-0.2.0
daomai install tigr-crypt
```

Import name: `unixcrypt`. Dependencies: `tigr-sha256` (md5, sha2, subtle) and `tigr-yescrypt` (for `$y$`). Verified targets: Windows x64 and Linux x64 (native build, run in WSL Debian).

| Task | Public API | Source owner |
| --- | --- | --- |
| Hash a password with a setting or an existing hash string | `crypt(password, setting)`, `crypt_text(str, setting)` | `unixcrypt/__init__.tg` |
| Check a password against a stored string (constant-time compare) | `verify(password, stored)`, `verify_text(str, stored)`, `ct_equal_str(a, b)` | `unixcrypt/__init__.tg` |
| Which scheme is a string | `scheme_of(s)` returns `md5`, `sha256`, `sha512`, `bcrypt`, `yescrypt` or `unknown` | `unixcrypt/__init__.tg` |
| Make a setting from random bytes the caller supplies | `gen_setting(scheme, cost, random_bytes)` | `unixcrypt/__init__.tg` |
| md5-crypt `$1$` | `unixcrypt._md5crypt.md5_crypt` | `unixcrypt/_md5crypt.tg` |
| sha256-crypt `$5$`, sha512-crypt `$6$` (with `rounds=`) | `unixcrypt._shacrypt.sha_crypt` | `unixcrypt/_shacrypt.tg` |
| bcrypt `$2a$ $2b$ $2y$` | `unixcrypt._bcrypt.bcrypt_crypt` | `unixcrypt/_bcrypt.tg`, `_blowfish.tg` |
| yescrypt `$y$` (flavor `j`, p = 1) | through `tigr-yescrypt` | `tigr-yescrypt` |

Passwords are byte lists (`list[int]`, 0..255); the `_text` variants hash the UTF-8 bytes of a `str`.

```tigr
from unixcrypt import crypt, verify, gen_setting

random_bytes: list[int] = [12, 200, 7, 99, 31, 250, 18, 5, 77, 140, 3, 66]   # from a real entropy source in an application
setting = gen_setting("sha512", 0, random_bytes)      # "$6$" + 16 salt characters
stored = crypt([115, 101, 99, 114, 101, 116], setting)  # "secret"
print(verify([115, 101, 99, 114, 101, 116], stored))    # True
print(verify([115, 101, 99, 114, 101, 116, 33], stored)) # False
```

`crypt` returns `"*0"` for an unknown or malformed setting, like glibc. `verify` returns `False` for anything it cannot check, including locked entries (`*`, `!`).

### Setting handling

- md5-crypt: the salt is cut to 8 characters.
- sha-crypt: the salt is cut to 16 characters; `rounds=N$` is accepted for 1000 to 999999999 and kept in the output, even when N is 5000. Rounds outside the range are refused (`*0`), as libxcrypt does; glibc's own `crypt` clamps instead.
- bcrypt: cost 4 to 31, 22 salt characters from `./A-Za-z0-9`; the salt is normalised on output (the last character carries only 4 bits). The key is the password plus a NUL, cut to 72 bytes (`$2a$`, `$2b$`, `$2y$` behave alike). `$2x$` and `$2$` are not supported.
- yescrypt: flavor `j` (`$y$j9T$` is Debian's default), one lane, no ROM, as `tigr-yescrypt`.
- `gen_setting`: md5 uses 6 bytes, sha256/sha512 12 bytes (`cost` = rounds, 0 = default), bcrypt 16 bytes (`cost` = log2 rounds, output `$2b$`), yescrypt 16 bytes (`cost` = log2 N, r = 32). The module has no random source on purpose: pass bytes from the operating system's entropy.

md5-crypt and the MD5 behind it are legacy: read old entries, do not choose it for new passwords.

## Design

- **Why the salt and random bytes come from the caller.** Tigr has no shared entropy module yet; a hidden `/dev/urandom` read would make the module untestable and platform specific. The functions are pure: same input, same string.
- **Why `verify` recomputes the whole string and compares it, instead of comparing hash parts.** One code path for every scheme, and the comparison (`subtle.ct_eq_bytes` from `tigr-sha256`) has no early exit. The length of the string is treated as public.
- **bcrypt state is flat.** The four Blowfish S-boxes live in one `list[int]` of 1024 words and the block is passed through a two-word list, so the 2 x 2^cost key-schedule steps allocate nothing.
- **Hashing streams through `sha2.Hasher` and `md5.Hasher`** (`update_range`, `reset`, `finalize`), reused for every round of sha-crypt and md5-crypt.
- **Names.** The directory and import are `unixcrypt` (the module is `tigr-crypt`).

## Performance

Native release build (DaoMai 0.2.4, Windows x64), one hash of a 28-byte password, `benchmarks/bench_crypt.tg`:

| Scheme | Time |
| --- | --- |
| md5-crypt (1000 iterations) | 4 ms |
| sha256-crypt, 5000 rounds | 33 ms |
| sha512-crypt, 5000 rounds | 44 ms |
| sha512-crypt, 100000 rounds | 868 ms |
| bcrypt cost 10 | 116 ms |
| bcrypt cost 12 | 466 ms |
| yescrypt `j9T` (N = 4096, r = 32) | 824 ms |

The benchmark does not build for Linux with DaoMai 0.2.4 (float subtraction is outside the Linux back end), so no Linux timing is given; the test file takes about 80 s natively in WSL against about 25 s on Windows.

## Constant time: what is and is not claimed

- The final comparison has no early exit and no branch on secret data in the source.
- The hash functions use data-independent loops, but Tigr gives no guarantee about the machine code, and no timing was measured on hardware. bcrypt's S-box lookups are secret-indexed by design (as in every software Blowfish), so cache timing is out of scope.
- Passwords are not wiped from memory.

## Tests

From a clean checkout with `tigr-sha256` and `tigr-yescrypt` next to it (or `-Sha256`, `-Yescrypt` paths):

```sh
powershell -NoProfile -ExecutionPolicy Bypass -File tests/run_tests.ps1 -Daomai path\to\daomai.exe
```

`tests/test_crypt.tg`: 686 checks. Drepper's published sha-crypt vectors, 225 differential vectors made by glibc/libxcrypt `crypt_r` (`tests/vectors/glibc.txt`; generator `tests/generators/c/crypt_gen.c`, built with gcc in WSL Debian 13: md5, sha256, sha512 with and without `rounds=`, empty and over-long salts, bcrypt `$2a/$2b/$2y$` cost 4 to 6, yescrypt `j75 j76 j85 jD5`, nine passwords including empty, UTF-8, 72 and over 72 bytes), verification and rejection for each, bad settings, `gen_setting`, bcrypt base64 normalisation and the 72-byte rule. Run natively on Windows x64 and on Linux x64 (WSL Debian): all pass.

Cross-checks of the same vectors with other implementations, not part of the test run:

- Go `github.com/GehirnInc/crypt` and `golang.org/x/crypto/bcrypt`, `openwall/yescrypt-go` (`tests/generators/go`, `go run . ../../vectors/glibc.txt`): 195 agree, 12 skipped (bcrypt over 72 bytes). The 18 differences are all `rounds=1000` for sha-crypt, where GehirnInc/crypt gives a different string from glibc (not investigated further; glibc and Drepper's text keep the `rounds=` field in the output).
- Rust `pwhash` 1.0.0 (`tests/generators/rust`, `cargo run --release -- ../../vectors/glibc.txt`): 177 agree, 0 differ, 48 skipped (yescrypt, passwords that are not UTF-8 or over 72 bytes for bcrypt).

## Origin

Implemented from the specifications: Drepper, "Unix crypt using SHA-256 and SHA-512" (sha-crypt); Poul-Henning Kamp's md5-crypt algorithm; Provos and Mazieres, "A Future-Adaptable Password Scheme" (bcrypt). Behavior was compared with glibc/libxcrypt and with the libraries below; no code was copied from them.

- Rust `pwhash` 1.0.0 (MIT, https://github.com/inejge/pwhash), `sha-crypt` 0.6.0 (MIT OR Apache-2.0, RustCrypto password-hashes), `bcrypt` 0.19.3 (MIT, https://github.com/Keats/rust-bcrypt): used for reading and comparison only.
- Go `github.com/GehirnInc/crypt` (BSD-2-Clause) and `golang.org/x/crypto/bcrypt`: comparison only.
- **Copied data:** the Blowfish initial P-array and S-boxes (digits of pi) in `unixcrypt/_bf_tables.tg` come from `golang.org/x/crypto` v0.61.0 `blowfish/const.go` (BSD-3-Clause, Copyright The Go Authors). The license text is in [LICENSE-UPSTREAM](LICENSE-UPSTREAM). The key schedule follows the same package's structure.

## Licenses

- [LICENSE-MIT](LICENSE-MIT)
- [LICENSE-APACHE](LICENSE-APACHE)
- [LICENSE-UPSTREAM](LICENSE-UPSTREAM) (Go Authors, BSD-3-Clause, for the Blowfish tables)