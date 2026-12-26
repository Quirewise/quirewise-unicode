/*
 * Official NFKC_CF conformance from Unicode 18.0.0
 * DerivedNormalizationProps.txt: every NFKC_CF row (including scalar ranges
 * and empty removals) is checked through qwu_nfkc_casefold().
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "quirewise/unicode/unicode.h"

#ifndef QWU_NFKC_CF_TEST_FILE
#define QWU_NFKC_CF_TEST_FILE "tests/data/DerivedNormalizationProps-18.txt"
#endif

static size_t parse_mapping(const char *p, uint32_t *out, size_t capacity) {
    size_t count = 0u;
    while (*p != '\0' && *p != ';' && *p != '#' && *p != '\n' &&
           *p != '\r') {
        char *end = NULL;
        unsigned long value;
        while (*p == ' ' || *p == '\t') p++;
        if (*p == '\0' || *p == ';' || *p == '#' || *p == '\n' ||
            *p == '\r') {
            break;
        }
        value = strtoul(p, &end, 16);
        if (end == p || count >= capacity) return capacity + 1u;
        out[count++] = (uint32_t)value;
        p = end;
    }
    return count;
}

int main(void) {
    FILE *file = fopen(QWU_NFKC_CF_TEST_FILE, "rb");
    char line[16384];
    size_t rows = 0u, scalars_tested = 0u, failures = 0u;
    unsigned long line_number = 0u;
    if (file == NULL) {
        fprintf(stderr, "NFKC_CF conformance: cannot open %s\n",
                QWU_NFKC_CF_TEST_FILE);
        return 1;
    }
    while (fgets(line, sizeof(line), file) != NULL) {
        char *p = line;
        char *semi;
        uint32_t range_start, range_end, scalar;
        uint32_t expected[64];
        size_t expected_count;
        line_number++;
        while (*p == ' ' || *p == '\t') p++;
        if (*p == '\0' || *p == '#' || *p == '\n' || *p == '\r') continue;
        semi = strchr(p, ';');
        if (semi == NULL) continue;
        *semi = '\0';
        {
            char *dots = strstr(p, "..");
            char *end = NULL;
            range_start = (uint32_t)strtoul(p, &end, 16);
            if (end == p) continue;
            if (dots != NULL) {
                range_end = (uint32_t)strtoul(dots + 2, &end, 16);
            } else {
                range_end = range_start;
            }
        }
        p = semi + 1;
        while (*p == ' ' || *p == '\t') p++;
        if (strncmp(p, "NFKC_CF", 7u) != 0) continue;
        p += 7;
        while (*p == ' ' || *p == '\t') p++;
        if (*p != ';') continue;
        p++;
        expected_count = parse_mapping(p, expected, 64u);
        if (expected_count > 64u || range_end < range_start) {
            fprintf(stderr,
                    "NFKC_CF conformance: line %lu parse/range error\n",
                    line_number);
            failures++;
            continue;
        }
        rows++;
        for (scalar = range_start; scalar <= range_end; scalar++) {
            uint32_t actual[64];
            size_t actual_count = 99u;
            int ok = qwu_nfkc_casefold(&scalar, 1u, actual, 64u,
                                       &actual_count);
            scalars_tested++;
            if (!ok || actual_count != expected_count ||
                (expected_count != 0u &&
                 memcmp(actual, expected,
                        expected_count * sizeof(uint32_t)) != 0)) {
                if (failures < 5u) {
                    fprintf(stderr,
                            "NFKC_CF conformance: line %lu U+%04X expected "
                            "%lu actual %lu (ok=%d)\n",
                            line_number, (unsigned)scalar,
                            (unsigned long)expected_count,
                            (unsigned long)actual_count, ok);
                }
                failures++;
            }
            if (scalar == 0xFFFFFFFFu) break;
        }
    }
    fclose(file);
    printf("NFKC_CF conformance: rows=%lu scalars=%lu failures=%lu\n",
           (unsigned long)rows, (unsigned long)scalars_tested,
           (unsigned long)failures);
    return failures != 0u ? 1 : 0;
}
