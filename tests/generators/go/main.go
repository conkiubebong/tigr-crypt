// Cross-checks tests/vectors/glibc.txt against Go libraries:
//
//	github.com/GehirnInc/crypt (BSD-2-Clause): md5-crypt, sha256-crypt, sha512-crypt
//	golang.org/x/crypto/bcrypt (BSD-3-Clause): bcrypt
//	github.com/openwall/yescrypt-go (BSD-3-Clause): yescrypt
//
// Run from this directory: go run . ../../vectors/glibc.txt
package main

import (
	"bufio"
	"encoding/hex"
	"fmt"
	"os"
	"strings"

	"github.com/GehirnInc/crypt"
	_ "github.com/GehirnInc/crypt/md5_crypt"
	_ "github.com/GehirnInc/crypt/sha256_crypt"
	_ "github.com/GehirnInc/crypt/sha512_crypt"
	"github.com/openwall/yescrypt-go"
	"golang.org/x/crypto/bcrypt"
)

func main() {
	f, err := os.Open(os.Args[1])
	if err != nil {
		panic(err)
	}
	sc := bufio.NewScanner(f)
	ok, bad, skipped := 0, 0, 0
	for sc.Scan() {
		p := strings.Split(sc.Text(), "\t")
		pw, _ := hex.DecodeString(p[0])
		setting, want := p[1], p[2]
		var got string
		var err error
		switch {
		case strings.HasPrefix(want, "$1$"):
			got, err = crypt.MD5.New().Generate(pw, []byte(setting))
		case strings.HasPrefix(want, "$5$"):
			got, err = crypt.SHA256.New().Generate(pw, []byte(setting))
		case strings.HasPrefix(want, "$6$"):
			got, err = crypt.SHA512.New().Generate(pw, []byte(setting))
		case strings.HasPrefix(want, "$2"):
			// Go's bcrypt has no salt input: check that it accepts the glibc hash.
			if len(pw) > 72 {
				skipped++
				continue
			}
			if bcrypt.CompareHashAndPassword([]byte(strings.Replace(want, "$2y$", "$2a$", 1)), pw) == nil {
				ok++
			} else {
				bad++
				fmt.Println("MISMATCH", want)
			}
			continue
		case strings.HasPrefix(want, "$y$"):
			var b []byte
			b, err = yescrypt.Hash(pw, []byte(strings.TrimSuffix(setting, "$")))
			got = string(b)
		}
		if err != nil || got != want {
			bad++
			fmt.Println("MISMATCH", setting, err)
		} else {
			ok++
		}
	}
	fmt.Printf("ok %d mismatch %d skipped %d\n", ok, bad, skipped)
}
