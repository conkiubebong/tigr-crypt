# Troubleshooting

## `crypt` returns `*0`

The setting is unknown or malformed, or asks for something that is not supported:

- a prefix other than `$1$`, `$5$`, `$6$`, `$2a$`, `$2b$`, `$2y$`, `$y$`;
- sha-crypt `rounds=` that is not a number, has no closing `$`, or is outside 1000 to 999999999;
- bcrypt with a cost outside 04 to 31, fewer than 22 salt characters, or a character outside `./A-Za-z0-9`;
- yescrypt with another flavor, `p` above 1, a ROM, or more than 64 MiB of memory.

The details are in [schemes and settings](settings.md).

## `verify` returns `False`

Besides a wrong password: the stored string is one of the cases above, was cut off, starts with `*` or `!` (a locked account), or has text around it. Pass only the hash field of an `/etc/shadow` line, without the colons or the line ending.

A `str` password is hashed as UTF-8. If the hash was made from another encoding, pass the bytes to `verify`.

## Module not found

Install the dependencies too: `tigr_sha256` and `tigr_yescrypt` ([install commands](../../README.md#install)). If `from crypt import ...` is not found with an installed release, import `unixcrypt` instead.

## Tests or programs are slow

Build a native executable with `daomai build` rather than `daomai run`; hashing is meant to be slow, and more so in `daomai run`.
