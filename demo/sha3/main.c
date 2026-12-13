/*
 * compare.c - SHA-256, SHA3-256 and Keccak-256 in ONE file, so you can
 *             see how their hashes look different for the same input.
 *
 * Build:  clang -O2 -Wall -o compare compare.c
 * Run:    ./compare                 demo: "abc" and "abd" (one letter changed)
 *         ./compare "hello"         hash your own text
 *         ./compare "cat" "cau"     two inputs: also counts how many bits changed
 *
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ======================================================================
 *  PART 1: SHA-256  (SHA-2 family, "chain of blocks" design)
 * ====================================================================== */

/* 64 round constants (from the cube roots of the first 64 primes). */
static const uint32_t K[64] = {
    0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5, 0x3956c25b, 0x59f111f1, 0x923f82a4, 0xab1c5ed5,
    0xd807aa98, 0x12835b01, 0x243185be, 0x550c7dc3, 0x72be5d74, 0x80deb1fe, 0x9bdc06a7, 0xc19bf174,
    0xe49b69c1, 0xefbe4786, 0x0fc19dc6, 0x240ca1cc, 0x2de92c6f, 0x4a7484aa, 0x5cb0a9dc, 0x76f988da,
    0x983e5152, 0xa831c66d, 0xb00327c8, 0xbf597fc7, 0xc6e00bf3, 0xd5a79147, 0x06ca6351, 0x14292967,
    0x27b70a85, 0x2e1b2138, 0x4d2c6dfc, 0x53380d13, 0x650a7354, 0x766a0abb, 0x81c2c92e, 0x92722c85,
    0xa2bfe8a1, 0xa81a664b, 0xc24b8b70, 0xc76c51a3, 0xd192e819, 0xd6990624, 0xf40e3585, 0x106aa070,
    0x19a4c116, 0x1e376c08, 0x2748774c, 0x34b0bcb5, 0x391c0cb3, 0x4ed8aa4a, 0x5b9cca4f, 0x682e6ff3,
    0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208, 0x90befffa, 0xa4506ceb, 0xbef9a3f7, 0xc67178f2
};

/* Rotate a 32-bit number right by n bits (bits that fall off come back on the left). */
#define ROTR(x, n) (((x) >> (n)) | ((x) << (32 - (n))))

typedef struct {
    uint32_t h[8];      /* the running state: 8 x 32 bits = 256 bits */
    uint8_t  buf[64];   /* bytes waiting to fill a full 64-byte block */
    size_t   buf_len;   /* how many bytes are in buf right now */
    uint64_t total;     /* total message length in bytes */
} sha256_ctx;

void sha256_init(sha256_ctx *ctx) {
    /* Starting values (from the square roots of the first 8 primes). */
    static const uint32_t start[8] = {
        0x6a09e667, 0xbb67ae85, 0x3c6ef372, 0xa54ff53a,
        0x510e527f, 0x9b05688c, 0x1f83d9ab, 0x5be0cd19
    };
    memcpy(ctx->h, start, sizeof start);
    ctx->buf_len = 0;
    ctx->total = 0;
}

/* Mix one 64-byte block into the state. This is the "compression function". */
static void sha256_block(sha256_ctx *ctx, const uint8_t block[64]) {
    uint32_t w[64];

    /* Step 1: read the block as 16 big-endian 32-bit words. */
    for (int i = 0; i < 16; i++) {
        w[i] = ((uint32_t)block[4 * i] << 24) | ((uint32_t)block[4 * i + 1] << 16) |
               ((uint32_t)block[4 * i + 2] << 8) | (uint32_t)block[4 * i + 3];
    }
    /* Step 2: stretch those 16 words into 64 words (the "message schedule"). */
    for (int i = 16; i < 64; i++) {
        uint32_t s0 = ROTR(w[i - 15], 7) ^ ROTR(w[i - 15], 18) ^ (w[i - 15] >> 3);
        uint32_t s1 = ROTR(w[i - 2], 17) ^ ROTR(w[i - 2], 19) ^ (w[i - 2] >> 10);
        w[i] = w[i - 16] + s0 + w[i - 7] + s1;   /* + wraps around at 2^32, on purpose */
    }

    /* Step 3: copy the state into 8 working variables. */
    uint32_t a = ctx->h[0], b = ctx->h[1], c = ctx->h[2], d = ctx->h[3];
    uint32_t e = ctx->h[4], f = ctx->h[5], g = ctx->h[6], h = ctx->h[7];

    /* Step 4: 64 rounds of mixing. */
    for (int i = 0; i < 64; i++) {
        uint32_t S1  = ROTR(e, 6) ^ ROTR(e, 11) ^ ROTR(e, 25);
        uint32_t ch  = (e & f) ^ (~e & g);            /* "choose": e picks bits from f or g */
        uint32_t t1  = h + S1 + ch + K[i] + w[i];
        uint32_t S0  = ROTR(a, 2) ^ ROTR(a, 13) ^ ROTR(a, 22);
        uint32_t maj = (a & b) ^ (a & c) ^ (b & c);   /* "majority" vote of a, b, c */
        uint32_t t2  = S0 + maj;

        h = g; g = f; f = e; e = d + t1;              /* shift everything down one place */
        d = c; c = b; b = a; a = t1 + t2;
    }

    /* Step 5: add the result back into the state (this is the "chain"). */
    ctx->h[0] += a; ctx->h[1] += b; ctx->h[2] += c; ctx->h[3] += d;
    ctx->h[4] += e; ctx->h[5] += f; ctx->h[6] += g; ctx->h[7] += h;
}

/* Feed any number of bytes. Can be called many times. */
void sha256_update(sha256_ctx *ctx, const void *data, size_t len) {
    const uint8_t *p = (const uint8_t *)data;
    ctx->total += len;
    while (len > 0) {
        size_t take = 64 - ctx->buf_len;
        if (take > len) take = len;
        memcpy(ctx->buf + ctx->buf_len, p, take);
        ctx->buf_len += take;
        p += take;
        len -= take;
        if (ctx->buf_len == 64) {           /* a full block is ready: mix it in */
            sha256_block(ctx, ctx->buf);
            ctx->buf_len = 0;
        }
    }
}

/* Add padding, process the last block(s), and write the 32-byte hash. */
void sha256_final(sha256_ctx *ctx, uint8_t out[32]) {
    uint64_t bit_len = ctx->total * 8;

    /* Padding rule: one 1-bit (0x80), then zeros, then the length as a 64-bit number. */
    ctx->buf[ctx->buf_len++] = 0x80;
    if (ctx->buf_len > 56) {                /* no room for the 8-byte length: use one more block */
        memset(ctx->buf + ctx->buf_len, 0, 64 - ctx->buf_len);
        sha256_block(ctx, ctx->buf);
        ctx->buf_len = 0;
    }
    memset(ctx->buf + ctx->buf_len, 0, 56 - ctx->buf_len);
    for (int i = 0; i < 8; i++) {           /* length goes in big-endian */
        ctx->buf[56 + i] = (uint8_t)(bit_len >> (56 - 8 * i));
    }
    sha256_block(ctx, ctx->buf);

    /* The hash is just the 8 state words written out big-endian. */
    for (int i = 0; i < 8; i++) {
        out[4 * i]     = (uint8_t)(ctx->h[i] >> 24);
        out[4 * i + 1] = (uint8_t)(ctx->h[i] >> 16);
        out[4 * i + 2] = (uint8_t)(ctx->h[i] >> 8);
        out[4 * i + 3] = (uint8_t)(ctx->h[i]);
    }
}

/* One-call helper: hash a buffer in one go. */
void sha256(const void *data, size_t len, uint8_t out[32]) {
    sha256_ctx ctx;
    sha256_init(&ctx);
    sha256_update(&ctx, data, len);
    sha256_final(&ctx, out);
}

/* ======================================================================
 *  PART 2: SHA-3 / Keccak  ("sponge" design)
 * ====================================================================== */

/* Round constants for the iota step, one per round. */
static const uint64_t RC[24] = {
    0x0000000000000001ULL, 0x0000000000008082ULL, 0x800000000000808AULL, 0x8000000080008000ULL,
    0x000000000000808BULL, 0x0000000080000001ULL, 0x8000000080008081ULL, 0x8000000000008009ULL,
    0x000000000000008AULL, 0x0000000000000088ULL, 0x0000000080008009ULL, 0x000000008000000AULL,
    0x000000008000808BULL, 0x800000000000008BULL, 0x8000000000008089ULL, 0x8000000000008003ULL,
    0x8000000000008002ULL, 0x8000000000000080ULL, 0x000000000000800AULL, 0x800000008000000AULL,
    0x8000000080008081ULL, 0x8000000000008080ULL, 0x0000000080000001ULL, 0x8000000080008008ULL
};

/* Rotation amounts for the rho step. Index = x + 5*y. */
static const unsigned ROT[25] = {
     0,  1, 62, 28, 27,
    36, 44,  6, 55, 20,
     3, 10, 43, 25, 39,
    41, 45, 15, 21,  8,
    18,  2, 61, 56, 14
};

/* Rotate a 64-bit lane left by n bits. */
static uint64_t rol64(uint64_t v, unsigned n) {
    return n == 0 ? v : (v << n) | (v >> (64 - n));
}

/* The mixing function f: 24 rounds, each with 5 small steps.
 * Lane (x, y) of the 5x5 grid is stored at A[x + 5*y]. */
static void keccak_f(uint64_t A[25]) {
    uint64_t C[5], D[5], B[25];

    for (int round = 0; round < 24; round++) {
        /* theta: each bit gets XORed with the parity of two nearby columns. */
        for (int x = 0; x < 5; x++)
            C[x] = A[x] ^ A[x + 5] ^ A[x + 10] ^ A[x + 15] ^ A[x + 20];
        for (int x = 0; x < 5; x++)
            D[x] = C[(x + 4) % 5] ^ rol64(C[(x + 1) % 5], 1);
        for (int i = 0; i < 25; i++)
            A[i] ^= D[i % 5];

        /* rho + pi: rotate each lane, then move it to a new spot in the grid.
         * Lane (x, y) goes to (y, 2x + 3y). */
        for (int x = 0; x < 5; x++)
            for (int y = 0; y < 5; y++)
                B[y + 5 * ((2 * x + 3 * y) % 5)] = rol64(A[x + 5 * y], ROT[x + 5 * y]);

        /* chi: the only non-linear step. Each bit flips depending on
         * its two neighbours in the same row: a ^= (NOT b) AND c. */
        for (int y = 0; y < 5; y++)
            for (int x = 0; x < 5; x++)
                A[x + 5 * y] = B[x + 5 * y] ^ (~B[(x + 1) % 5 + 5 * y] & B[(x + 2) % 5 + 5 * y]);

        /* iota: XOR a round constant into one lane so every round is different. */
        A[0] ^= RC[round];
    }
}

typedef struct {
    uint64_t A[25];     /* the 1600-bit state */
    size_t   rate;      /* rate in bytes (136 for SHA3-256) */
    size_t   pos;       /* where the next input byte goes inside the rate */
    size_t   out_len;   /* hash length in bytes (32 for SHA3-256) */
    uint8_t  pad;       /* 0x06 for SHA-3, 0x01 for original Keccak (Ethereum) */
} sha3_ctx;

/* bits = 224, 256, 384 or 512. pad = 0x06 for SHA-3, 0x01 for Keccak. */
void sha3_init(sha3_ctx *ctx, int bits, uint8_t pad) {
    memset(ctx->A, 0, sizeof ctx->A);       /* the sponge starts empty: all zeros */
    ctx->out_len = (size_t)bits / 8;
    ctx->rate = 200 - 2 * ctx->out_len;     /* capacity = 2 x output size */
    ctx->pos = 0;
    ctx->pad = pad;
}

/* XOR one byte into the state at byte position i (lanes are little-endian). */
static void xor_byte(uint64_t A[25], size_t i, uint8_t byte) {
    A[i / 8] ^= (uint64_t)byte << (8 * (i % 8));
}

/* ABSORB: feed any number of bytes. Can be called many times. */
void sha3_update(sha3_ctx *ctx, const void *data, size_t len) {
    const uint8_t *p = (const uint8_t *)data;
    for (size_t i = 0; i < len; i++) {
        xor_byte(ctx->A, ctx->pos++, p[i]);
        if (ctx->pos == ctx->rate) {        /* rate is full: scramble and start a new block */
            keccak_f(ctx->A);
            ctx->pos = 0;
        }
    }
}

/* Pad, then SQUEEZE out the hash. */
void sha3_final(sha3_ctx *ctx, uint8_t *out) {
    /* Padding: put the pad byte right after the message,
     * and set the very last bit of the rate (0x80 in the last byte).
     * If both land on the same byte they simply combine (0x86). */
    xor_byte(ctx->A, ctx->pos, ctx->pad);
    xor_byte(ctx->A, ctx->rate - 1, 0x80);
    keccak_f(ctx->A);

    /* Squeeze: the hash is the first out_len bytes of the state.
     * (For all SHA3 sizes the output fits inside one rate, so one read is enough.) */
    for (size_t i = 0; i < ctx->out_len; i++)
        out[i] = (uint8_t)(ctx->A[i / 8] >> (8 * (i % 8)));
}

/* One-call helper: SHA3-256 of a buffer. */
void sha3_256(const void *data, size_t len, uint8_t out[32]) {
    sha3_ctx ctx;
    sha3_init(&ctx, 256, 0x06);
    sha3_update(&ctx, data, len);
    sha3_final(&ctx, out);
}

/* ======================================================================
 *  PART 3: the comparison
 * ====================================================================== */

/* Original Keccak-256 (what Ethereum uses): same as SHA3-256, only the pad byte differs. */
static void keccak_256(const void *data, size_t len, uint8_t out[32]) {
    sha3_ctx ctx;
    sha3_init(&ctx, 256, 0x01);
    sha3_update(&ctx, data, len);
    sha3_final(&ctx, out);
}

/* All three hashes of one input. */
typedef struct {
    uint8_t sha256[32];
    uint8_t sha3[32];
    uint8_t keccak[32];
} all_hashes;

static all_hashes hash_all(const char *text) {
    all_hashes r;
    size_t len = strlen(text);
    sha256(text, len, r.sha256);
    sha3_256(text, len, r.sha3);
    keccak_256(text, len, r.keccak);
    return r;
}

static void print_hex(const char *label, const uint8_t h[32]) {
    printf("  %-11s ", label);
    for (int i = 0; i < 32; i++) printf("%02x", h[i]);
    printf("\n");
}

static void show(const char *text, const all_hashes *r) {
    printf("Input: \"%s\"\n", text);
    print_hex("SHA-256", r->sha256);
    print_hex("SHA3-256", r->sha3);
    print_hex("Keccak-256", r->keccak);
    printf("\n");
}

/* Count how many of the 256 bits are different between two hashes. */
static int bits_changed(const uint8_t a[32], const uint8_t b[32]) {
    int count = 0;
    for (int i = 0; i < 32; i++) {
        uint8_t x = a[i] ^ b[i];            /* 1-bits mark the places that differ */
        while (x) { count += x & 1; x >>= 1; }
    }
    return count;
}

int main(int argc, char **argv) {
    const char *demo[2] = { "abc", "abd" };
    const char **inputs = demo;
    int n = 2;

    if (argc > 1) {                          /* use the user's own text instead */
        inputs = (const char **)(argv + 1);
        n = argc - 1;
    }

    all_hashes first = hash_all(inputs[0]);
    all_hashes second = first;
    show(inputs[0], &first);

    for (int i = 1; i < n; i++) {
        all_hashes r = hash_all(inputs[i]);
        show(inputs[i], &r);
        if (i == 1) second = r;              /* keep it for the bit count below */
    }

    /* With two inputs, show the "avalanche effect": a tiny change in the
     * input flips about half of the output bits (around 128 of 256). */
    if (n == 2) {
        printf("Bits changed from \"%s\" to \"%s\" (out of 256):\n", inputs[0], inputs[1]);
        printf("  %-11s %d\n", "SHA-256", bits_changed(first.sha256, second.sha256));
        printf("  %-11s %d\n", "SHA3-256", bits_changed(first.sha3, second.sha3));
        printf("  %-11s %d\n", "Keccak-256", bits_changed(first.keccak, second.keccak));
    }
    return 0;
}