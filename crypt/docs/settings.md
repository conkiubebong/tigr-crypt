# Schemes and settings

A setting is the part of a hash string that names the scheme, the cost and the salt.

| Prefix | Scheme | Setting form |
|---|---|---|
| `$1$` | md5-crypt (legacy) | `$1$salt` |
| `$5$` | sha256-crypt | `$5$salt` or `$5$rounds=N$salt` |
| `$6$` | sha512-crypt | `$6$salt` or `$6$rounds=N$salt` |
| `$2a$`, `$2b$`, `$2y$` | bcrypt | `$2b$NN$` and 22 salt characters |
| `$y$` | yescrypt | `$y$params$salt` |

## Rules per scheme

- **md5-crypt:** the salt is cut to 8 characters.
- **sha-crypt:** the salt is cut to 16 characters. Without `rounds=` 5000 rounds are used. `rounds=N` accepts 1000 to 999999999 and is kept in the output, also when N is 5000. A value outside the range gives `*0`, as libxcrypt does; glibc's own `crypt` clamps it instead.
- **bcrypt:** cost is two digits, 04 to 31; the salt is 22 characters from `./A-Za-z0-9`. The last salt character carries only 4 bits, so the output may show a different last character than the input. The key is the password plus a NUL byte, cut to 72 bytes: bytes after the 72nd have no effect. `$2a$`, `$2b$` and `$2y$` are computed the same way. `$2x$` and `$2$` are not supported.
- **yescrypt:** flavor `j` only (`$y$j9T$` is Debian's default), one lane (`p` = 1), no hash upgrades (`g` = 0), no ROM, and at most 64 MiB of memory (`128 * r * N`). Anything else gives `*0`. The computation is done by `tigr_yescrypt`.

## Making a new setting

`gen_setting(scheme, cost, rbytes)` turns random bytes into a setting. Extra bytes are ignored.

| `scheme` | Bytes needed | `cost` | Output |
|---|---|---|---|
| `"md5"` | 6 | ignored | `$1$` and 8 salt characters |
| `"sha256"`, `"sha512"` | 12 | rounds, 1000 to 999999999; 0 for the default 5000 | `$5$` or `$6$`, 16 salt characters |
| `"bcrypt"` | 16 | log2 of the rounds, 4 to 31 | `$2b$` |
| `"yescrypt"` | 16 | log2 of N, 1 to 14, with `r` = 32 and `p` = 1; 12 gives Debian's `j9T` | `$y$` |

It returns `""` when the scheme is unknown, the cost is out of range, too few bytes are given, or a byte is outside 0 to 255. For yescrypt, 14 is the highest cost that fits in the 64 MiB limit at `r` = 32.
