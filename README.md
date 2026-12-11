# tigr-crypt

Unix crypt(3) password hash strings: md5-crypt, sha256-crypt, sha512-crypt, bcrypt, yescrypt verification, constant-time compare

## Install

```sh
daomai install tigr-crypt
```

## Import

```python
import crypt
```

## Origin

Specifications (Drepper sha-crypt, PHK md5-crypt, Provos-Mazieres bcrypt) compared with glibc/libxcrypt, Rust pwhash/sha-crypt/bcrypt and Go GehirnInc/crypt, x/crypto/bcrypt
