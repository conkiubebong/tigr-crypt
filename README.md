# tigr-crypt

Unix `crypt(3)` password hash strings for Tigr, the formats found in `/etc/shadow`: md5-crypt, sha256-crypt, sha512-crypt, bcrypt and yescrypt. Verification with a constant-time string compare, and salt generation from bytes you supply. Tested on Windows x64 and Linux x64.

## Install

`daomai install` does not fetch dependencies, so install all three in your project directory:

```sh
daomai install tigr-sha256-0.3.0
daomai install tigr-yescrypt-0.2.0
daomai install tigr-crypt
```

## Quick start

```tigr
from unixcrypt import crypt_text, verify_text, gen_setting

def main() -> None:
    # Use 12 bytes from the operating system's random source in a real program.
    random_bytes: list[int] = [12, 200, 7, 99, 31, 250, 18, 5, 77, 140, 3, 66]
    setting = gen_setting("sha512", 0, random_bytes)
    stored = crypt_text("secret", setting)
    print(verify_text("secret", stored))     # True
    print(verify_text("Secret", stored))     # False

main()
```

## Imports

| Import | Gives | Page |
|---|---|---|
| `unixcrypt` | `crypt`, `crypt_text`, `verify`, `verify_text`, `scheme_of`, `gen_setting`, `ct_equal_str` | [Hashing and verifying](crypt/docs/usage.md) |
| `crypt` | the same functions under the module's name. In the source tree now; releases up to v0.1.2 only have `unixcrypt` | [Hashing and verifying](crypt/docs/usage.md) |

Full index: [crypt/docs/README.md](crypt/docs/README.md). Licence: [MIT](crypt/LICENSE-MIT) or [Apache-2.0](crypt/LICENSE-APACHE); the Blowfish tables are [BSD-3-Clause](crypt/LICENSE-UPSTREAM).
