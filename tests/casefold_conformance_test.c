/*
 * Official Unicode CaseFolding.txt conformance for qwu_casefold().
 *
 * Uses every C (common) and F (full) row of Unicode 18.0.0 CaseFolding.txt:
 * maps the source scalar through qwu_casefold and compares the exact output
 * sequence. Simple (S) and Turkic (T) rows are outside qwu_casefold's
 * documented full-case-folding contract and are counted but not asserted.
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "quirewise/unicode/unicode.h"

#ifndef QWU_CASEFOLDING_TEST_FILE
#define QWU_CASEFOLDING_TEST_FILE "tests/data/CaseFolding.txt"
#endif

static size_t parse_hex_list(const char *text, uint32_t *out, size_t capacity) {
    size_t count = 0u;
    const char *p = text;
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
    FILE *file = fopen(QWU_CASEFOLDING_TEST_FILE, "rb");
    char line[8192];
    size_t rows = 0u, failures = 0u, simple_or_turkic = 0u;
    unsigned long line_number = 0u;
    if (file == NULL) {
        fprintf(stderr, "casefold conformance: cannot open %s\n",
                QWU_CASEFOLDING_TEST_FILE);
        return 1;
    }
    while (fgets(line, sizeof(line), file) != NULL) {
        char *p = line;
        char *semi;
        char status;
        uint32_t source;
        uint32_t expected[16];
        uint32_t actual[16];
        size_t expected_count;
        size_t actual_count;
        uint32_t input[1];
        line_number++;
        while (*p == ' ' || *p == '\t') p++;
        if (*p == '\0' || *p == '#' || *p == '\n' || *p == '\r') continue;
        semi = strchr(p, ';');
        if (semi == NULL) continue;
        *semi = '\0';
        source = (uint32_t)strtoul(p, NULL, 16);
        p = semi + 1;
        while (*p == ' ' || *p == '\t') p++;
        status = *p;
        semi = strchr(p, ';');
        if (semi == NULL) continue;
        p = semi + 1;
        expected_count = parse_hex_list(p, expected, 16u);
        if (expected_count > 16u) {
            fprintf(stderr,
                    "casefold conformance: line %lu mapping too long\n",
                    line_number);
            failures++;
            continue;
        }
        if (status == 'S' || status == 'T') {
            simple_or_turkic++;
            continue;
        }
        if (status != 'C' && status != 'F') continue;
        rows++;
        input[0] = source;
        actual_count = qwu_casefold(input, 1u, actual, 16u);
        if (actual_count != expected_count ||
            (expected_count != 0u &&
             memcmp(expected, actual, expected_count * sizeof(uint32_t)) !=
                 0)) {
            if (failures < 5u) {
                fprintf(stderr,
                        "casefold conformance: line %lu U+%04X expected %lu "
                        "actual %lu\n",
                        line_number, (unsigned)source,
                        (unsigned long)expected_count,
                        (unsigned long)actual_count);
            }
            failures++;
        }
    }
    fclose(file);
    printf("casefold conformance: rows=%lu failures=%lu "
           "simple_turkic_skipped=%lu\n",
           (unsigned long)rows, (unsigned long)failures,
           (unsigned long)simple_or_turkic);
    return failures != 0u ? 1 : 0;
}
