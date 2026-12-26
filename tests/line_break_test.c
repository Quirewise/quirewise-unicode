/*
 * Default UAX #14 line breaking tests (Unicode 18.0.0).
 *
 * The data file tests/data/LineBreakTest-18.txt is the official Unicode
 * Character Database test (© 2026 Unicode, Inc.; Unicode License v3,
 * https://www.unicode.org/terms_of_use.html), fetched from
 * https://www.unicode.org/Public/18.0.0/ucd/auxiliary/LineBreakTest.txt
 * on 2026-12-23 (SHA-256
 * fd9ff9eca411080085b41471bba79ae19d9db2e16924f9770b8509f1affd3f95).
 */

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "quirewise/unicode/unicode.h"

static int g_checks;
static int g_failures;

#define CHECK(condition, label)                                               \
    do {                                                                      \
        g_checks++;                                                           \
        if (!(condition)) {                                                   \
            g_failures++;                                                     \
            fprintf(stderr, "FAIL(%s:%d): %s\n", __FILE__, __LINE__, label); \
        }                                                                     \
    } while (0)

#define MAX_CPS 512u
#define MAX_OFFSETS (MAX_CPS + 1u)

static int is_hex_digit(char c) {
    return (c >= '0' && c <= '9') || (c >= 'a' && c <= 'f') ||
           (c >= 'A' && c <= 'F');
}

static unsigned hex_value(char c) {
    if (c >= '0' && c <= '9') return (unsigned)(c - '0');
    if (c >= 'a' && c <= 'f') return (unsigned)(c - 'a' + 10);
    return (unsigned)(c - 'A' + 10);
}

/* Parses one LineBreakTest row into scalars and expected break offsets. */
static int parse_row(const char *line, uint32_t *cps, size_t *cp_count,
                     size_t *expected, size_t *expected_count) {
    const char *p = line;
    int pending_break = 0;
    int at_start = 1;
    *cp_count = 0u;
    *expected_count = 0u;
    for (;;) {
        unsigned value = 0u;
        size_t digits = 0u;
        while (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n') p++;
        if (*p == '\0' || *p == '#') break;
        if ((unsigned char)p[0] == 0xC3u &&
            ((unsigned char)p[1] == 0x97u ||
             (unsigned char)p[1] == 0xB7u)) {
            pending_break = (unsigned char)p[1] == 0xB7u;
            p += 2;
            continue;
        }
        while (is_hex_digit(*p)) {
            if (digits >= 6u) return 0;
            value = value * 16u + hex_value(*p++);
            digits++;
        }
        if (digits == 0u || value > 0x10FFFFu || *cp_count >= MAX_CPS ||
            (*p != '\0' && *p != ' ' && *p != '\t' && *p != '\r' &&
             *p != '\n' && *p != '#')) {
            return 0;
        }
        if (!at_start && pending_break) {
            expected[(*expected_count)++] = *cp_count;
        }
        at_start = 0;
        cps[(*cp_count)++] = (uint32_t)value;
    }
    if (*cp_count == 0u) return 0;
    if (pending_break) {
        expected[(*expected_count)++] = *cp_count;
    }
    return 1;
}

static void expect_offsets(const uint32_t *cps, size_t count,
                           const size_t *expected, size_t expected_count,
                           const char *label) {
    size_t got[MAX_OFFSETS];
    size_t written;
    memset(got, 0xA5, sizeof(got));
    CHECK(qwu_line_break_count(cps, count) == expected_count, label);
    CHECK(qwu_line_break_offsets(cps, count, NULL, 0u) == expected_count,
          label);
    written = qwu_line_break_offsets(cps, count, got, MAX_OFFSETS);
    CHECK(written == expected_count, label);
    CHECK(written == expected_count &&
              memcmp(got, expected, expected_count * sizeof(size_t)) == 0,
          label);
}

static void test_api_edges(void) {
    static const uint32_t one[] = {0x0041u};
    static const uint32_t empty_pair[] = {0x0028u, 0x0029u};
    static const uint32_t a_space_b[] = {0x0061u, 0x0020u, 0x0062u};
    static const uint32_t crlf[] = {0x000Du, 0x000Au};
    static const uint32_t crlf_a[] = {0x000Du, 0x000Au, 0x0041u};
    static const uint32_t zw_a[] = {0x200Bu, 0x0041u};
    static const uint32_t zw_space_a[] = {0x200Bu, 0x0020u, 0x0041u};
    static const uint32_t ri4[] = {0x1F1E6u, 0x1F1E7u, 0x1F1E8u, 0x1F1E9u};
    static const size_t exp_one[] = {1u};
    static const size_t exp_pair[] = {2u};
    static const size_t exp_asb[] = {2u, 3u};
    static const size_t exp_crlf_a[] = {2u, 3u};
    static const size_t exp_zw_a[] = {1u, 2u};
    static const size_t exp_zw_space_a[] = {2u, 3u};
    static const size_t exp_ri4[] = {2u, 4u};
    size_t probe[4] = {77u, 77u, 77u, 77u};

    CHECK(qwu_line_break_count(NULL, 3u) == 0u &&
              qwu_line_break_offsets(NULL, 3u, probe, 4u) == 0u &&
              probe[0] == 77u,
          "NULL scalars");
    CHECK(qwu_line_break_count(one, 0u) == 0u &&
              qwu_line_break_offsets(one, 0u, probe, 4u) == 0u &&
              probe[0] == 77u,
          "empty scalars");
    expect_offsets(one, 1u, exp_one, 1u, "single scalar");
    expect_offsets(empty_pair, 2u, exp_pair, 1u, "empty parentheses");
    expect_offsets(a_space_b, 3u, exp_asb, 2u, "a space b");
    expect_offsets(crlf, 2u, exp_pair, 1u, "CR LF");
    expect_offsets(crlf_a, 3u, exp_crlf_a, 2u, "CR LF A");
    expect_offsets(zw_a, 2u, exp_zw_a, 2u, "ZW A");
    expect_offsets(zw_space_a, 3u, exp_zw_space_a, 2u, "ZW SP A");
    expect_offsets(ri4, 4u, exp_ri4, 2u, "four regional indicators");

    {
        size_t needed = qwu_line_break_offsets(a_space_b, 3u, NULL, 0u);
        CHECK(needed == 2u, "query count");
        CHECK(qwu_line_break_offsets(a_space_b, 3u, probe, 1u) == needed &&
                  probe[0] == 77u && probe[1] == 77u,
              "too-small capacity writes nothing");
        CHECK(qwu_line_break_offsets(a_space_b, 3u, probe, needed) ==
                  needed &&
                  probe[0] == 2u && probe[1] == 3u,
              "exact capacity writes offsets");
    }
}

static void test_official_conformance(void) {
    FILE *file = fopen(QWU_LINE_BREAK_TEST_FILE, "rb");
    char line[65536];
    size_t total = 0u;
    size_t failed = 0u;
    CHECK(file != NULL, "open LineBreakTest-18.txt");
    if (file == NULL) {
        return;
    }
    while (fgets(line, (int)sizeof(line), file) != NULL) {
        uint32_t cps[MAX_CPS];
        size_t expected[MAX_OFFSETS];
        size_t got[MAX_OFFSETS];
        size_t cp_count = 0u;
        size_t expected_count = 0u;
        size_t written;
        size_t needed;
        size_t counted;
        const char *p = line;
        while (*p == ' ' || *p == '\t') p++;
        if (*p == '\0' || *p == '\n' || *p == '\r' || *p == '#') continue;
        if (!parse_row(line, cps, &cp_count, expected, &expected_count)) {
            fprintf(stderr, "malformed LineBreakTest row %lu (len=%lu): %.120s\n",
                    (unsigned long)(total + failed + 1u),
                    (unsigned long)strlen(line), line);
            failed++;
            continue;
        }
        total++;
        memset(got, 0xA5, sizeof(got));
        needed = qwu_line_break_offsets(cps, cp_count, NULL, 0u);
        counted = qwu_line_break_count(cps, cp_count);
        written = qwu_line_break_offsets(cps, cp_count, got, MAX_OFFSETS);
        if (needed != expected_count || counted != expected_count ||
            written != expected_count ||
            memcmp(got, expected, expected_count * sizeof(size_t)) != 0) {
            failed++;
            if (failed <= 20u) {
                size_t i;
                fprintf(stderr,
                        "line break mismatch row %lu: expected=%lu count=%lu offsets=%lu\n",
                        (unsigned long)total, (unsigned long)expected_count,
                        (unsigned long)counted, (unsigned long)written);
                fprintf(stderr, "  scalars:");
                for (i = 0u; i < cp_count; i++) {
                    fprintf(stderr, " %04X", cps[i]);
                }
                fprintf(stderr, "\n");
            }
        }
    }
    fclose(file);
    CHECK(total == 19346u, "official row count");
    CHECK(failed == 0u, "official conformance failures");
    printf("line_break_test: %lu official cases, %lu failures, %d checks\n",
           (unsigned long)total, (unsigned long)failed, g_checks);
}

static void test_long_runs(void) {
    const size_t n = 80000u;
    const size_t ri_breaks = 40001u;
    uint32_t *seq = (uint32_t *)malloc((n + 1u) * sizeof(uint32_t));
    size_t *offsets = (size_t *)malloc((n / 2u + 2u) * sizeof(size_t));
    size_t i;
    size_t written;
    CHECK(seq != NULL && offsets != NULL, "long-run buffers allocated");
    if (seq == NULL || offsets == NULL) {
        free(seq);
        free(offsets);
        return;
    }
    seq[0] = 0x0041u; /* AL */
    for (i = 1u; i <= n; i++) seq[i] = 0x0301u; /* CM run attached to AL */
    CHECK(qwu_line_break_count(seq, n + 1u) == 1u, "AL+CM long run count");
    CHECK(qwu_line_break_offsets(seq, n + 1u, offsets, n / 2u + 2u) == 1u &&
              offsets[0] == n + 1u, "AL+CM long run offsets");
    seq[0] = 0x0020u; /* SP: first CM is a standalone AL, rest attach */
    CHECK(qwu_line_break_count(seq, n + 1u) == 2u, "SP+CM long run count");
    CHECK(qwu_line_break_offsets(seq, n + 1u, offsets, n / 2u + 2u) == 2u &&
              offsets[0] == 1u && offsets[1] == n + 1u,
          "SP+CM long run offsets");
    for (i = 0u; i <= n; i++) seq[i] = 0x1F1E6u; /* RI run */
    CHECK(qwu_line_break_count(seq, n + 1u) == ri_breaks,
          "RI long run count");
    written = qwu_line_break_offsets(seq, n + 1u, offsets, n / 2u + 2u);
    CHECK(written == ri_breaks && offsets[0] == 2u && offsets[1] == 4u &&
              offsets[written - 1u] == n + 1u, "RI long run offsets");
    free(offsets);
    free(seq);
}

int main(void) {
    test_api_edges();
    test_long_runs();
    test_official_conformance();
    if (g_failures != 0) {
        fprintf(stderr, "line_break_test: %d failures/%d checks\n", g_failures,
                g_checks);
        return 1;
    }
    return 0;
}
