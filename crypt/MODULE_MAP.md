# Module map

**tigr_crypt**: Unix crypt(3) password hash strings (md5-crypt, sha256/sha512-crypt, bcrypt, yescrypt verification).

- Distribution: `tigr_crypt`. Imports: `unixcrypt` (implementation; the one released versions declare) and `crypt` (re-exports the same API).
- Dependencies: `tigr_sha256` (imports `md5`, `sha2`, `subtle`), `tigr_yescrypt` (imports `yescrypt_lib.format.crypt_string`).

## Capabilities

| Task | Public API | Source owner |
| --- | --- | --- |
| Hash with a setting, verify, scheme detection, salt generation | `unixcrypt.crypt`, `crypt_text`, `verify`, `verify_text`, `scheme_of`, `gen_setting`, `ct_equal_str` | `unixcrypt/__init__.tg` |
| md5-crypt | `unixcrypt._md5crypt.md5_crypt`, `md5_crypt_hash` | `unixcrypt/_md5crypt.tg` |
| sha256-crypt, sha512-crypt | `unixcrypt._shacrypt.sha_crypt`, `sha_crypt_hash`, `parse_rounds` | `unixcrypt/_shacrypt.tg` |
| bcrypt | `unixcrypt._bcrypt.bcrypt_crypt`, `bcrypt_hash` | `unixcrypt/_bcrypt.tg` |
| Blowfish with the bcrypt key schedule | `unixcrypt._blowfish.Blowfish` | `unixcrypt/_blowfish.tg`, `unixcrypt/_bf_tables.tg` |
| crypt base64 alphabets, UTF-8 bytes | `unixcrypt._b64.*` | `unixcrypt/_b64.tg` |

## Source ownership

- `crypt/__init__.tg`: re-export of the public API of `unixcrypt`.
- `crypt/docs/`: user documentation.
- `tests/`: test, vectors, generators, benchmark (`tests/benchmarks/`).
- `unixcrypt/__init__.tg`: dispatch and public API; imports the private modules, `md5`, `sha2`, `subtle`, `yescrypt_lib`.
- `unixcrypt/_md5crypt.tg`, `_shacrypt.tg`, `_bcrypt.tg`: one scheme each.
- `unixcrypt/_blowfish.tg`, `_bf_tables.tg`: cipher state and constants.
- `unixcrypt/_b64.tg`: alphabets and text helpers.

## Public API

- `crypt(password: list[int], setting: str) -> str` (`"*0"` on failure), `crypt_text(password: str, setting: str) -> str`
- `verify(password: list[int], stored: str) -> bool`, `verify_text(password: str, stored: str) -> bool`
- `scheme_of(s: str) -> str`
- `gen_setting(scheme: str, cost: int, rbytes: list[int]) -> str` (`""` on invalid input)
- `ct_equal_str(a: str, b: str) -> bool`