/*
 * Official UAX #29 break-test conformance for the scalar count APIs.
 *
 * Reads Unicode 18.0.0 GraphemeBreakTest.txt, WordBreakTest.txt and
 * SentenceBreakTest.txt and checks that the number of segments reported by
 * qwu_grapheme_cluster_count / qwu_word_boundary_count /
 * qwu_sentence_boundary_count equals the number of grapheme, word or
 * sentence clusters delimited by the file's division markers.
 *
 * The fixtures are byte-identical copies of the Unicode Character Database
 * files (Unicode License v3); see README/CHANGELOG for provenance and SHA-256.
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "quirewise/unicode/unicode.h"

#ifndef QWU_UAX29_DATA_DIR
#define QWU_UAX29_DATA_DIR "tests/data"
#endif

#define LINE_CAPACITY 65536u
#define SCALAR_CAPACITY 32768u

typedef size_t (*QwuUax29CountFn)(const uint32_t *scalars, size_t count);
typedef size_t (*QwuUax29BoundariesFn)(const uint32_t *scalars, size_t count,
                                       size_t *offsets, size_t capacity);

static int is_division(const char *p) {
    return (unsigned char)p[0] == 0xC3u && (unsigned char)p[1] == 0xB7u;
}

static int is_non_division(const char *p) {
    return (unsigned char)p[0] == 0xC3u && (unsigned char)p[1] == 0x97u;
}

static int check_file(const char *name, const char *kind,
                      QwuUax29CountFn count_fn,
                      QwuUax29BoundariesFn boundaries_fn,
                      int encoded_grapheme, size_t *rows_out,
                      size_t *failures_out) {
    char path[4096];
    char line[LINE_CAPACITY];
    uint32_t *scalars;
    size_t *expected_offsets;
    size_t *actual_offsets;
    uint8_t *utf8 = NULL;
    uint16_t *utf16 = NULL;
    size_t *byte_prefix = NULL;
    size_t *unit_prefix = NULL;
    FILE *file;
    size_t rows = 0u, failures = 0u;
    unsigned long line_number = 0u;
    snprintf(path, sizeof(path), "%s/%s", QWU_UAX29_DATA_DIR, name);
    file = fopen(path, "rb");
    if (file == NULL) {
        fprintf(stderr, "uax29 conformance: cannot open %s\n", path);
        *rows_out = 0u;
        *failures_out = 1u;
        return 1;
    }
    scalars = (uint32_t *)malloc(SCALAR_CAPACITY * sizeof(uint32_t));
    expected_offsets =
        (size_t *)malloc((SCALAR_CAPACITY + 1u) * sizeof(size_t));
    actual_offsets =
        (size_t *)malloc((SCALAR_CAPACITY + 1u) * sizeof(size_t));
    if (encoded_grapheme) {
        utf8 = (uint8_t *)malloc(SCALAR_CAPACITY * 4u);
        utf16 = (uint16_t *)malloc(SCALAR_CAPACITY * 2u * sizeof(uint16_t));
        byte_prefix =
            (size_t *)malloc((SCALAR_CAPACITY + 1u) * sizeof(size_t));
        unit_prefix =
            (size_t *)malloc((SCALAR_CAPACITY + 1u) * sizeof(size_t));
    }
    if (scalars == NULL || expected_offsets == NULL || actual_offsets == NULL ||
        (encoded_grapheme &&
         (utf8 == NULL || utf16 == NULL || byte_prefix == NULL ||
          unit_prefix == NULL))) {
        free(scalars);
        free(expected_offsets);
        free(actual_offsets);
        free(utf8);
        free(utf16);
        free(byte_prefix);
        free(unit_prefix);
        fclose(file);
        *rows_out = 0u;
        *failures_out = 1u;
        return 1;
    }
    while (fgets(line, sizeof(line), file) != NULL) {
        char *p = line;
        size_t scalar_count = 0u;
        size_t expected_count = 0u;
        size_t expected;
        size_t actual;
        int parse_error = 0;
        line_number++;
        while (*p == ' ' || *p == '\t') p++;
        if (*p == '\0' || *p == '\n' || *p == '\r' || *p == '#') {
            continue;
        }
        while (*p != '\0' && *p != '#') {
            while (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n') {
                p++;
            }
            if (*p == '\0' || *p == '#') break;
            if (is_division(p)) {
                if (expected_count >= SCALAR_CAPACITY + 1u) {
                    parse_error = 1;
                    break;
                }
                expected_offsets[expected_count++] = scalar_count;
                p += 2;
            } else if (is_non_division(p)) {
                p += 2;
            } else {
                char *end = NULL;
                unsigned long value;
                if (scalar_count >= SCALAR_CAPACITY) {
                    parse_error = 1;
                    break;
                }
                value = strtoul(p, &end, 16);
                if (end == p) {
                    parse_error = 1;
                    break;
                }
                scalars[scalar_count++] = (uint32_t)value;
                p = end;
            }
        }
        if (parse_error || scalar_count == 0u || expected_count < 2u) {
            fprintf(stderr,
                    "uax29 conformance: %s line %lu parse error or empty row\n",
                    name, line_number);
            failures++;
            continue;
        }
        expected = expected_count - 1u;
        actual = count_fn(scalars, scalar_count);
        rows++;
        if (actual != expected) {
            if (failures < 4u) {
                fprintf(stderr,
                        "uax29 conformance: %s line %lu expected=%lu actual=%lu\n",
                        name, line_number, (unsigned long)expected,
                        (unsigned long)actual);
            }
            failures++;
            continue;
        }
        {
            size_t actual_offsets_count = boundaries_fn(
                scalars, scalar_count, actual_offsets,
                SCALAR_CAPACITY + 1u);
            size_t k;
            if (actual_offsets_count != expected_count) {
                if (failures < 4u) {
                    fprintf(stderr,
                            "uax29 conformance: %s line %lu boundaries "
                            "expected=%lu actual=%lu\n",
                            name, line_number,
                            (unsigned long)expected_count,
                            (unsigned long)actual_offsets_count);
                }
                failures++;
                continue;
            }
            for (k = 0u; k < expected_count; k++) {
                if (actual_offsets[k] != expected_offsets[k]) {
                    if (failures < 4u) {
                        fprintf(stderr,
                                "uax29 conformance: %s line %lu offset %lu "
                                "expected=%lu actual=%lu\n",
                                name, line_number, (unsigned long)k,
                                (unsigned long)expected_offsets[k],
                                (unsigned long)actual_offsets[k]);
                    }
                    failures++;
                    break;
                }
            }
            if (failures == 0u && encoded_grapheme) {
                size_t i;
                size_t byte_pos = 0u;
                size_t unit_pos = 0u;
                size_t encoded_count;
                byte_prefix[0] = 0u;
                unit_prefix[0] = 0u;
                for (i = 0u; i < scalar_count; i++) {
                    uint32_t cp = scalars[i];
                    if (cp <= 0x7Fu) {
                        utf8[byte_pos++] = (uint8_t)cp;
                    } else if (cp <= 0x7FFu) {
                        utf8[byte_pos++] = (uint8_t)(0xC0u | (cp >> 6));
                        utf8[byte_pos++] = (uint8_t)(0x80u | (cp & 0x3Fu));
                    } else if (cp <= 0xFFFFu) {
                        utf8[byte_pos++] = (uint8_t)(0xE0u | (cp >> 12));
                        utf8[byte_pos++] =
                            (uint8_t)(0x80u | ((cp >> 6) & 0x3Fu));
                        utf8[byte_pos++] = (uint8_t)(0x80u | (cp & 0x3Fu));
                    } else {
                        utf8[byte_pos++] = (uint8_t)(0xF0u | (cp >> 18));
                        utf8[byte_pos++] =
                            (uint8_t)(0x80u | ((cp >> 12) & 0x3Fu));
                        utf8[byte_pos++] =
                            (uint8_t)(0x80u | ((cp >> 6) & 0x3Fu));
                        utf8[byte_pos++] = (uint8_t)(0x80u | (cp & 0x3Fu));
                    }
                    if (cp <= 0xFFFFu) {
                        utf16[unit_pos++] = (uint16_t)cp;
                    } else {
                        uint32_t value = cp - 0x10000u;
                        utf16[unit_pos++] =
                            (uint16_t)(0xD800u | (value >> 10));
                        utf16[unit_pos++] =
                            (uint16_t)(0xDC00u | (value & 0x3FFu));
                    }
                    byte_prefix[i + 1u] = byte_pos;
                    unit_prefix[i + 1u] = unit_pos;
                }
                encoded_count = qwu_grapheme_boundaries_utf8(
                    utf8, byte_pos, actual_offsets, SCALAR_CAPACITY + 1u);
                if (encoded_count != expected_count) {
                    failures++;
                } else {
                    for (k = 0u; k < expected_count; k++) {
                        if (actual_offsets[k] !=
                            byte_prefix[expected_offsets[k]]) {
                            failures++;
                            break;
                        }
                    }
                }
                encoded_count = qwu_grapheme_boundaries_utf16(
                    utf16, unit_pos, actual_offsets, SCALAR_CAPACITY + 1u);
                if (encoded_count != expected_count) {
                    failures++;
                } else {
                    for (k = 0u; k < expected_count; k++) {
                        if (actual_offsets[k] !=
                            unit_prefix[expected_offsets[k]]) {
                            failures++;
                            break;
                        }
                    }
                }
            }
        }
    }
    free(unit_prefix);
    free(byte_prefix);
    free(utf16);
    free(utf8);
    free(actual_offsets);
    free(expected_offsets);
    free(scalars);
    fclose(file);
    printf("uax29 conformance: %-9s rows=%lu failures=%lu\n", kind,
           (unsigned long)rows, (unsigned long)failures);
    *rows_out = rows;
    *failures_out = failures;
    return failures == 0u ? 0 : 1;
}

int main(void) {
    size_t grapheme_rows = 0u, grapheme_failures = 0u;
    size_t word_rows = 0u, word_failures = 0u;
    size_t sentence_rows = 0u, sentence_failures = 0u;
    int failed = 0;
    failed |= check_file("GraphemeBreakTest.txt", "grapheme",
                         qwu_grapheme_cluster_count,
                         qwu_grapheme_boundaries, 1, &grapheme_rows,
                         &grapheme_failures);
    failed |= check_file("WordBreakTest.txt", "word",
                         qwu_word_boundary_count, qwu_word_boundaries,
                         0, &word_rows,
                         &word_failures);
    failed |= check_file("SentenceBreakTest.txt", "sentence",
                         qwu_sentence_boundary_count,
                         qwu_sentence_boundaries, 0, &sentence_rows,
                         &sentence_failures);
    printf("uax29 conformance total: rows=%lu failures=%lu\n",
           (unsigned long)(grapheme_rows + word_rows + sentence_rows),
           (unsigned long)(grapheme_failures + word_failures +
                           sentence_failures));
    return failed != 0 ? 1 : 0;
}
