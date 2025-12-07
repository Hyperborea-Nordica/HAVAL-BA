#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include "haval.h"

static void print_hex(const unsigned char *buf, size_t len_bytes) {
    size_t i;
    for (i = 0; i < len_bytes; i++) {
        printf("%02x", buf[i]);
    }
}

static void usage(const char *prog) {
    fprintf(stderr,
        "Usage: %s [-p 3|4|5] [-l 128|160|192|224|256] [file ...]\n"
        "       %s -h\n\n"
        "-p   number of passes (default: 3)\n"
        "-l   hash length in bits (default: 256)\n"
        "If no file is provided, reads from stdin. Multiple files are supported.\n",
        prog, prog);
}

static int hash_stream(FILE *fp, const char *label, int passes, int hash_len_bits) {
    havalContext ctx;
    unsigned char digest[32];
    unsigned char buffer[8192];
    size_t n;

    if (havalInit(&ctx, passes, hash_len_bits) != 0) {
        fprintf(stderr, "havalInit failed (passes=%d len=%d)\n", passes, hash_len_bits);
        return 1;
    }
    while ((n = fread(buffer, 1, sizeof(buffer), fp)) > 0) {
        if (havalUpdate(&ctx, buffer, n) != 0) {
            fprintf(stderr, "havalUpdate failed\n");
            return 1;
        }
    }
    if (ferror(fp)) {
        fprintf(stderr, "I/O error while reading %s: %s\n", label, strerror(errno));
        return 1;
    }
    if (havalFinal(&ctx, digest) != 0) {
        fprintf(stderr, "havalFinal failed\n");
        return 1;
    }

    print_hex(digest, (size_t)hash_len_bits / 8);
    if (label != NULL) {
        printf("  %s", label);
    }
    printf("\n");
    return 0;
}

int main(int argc, char **argv) {
    int passes = 3;
    int hash_len_bits = 256;
    int i = 1;

    while (i < argc) {
        if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
            usage(argv[0]);
            return 0;
        } else if (strcmp(argv[i], "-p") == 0 && i + 1 < argc) {
            passes = atoi(argv[++i]);
            i++;
        } else if (strcmp(argv[i], "-l") == 0 && i + 1 < argc) {
            hash_len_bits = atoi(argv[++i]);
            i++;
        } else if (argv[i][0] == '-') {
            usage(argv[0]);
            return 2;
        } else {
            break;
        }
    }

    if (i >= argc) {
        return hash_stream(stdin, NULL, passes, hash_len_bits);
    }

    int rc = 0;
    for (; i < argc; i++) {
        const char *path = argv[i];
        FILE *fp = fopen(path, "rb");
        if (!fp) {
            fprintf(stderr, "Cannot open %s: %s\n", path, strerror(errno));
            rc = 1;
            continue;
        }
        int one = hash_stream(fp, path, passes, hash_len_bits);
        fclose(fp);
        if (one != 0) rc = one;
    }
    return rc;
}


