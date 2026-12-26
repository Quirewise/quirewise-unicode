/*
 * Official Unicode 18.0.0 NormalizationTest.txt conformance for the encoded
 * UTF-8 and UTF-16 normalizers (NFD, NFC, NFKD, NFKC).
 *
 * Data: © 2026 Unicode, Inc.; Unicode License v3
 * (https://www.unicode.org/terms_of_use.html), fetched from
 * https://www.unicode.org/Public/18.0.0/ucd/NormalizationTest.txt
 * on 2026-12-23 (SHA-256
 * 25a50d816764b04abfb4a646d3eb2b2a803284c3873d9a06757b94fe4513dde3).
 * For every row c1..c5, all four forms are checked through both the
 * explicit form-specific length/write functions and the generic
 * qwu_utf8_normalize / qwu_utf16_normalize dispatchers.
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "quirewise/unicode/unicode.h"

#ifndef QWU_NORMALIZATION_TEST_FILE
#define QWU_NORMALIZATION_TEST_FILE "tests/data/NormalizationTest-18.txt"
#endif

#define MAX_SCALARS 32u
#define MAX_UTF8 128u
#define MAX_UTF16 64u

typedef struct Column {
    uint32_t scalars[MAX_SCALARS];
    size_t count;
    uint8_t utf8[MAX_UTF8];
    size_t utf8_len;
    uint16_t utf16[MAX_UTF16];
    size_t utf16_len;
} Column;

static int parse_hex_field(const char *start, const char *end, Column *out) {
    const char *p = start;
    out->count = 0u;
    while (p < end) {
        unsigned long value = 0ul;
        int digits = 0;
        while (p < end && *p == ' ') p++;
        if (p >= end) break;
        while (p < end) {
            char c = *p;
            unsigned digit;
            if (c >= '0' && c <= '9') digit = (unsigned)(c - '0');
            else if (c >= 'A' && c <= 'F') digit = (unsigned)(c - 'A' + 10);
            else if (c >= 'a' && c <= 'f') digit = (unsigned)(c - 'a' + 10);
            else break;
            value = value * 16ul + digit;
            p++;
            digits++;
        }
        if (digits == 0 || value > 0x10FFFFul || out->count >= MAX_SCALARS) {
            return 0;
        }
        out->scalars[out->count++] = (uint32_t)value;
    }
    return out->count > 0u;
}

static int encode_column(Column *column) {
    size_t i;
    column->utf8_len = 0u;
    column->utf16_len = 0u;
    for (i = 0u; i < column->count; i++) {
        size_t used = qwu_utf8_encode_scalar(
            column->scalars[i], column->utf8 + column->utf8_len);
        if (used == 0u) return 0;
        column->utf8_len += used;
        used = qwu_utf16_encode_scalar(
            column->scalars[i], column->utf16 + column->utf16_len);
        if (used == 0u) return 0;
        column->utf16_len += used;
    }
    return 1;
}

static int utf8_equal(const uint8_t *a, size_t alen, const uint8_t *b,
                      size_t blen) {
    return alen == blen && (alen == 0u || memcmp(a, b, alen) == 0);
}

static int utf16_equal(const uint16_t *a, size_t alen, const uint16_t *b,
                       size_t blen) {
    return alen == blen && (alen == 0u || memcmp(a, b, alen * sizeof(uint16_t)) == 0);
}

static const char *k_form_names[4] = {"NFD", "NFC", "NFKD", "NFKC"};
static const QwuNormalizationForm k_forms[4] = {
    QWU_NF_NFD, QWU_NF_NFC, QWU_NF_NFKD, QWU_NF_NFKC
};

typedef size_t (*Utf8LengthFn)(const uint8_t *, size_t, int *);
typedef size_t (*Utf16LengthFn)(const uint16_t *, size_t, int *);
typedef int (*Utf8WriteFn)(const uint8_t *, size_t, uint8_t *, size_t, size_t *);
typedef int (*Utf16WriteFn)(const uint16_t *, size_t, uint16_t *, size_t, size_t *);

static size_t utf8_len_dispatch(const uint8_t *b, size_t n, QwuNormalizationForm f, int *v) {
    return qwu_utf8_normalize_length(b, n, f, v);
}
static size_t utf16_len_dispatch(const uint16_t *u, size_t n, QwuNormalizationForm f, int *v) {
    return qwu_utf16_normalize_length(u, n, f, v);
}

static Utf8LengthFn k_utf8_length[4] = {
    qwu_utf8_nfd_normalize_length, qwu_utf8_nfc_normalize_length,
    qwu_utf8_nfkd_normalize_length, qwu_utf8_nfkc_normalize_length
};
static Utf16LengthFn k_utf16_length[4] = {
    qwu_utf16_nfd_normalize_length, qwu_utf16_nfc_normalize_length,
    qwu_utf16_nfkd_normalize_length, qwu_utf16_nfkc_normalize_length
};
static Utf8WriteFn k_utf8_write[4] = {
    qwu_utf8_nfd_normalize, qwu_utf8_nfc_normalize,
    qwu_utf8_nfkd_normalize, qwu_utf8_nfkc_normalize
};
static Utf16WriteFn k_utf16_write[4] = {
    qwu_utf16_nfd_normalize, qwu_utf16_nfc_normalize,
    qwu_utf16_nfkd_normalize, qwu_utf16_nfkc_normalize
};

static void print_scalars(const uint32_t *s, size_t n) {
    size_t i;
    for (i = 0u; i < n; i++) fprintf(stderr, " %04X", s[i]);
}

int main(int argc, char **argv) {
    FILE *file;
    char line[16384];
    size_t line_no = 0u, rows = 0u, transforms = 0u, failures = 0u, shown = 0u;
    file = fopen(argc >= 2 ? argv[1] : QWU_NORMALIZATION_TEST_FILE, "rb");
    if (file == NULL) {
        perror("fopen");
        return 2;
    }
    while (fgets(line, (int)sizeof(line), file) != NULL) {
        char *end;
        char *field_start;
        Column columns[5];
        int column;
        size_t i;
        int form_index;
        line_no++;
        if (line[0] == '\0' || line[0] == '\n' || line[0] == '\r' ||
            line[0] == '#' || line[0] == '@') {
            continue;
        }
        end = strchr(line, '#');
        if (end != NULL) *end = '\0';
        end = line + strlen(line);
        while (end > line && (end[-1] == '\n' || end[-1] == '\r' ||
                              end[-1] == ' ' || end[-1] == '\t')) {
            *--end = '\0';
        }
        field_start = line;
        column = 0;
        while (column < 5) {
            char *semicolon = strchr(field_start, ';');
            char *field_end = semicolon != NULL ? semicolon : end;
            if (!parse_hex_field(field_start, field_end, &columns[column]) ||
                !encode_column(&columns[column])) {
                fprintf(stderr, "parse/encode failed at line %lu col %d\n",
                        (unsigned long)line_no, column + 1);
                return 2;
            }
            column++;
            if (semicolon == NULL) break;
            field_start = semicolon + 1;
        }
        if (column != 5) {
            fprintf(stderr, "expected 5 columns at line %lu\n", (unsigned long)line_no);
            return 2;
        }
        rows++;
        for (form_index = 0; form_index < 4; form_index++) {
            for (i = 0u; i < 5u; i++) {
                int expected_index;
                Column *src = &columns[i];
                Column *expected;
                uint8_t out8[MAX_UTF8];
                uint8_t out8g[MAX_UTF8];
                uint16_t out16[MAX_UTF16];
                uint16_t out16g[MAX_UTF16];
                size_t n8 = 0u, n16 = 0u, n8g = 0u, n16g = 0u;
                size_t wanted8, wanted16, generic8, generic16;
                int valid8 = 0, valid16 = 0, gvalid8 = 0, gvalid16 = 0;
                int ok8, ok16, generic_ok8, generic_ok16;
                if (form_index == 0) { /* NFD */
                    expected_index = (i < 3u) ? 2 : 4;
                } else if (form_index == 1) { /* NFC */
                    expected_index = (i < 3u) ? 1 : 3;
                } else if (form_index == 2) { /* NFKD */
                    expected_index = 4;
                } else { /* NFKC */
                    expected_index = 3;
                }
                expected = &columns[expected_index];
                wanted8 = k_utf8_length[form_index](src->utf8, src->utf8_len, &valid8);
                wanted16 = k_utf16_length[form_index](src->utf16, src->utf16_len, &valid16);
                generic8 = utf8_len_dispatch(src->utf8, src->utf8_len, k_forms[form_index], &gvalid8);
                generic16 = utf16_len_dispatch(src->utf16, src->utf16_len, k_forms[form_index], &gvalid16);
                ok8 = k_utf8_write[form_index](src->utf8, src->utf8_len, out8, MAX_UTF8, &n8);
                ok16 = k_utf16_write[form_index](src->utf16, src->utf16_len, out16, MAX_UTF16, &n16);
                generic_ok8 = qwu_utf8_normalize(src->utf8, src->utf8_len, k_forms[form_index], out8g, MAX_UTF8, &n8g);
                generic_ok16 = qwu_utf16_normalize(src->utf16, src->utf16_len, k_forms[form_index], out16g, MAX_UTF16, &n16g);
                transforms++;
                if (!(valid8 == 1 && valid16 == 1 && gvalid8 == 1 && gvalid16 == 1 &&
                      ok8 == 1 && ok16 == 1 &&
                      generic_ok8 == 1 && generic_ok16 == 1 &&
                      n8 == expected->utf8_len && n16 == expected->utf16_len &&
                      n8g == expected->utf8_len && n16g == expected->utf16_len &&
                      wanted8 == expected->utf8_len && wanted16 == expected->utf16_len &&
                      generic8 == expected->utf8_len && generic16 == expected->utf16_len &&
                      utf8_equal(out8, n8, expected->utf8, expected->utf8_len) &&
                      utf16_equal(out16, n16, expected->utf16, expected->utf16_len) &&
                      utf8_equal(out8g, n8g, expected->utf8, expected->utf8_len) &&
                      utf16_equal(out16g, n16g, expected->utf16, expected->utf16_len))) {
                    failures++;
                    if (shown < 30u) {
                        shown++;
                        fprintf(stderr, "FAIL line %lu form %s src %lu expected c%lu\n",
                                (unsigned long)line_no, k_form_names[form_index],
                                (unsigned long)i + 1u, (unsigned long)expected_index + 1u);
                        fprintf(stderr, "  input:"); print_scalars(src->scalars, src->count);
                        fprintf(stderr, "\n  expected:"); print_scalars(expected->scalars, expected->count);
                        fprintf(stderr, "\n  got(utf8) len=%lu valid=%d ok=%d\n",
                                (unsigned long)n8, valid8, ok8);
                    }
                }
            }
        }
    }
    fclose(file);
    printf("normalization tests: lines=%lu rows=%lu transforms=%lu failures=%lu\n",
           (unsigned long)line_no, (unsigned long)rows,
           (unsigned long)transforms, (unsigned long)failures);
    return failures == 0u ? 0 : 1;
}
