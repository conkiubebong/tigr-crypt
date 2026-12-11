/* Generates tests/vectors/glibc.txt with the system crypt(3) (glibc/libxcrypt).
 * Build and run in WSL Debian from this directory:
 *   gcc -O1 -o crypt_gen crypt_gen.c -lcrypt && ./crypt_gen > ../../vectors/glibc.txt
 * Line format: password hex <TAB> setting <TAB> full hash
 */
#include <crypt.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const char *passwords[] = {
    "", "a", "password", "Hello World!", "p\xc3\xa4ssw\xc3\xb6rd",
    "$6$weird$setting", "0123456789012345678901234567890123456789012345678901234567890123456789012345",
    "The quick brown fox jumps over the lazy dog. The quick brown fox jumps over the lazy dog! 123456",
    "72chars-0123456789012345678901234567890123456789012345678901234567890123",
    NULL
};

static const char *settings[] = {
    /* md5-crypt: salt truncated to 8, empty salt, ordinary */
    "$1$saltsalt$", "$1$$", "$1$abcdefghijkl$", "$1$ab$", "$1$Zy9./Zy9$",
    /* sha256-crypt */
    "$5$saltstring$", "$5$rounds=1000$short$", "$5$rounds=5000$abcdefghijklmnopqrstuvwxyz$",
    "$5$rounds=12345$0123456789abcdef$", "$5$$",
    /* sha512-crypt */
    "$6$saltstring$", "$6$rounds=1000$short$", "$6$rounds=5000$abcdefghijklmnopqrstuvwxyz$",
    "$6$rounds=12345$0123456789abcdef$", "$6$$",
    /* bcrypt, canonical salts only (the last salt character carries 4 bits) */
    "$2b$04$abcdefghijklmnopqrstuu", "$2a$04$abcdefghijklmnopqrstuu", "$2y$04$abcdefghijklmnopqrstuu",
    "$2b$05$......................", "$2b$06$CCCCCCCCCCCCCCCCCCCCC.", "$2b$04$Zy9./ABCDEFGHIJKLMNOPe",
    /* yescrypt: low costs, fixed salt text */
    "$y$j75$saltsaltsalt$", "$y$j76$abcdefgh$", "$y$j85$Zy9./Zy9$", "$y$jD5$..........$",
    NULL
};

int main(void) {
    struct crypt_data *cd = calloc(1, sizeof(*cd));
    for (int s = 0; settings[s]; s++) {
        for (int p = 0; passwords[p]; p++) {
            const char *pw = passwords[p];
            const char *h = crypt_r(pw, settings[s], cd);
            if (!h || h[0] == '*') { fprintf(stderr, "failed: %s\n", settings[s]); continue; }
            for (const char *c = pw; *c; c++) printf("%02x", (unsigned char)*c);
            printf("\t%s\t%s\n", settings[s], h);
        }
    }
    return 0;
}
