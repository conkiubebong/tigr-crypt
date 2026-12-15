# Platforms and performance

## Tested targets

Windows x64 and Linux x64 (native builds; the Linux one run in WSL Debian).

## Time per hash

One run of [`tests/benchmarks/bench_crypt.tg`](../../tests/benchmarks/bench_crypt.tg), release build with DaoMai 0.2.7, one hash of a 28-byte password on one machine. Treat the figures as orders of magnitude.

| Scheme | Windows x64 | Linux x64 (WSL) |
|---|---|---|
| md5-crypt (1000 iterations) | 10 ms | 2 ms |
| sha256-crypt, 5000 rounds | 39 ms | 31 ms |
| sha512-crypt, 5000 rounds | 45 ms | 42 ms |
| sha512-crypt, 100000 rounds | 976 ms | 794 ms |
| bcrypt cost 10 | 116 ms | 162 ms |
| bcrypt cost 12 | 462 ms | 567 ms |
| yescrypt `j9T` (N = 4096, r = 32) | 804 ms | 781 ms |

To measure on your machine, from the repository root:

```sh
daomai build tests/benchmarks/bench_crypt.tg --path . --path <tigr_sha256> --path <tigr_yescrypt> --release -o bench_crypt.exe
```
