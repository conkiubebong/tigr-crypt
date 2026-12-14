# Hashing and verifying

## Functions

| Function | Result |
|---|---|
| `crypt(password: list[int], setting: str) -> str` | the full hash string, or `"*0"` for an unknown or malformed setting |
| `crypt_text(password: str, setting: str) -> str` | the same, hashing the UTF-8 bytes of `password` |
| `verify(password: list[int], stored: str) -> bool` | whether `password` hashes to `stored` |
| `verify_text(password: str, stored: str) -> bool` | the same for a `str` password |
| `scheme_of(s: str) -> str` | `"md5"`, `"sha256"`, `"sha512"`, `"bcrypt"`, `"yescrypt"` or `"unknown"`, from the prefix only |
| `gen_setting(scheme: str, cost: int, rbytes: list[int]) -> str` | a new setting, or `""` for invalid input; see [settings](settings.md#making-a-new-setting) |
| `ct_equal_str(a: str, b: str) -> bool` | string equality without an early exit |

A `list[int]` password holds bytes, 0 to 255. It does not have to be valid UTF-8.

## Set a new password

Choose a scheme, build a setting from random bytes, hash, and store the whole result. The module has no random source: get the bytes from the operating system. The fixed bytes below are only there to make the example repeatable.

```tigr
from unixcrypt import crypt_text, gen_setting

def main() -> None:
    random_bytes: list[int] = [12, 200, 7, 99, 31, 250, 18, 5, 77, 140, 3, 66, 9, 41, 180, 222]
    setting = gen_setting("bcrypt", 10, random_bytes)
    if setting == "":
        print("invalid scheme, cost or byte count")
        return
    print(crypt_text("secret", setting))     # $2b$10$...

main()
```

## Check a stored hash

Pass the stored string as it is. The scheme, salt and cost are read from it.

```tigr
from unixcrypt import verify_text, scheme_of

def main() -> None:
    stored = "$5$saltstring$5B8vYYiY.CVt1RlTTf8KbXBH3hsxY/GNooZaBBGWEc5"
    print(scheme_of(stored))                     # sha256
    print(verify_text("Hello world!", stored))   # True
    print(verify_text("hello world!", stored))   # False

main()
```

`verify` returns `False`, never an error, for anything it cannot check: a wrong password, an unknown or malformed string, a string shorter than 4 characters, and locked entries that start with `*` or `!`.

## Hash bytes with a given setting

A complete hash can be passed as the setting; its hash part is ignored.

```tigr
from unixcrypt import crypt

def main() -> None:
    password: list[int] = [115, 101, 99, 114, 101, 116]    # "secret"
    first = crypt(password, "$1$saltsalt$")
    again = crypt(password, first)
    print(first == again)    # True

main()
```
