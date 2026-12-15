# Security notes

## Choosing a scheme

md5-crypt and the MD5 behind it are legacy: use them to read old entries, not for new passwords. The other schemes have an adjustable cost; see [time per hash](platforms.md#time-per-hash) before picking one.

## Constant time: what is and is not claimed

- `verify` recomputes the whole string and compares it with the stored one, the same code path for every scheme. The comparison (`subtle.ct_eq_bytes` from `tigr_sha256`) has no early exit and no branch on secret data in the source. The length of the string is treated as public.
- The hash functions use data-independent loops, but Tigr gives no guarantee about the machine code, and no timing was measured on hardware.
- bcrypt's S-box lookups are indexed by secret data by design, as in every software Blowfish, so cache timing is out of scope.
- Passwords are not wiped from memory.

## Random bytes

The module has no random source on purpose: the functions give the same output for the same input, and the caller decides where entropy comes from. Use the operating system's random source for `gen_setting`.

## Stored strings from outside

The cost is read from the stored string. A large `rounds=` value or bcrypt cost makes `verify` run for a very long time, so do not verify strings that an attacker can write. yescrypt is limited to 64 MiB of memory.
