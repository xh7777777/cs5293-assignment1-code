// #include <openssl/evp.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int hex_value(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}

static int hex_to_bytes(const char *hex, unsigned char *out, size_t out_len) {
    size_t hex_len = strlen(hex);
    if (hex_len != out_len * 2) return 0;
    for (size_t i = 0; i < out_len; i++) {
        int hi = hex_value(hex[i * 2]);
        int lo = hex_value(hex[i * 2 + 1]);
        if (hi < 0 || lo < 0) return 0;
        out[i] = (unsigned char)((hi << 4) | lo);
    }
    return 1;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <wordlist>\n", argv[0]);
        return 1;
    }

    const char *target = "This is a top secret.";
    size_t target_len = strlen(target);

    const char *cipher_hex = "764aa26b55a4da654df6b19e4bce00f4"
                             "e0d5e09346fb0e762583cb7da2ac93a2";
    const char *iv_hex = "aabbccddeeff00998877665544332211";

    unsigned char ciphertext[32];
    unsigned char iv[16];

    if (!hex_to_bytes(cipher_hex, ciphertext, sizeof(ciphertext)) ||
        !hex_to_bytes(iv_hex, iv, sizeof(iv))) {
        fprintf(stderr, "Invalid hex input\n");
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (!fp) {
        perror("fopen");
        return 1;
    }

    EVP_CIPHER_CTX *ctx = EVP_CIPHER_CTX_new();
    if (!ctx) {
        fprintf(stderr, "EVP_CIPHER_CTX_new failed\n");
        fclose(fp);
        return 1;
    }

    char *line = NULL;
    size_t cap = 0;
    unsigned char outbuf[64];

    while (getline(&line, &cap, fp) != -1) {
        size_t len = strcspn(line, "\r\n");
        line[len] = '\0';

        char *word = line;
        while (*word && isspace((unsigned char)*word)) word++;
        len = strlen(word);
        while (len > 0 && isspace((unsigned char)word[len - 1])) {
            word[len - 1] = '\0';
            len--;
        }

        if (len == 0 || len >= 16) continue;

        unsigned char key[16];
        memset(key, '#', sizeof(key));
        memcpy(key, word, len);

        int out_len1 = 0;
        int out_len2 = 0;

        if (!EVP_DecryptInit_ex(ctx, EVP_aes_128_cbc(), NULL, key, iv)) continue;
        if (!EVP_DecryptUpdate(ctx, outbuf, &out_len1, ciphertext, sizeof(ciphertext))) continue;
        if (!EVP_DecryptFinal_ex(ctx, outbuf + out_len1, &out_len2)) continue;

        int total = out_len1 + out_len2;
        if ((size_t)total == target_len && memcmp(outbuf, target, target_len) == 0) {
            printf("%s\n", word);
            EVP_CIPHER_CTX_free(ctx);
            free(line);
            fclose(fp);
            return 0;
        }
    }

    EVP_CIPHER_CTX_free(ctx);
    free(line);
    fclose(fp);
    return 1;
}
