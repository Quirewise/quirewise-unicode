#include "quirewise/unicode/unicode.h"

#include <cstdio>

int main() {
    const uint32_t lam_alef[] = {0x0644u, 0x0627u};
    /* "Caf<e-acute>. A" in UTF-8 bytes (C source stays ASCII-only). */
    const uint8_t text[] = {0x43u, 0x61u, 0x66u, 0xC3u, 0xA9u, 0x2Eu, 0x20u, 0x41u};
    const size_t text_len = sizeof text;
    uint32_t scalars[16];
    uint16_t units[16];
    uint8_t back8[16];
    size_t scalar_count = 0u;
    size_t unit_count = 0u;
    size_t byte_count = 0u;
    size_t boundaries = 0u;
    size_t offsets[8];
    int valid = 0;
    if (qwu_bidi_class(0x05D0u) != QWU_BIDI_R ||
        !qwu_is_arabic_ligature_sequence(lam_alef, 2u) ||
        qwu_abi_version() != QWU_ABI_VERSION) {
        return 1;
    }
    /* Smoke-check the newer encoded/boundary/length APIs from C++11. */
    if (!qwu_is_valid_utf8(text, text_len)) {
        return 1;
    }
    if (qwu_utf8_scalar_count(text, text_len, &valid) != 7u || !valid) {
        return 1;
    }
    if (!qwu_utf8_to_utf32(text, text_len, scalars, 16u, &scalar_count) || scalar_count != 7u) {
        return 1;
    }
    if (qwu_grapheme_cluster_count(scalars, scalar_count) != 7u ||
        qwu_grapheme_cluster_count_utf8(text, text_len) != 7u) {
        return 1;
    }
    boundaries = qwu_grapheme_boundaries_utf8(text, text_len, offsets, 8u);
    if (boundaries != 8u || offsets[0] != 0u || offsets[7] != text_len) {
        return 1;
    }
    if (qwu_grapheme_boundaries(scalars, scalar_count, offsets, 8u) != 8u) {
        return 1;
    }
    if (qwu_word_boundaries(scalars, scalar_count, offsets, 8u) < 2u ||
        qwu_sentence_boundaries(scalars, scalar_count, offsets, 8u) < 2u) {
        return 1;
    }
    if (qwu_normalization_quick_check_utf8(text, text_len, QWU_NF_NFC) == QWU_QC_NO) {
        return 1;
    }
    if (qwu_utf8_to_utf16_length(text, text_len, &valid) != 7u || !valid) {
        return 1;
    }
    if (!qwu_utf8_to_utf16(text, text_len, units, 16u, &unit_count) || unit_count != 7u) {
        return 1;
    }
    if (qwu_utf16_to_utf8_length(units, unit_count, &valid) != text_len || !valid) {
        return 1;
    }
    if (!qwu_utf16_to_utf8(units, unit_count, back8, 16u, &byte_count) ||
        byte_count != text_len) {
        return 1;
    }
    if (qwu_utf32_to_utf8_length(scalars, scalar_count, &valid) != text_len || !valid) {
        return 1;
    }
    if (qwu_utf16_to_utf32(units, unit_count, scalars, 16u, &scalar_count) != 1 ||
        scalar_count != 7u || qwu_is_valid_utf16(units, unit_count) != 1) {
        return 1;
    }
    {
        const uint32_t fold_in[] = {0x0041u, 0x00DFu, 0x0130u};
        const uint32_t compose_in[] = {0x0041u, 0x0300u};
        uint32_t scalar_at = 0u;
        uint32_t fold_out[8];
        double numeric_double = -7.0;
        QwuNumericValue numeric;
        if (qwu_decimal_digit_value(0x0660u) != 0 || qwu_digit_value(0x0660u) != 0 ||
            qwu_decimal_digit_value(0x00B2u) != -1 || qwu_digit_value(0x00B2u) != 2 ||
            qwu_hex_digit_value(0x0041u) != 10 || qwu_hex_digit_value(0x0067u) != -1) {
            return 1;
        }
        if (qwu_numeric_value(0x2153u, &numeric) != 1 ||
            numeric.numerator != 1 || numeric.denominator != 3u) {
            return 1;
        }
        if (qwu_numeric_value(0x0041u, &numeric) != 0 ||
            qwu_numeric_value_double(0x0F33u, &numeric_double) != 1 ||
            numeric_double != -0.5) {
            return 1;
        }
        if (qwu_casefold_length(fold_in, 3u) != 5u ||
            !qwu_casefold(fold_in, 3u, fold_out, 5u) ||
            qwu_nfkc_casefold_length(compose_in, 2u) != 2u) {
            return 1;
        }
        if (qwu_utf8_scalar_offset(text, text_len, 3u, &valid) != 3u || !valid ||
            qwu_utf8_scalar_index_at_offset(text, text_len, 4u, &valid) != 3u || !valid ||
            qwu_utf8_scalar_at(text, text_len, 3u, &scalar_at) != 1 ||
            scalar_at != 0x00E9u || qwu_utf16_scalar_at(units, unit_count, 1u, &scalar_at) != 1) {
            return 1;
        }
    }
    {
        const uint32_t words[] = {0x0061u, 0x0020u, 0x0062u};
        const uint32_t sentences[] = {0x0041u, 0x002Eu, 0x0020u, 0x0042u};
        const uint16_t pair16[] = {0x0041u, 0xD83Du, 0xDE00u, 0x0042u};
        if (qwu_ascii_hex_digit_value(0x0046u) != 15 ||
            qwu_ascii_hex_digit_value(0xFF10u) != -1) {
            return 1;
        }
        if (qwu_utf8_grapheme_cluster_index(text, text_len, 4u, &valid) != 3u || !valid ||
            qwu_utf8_grapheme_cluster_index(text, text_len, 9u, &valid) != 0u || valid) {
            return 1;
        }
        if (qwu_utf16_grapheme_cluster_index(pair16, 4u, 2u, &valid) != 1u || !valid ||
            qwu_utf16_grapheme_cluster_index(pair16, 4u, 4u, &valid) != 3u || !valid) {
            return 1;
        }
        if (qwu_utf8_grapheme_cluster_index(text, text_len, text_len, &valid) != 7u || !valid) {
            return 1;
        }
        if (qwu_word_segment_index(words, 3u, 1u, &valid) != 1u || !valid ||
            qwu_word_segment_index(words, 3u, 3u, &valid) != 3u || !valid ||
            qwu_sentence_segment_index(sentences, 4u, 3u, &valid) != 1u || !valid ||
            qwu_word_segment_index(words, 3u, 4u, &valid) != 0u || valid) {
            return 1;
        }
    }
    {
        const uint8_t s8[] = {0x41u, 0x42u, 0x43u};
        const uint8_t sz8[] = {0x53u, 0x74u, 0x72u, 0x61u, 0xC3u, 0x9Fu, 0x65u};
        const uint8_t cafe8[] = {0x63u, 0x61u, 0x66u, 0xC3u, 0xA9u};
        const uint16_t s16[] = {0x0041u, 0x0042u, 0x0043u};
        const uint16_t sz16[] = {0x0053u, 0x0074u, 0x0072u, 0x0061u, 0x00DFu, 0x0065u};
        const uint16_t cafe16[] = {0x0063u, 0x0061u, 0x0066u, 0x00E9u};
        uint8_t o8[32];
        uint16_t o16[16];
        size_t oc = 0u;
        if (qwu_utf8_casefold_length(s8, 3u, &valid) != 3u || !valid ||
            qwu_utf8_casefold(s8, 3u, o8, 32u, &oc) != 1 || oc != 3u ||
            o8[0] != 'a' || o8[1] != 'b' || o8[2] != 'c') {
            return 1;
        }
        if (qwu_utf8_casefold_length(sz8, 7u, &valid) != 7u ||
            qwu_utf8_casefold(sz8, 7u, o8, 32u, &oc) != 1 || oc != 7u ||
            o8[4] != 's' || o8[5] != 's' || o8[6] != 'e') {
            return 1;
        }
        if (qwu_utf8_case_map_length(cafe8, 5u, QWU_CASE_UPPER, &valid) != 5u || !valid ||
            qwu_utf8_case_map(cafe8, 5u, QWU_CASE_UPPER, o8, 32u, &oc) != 1 ||
            oc != 5u || o8[0] != 'C' || o8[3] != 0xC3u || o8[4] != 0x89u ||
            qwu_utf8_case_map(cafe8, 5u, (QwuCaseMapping)99, o8, 32u, &oc) != 0 || oc != 0u) {
            return 1;
        }
        if (qwu_utf16_casefold_length(s16, 3u, &valid) != 3u || !valid ||
            qwu_utf16_casefold(s16, 3u, o16, 16u, &oc) != 1 || oc != 3u ||
            o16[0] != 'a' || o16[1] != 'b' || o16[2] != 'c') {
            return 1;
        }
        if (qwu_utf16_casefold_length(sz16, 6u, &valid) != 7u ||
            qwu_utf16_casefold(sz16, 6u, o16, 16u, &oc) != 1 || oc != 7u ||
            o16[4] != 's' || o16[5] != 's' || o16[6] != 'e') {
            return 1;
        }
        if (qwu_utf16_case_map_length(cafe16, 4u, QWU_CASE_UPPER, &valid) != 4u || !valid ||
            qwu_utf16_case_map(cafe16, 4u, QWU_CASE_UPPER, o16, 16u, &oc) != 1 ||
            oc != 4u || o16[0] != 0x43u || o16[3] != 0x00C9u ||
            qwu_utf16_case_map(cafe16, 4u, (QwuCaseMapping)-1, o16, 16u, &oc) != 0 || oc != 0u) {
            return 1;
        }
    }
    {
        const uint8_t s8[] = {0x41u, 0x42u, 0x43u};
        const uint8_t sharp8[] = {0xE1u, 0xBAu, 0x9Eu};
        const uint16_t s16[] = {0x0041u, 0x0042u, 0x0043u};
        const uint16_t sharp16[] = {0x1E9Eu};
        const uint16_t sigma16[] = {0x03A3u, 0x03C2u};
        uint8_t o8[8];
        uint16_t o16[4];
        size_t oc = 0u;
        if (qwu_utf8_simple_casefold_length(s8, 3u, &valid) != 3u || !valid ||
            qwu_utf8_simple_casefold(s8, 3u, o8, 8u, &oc) != 1 || oc != 3u ||
            o8[0] != 'a' || o8[1] != 'b' || o8[2] != 'c') {
            return 1;
        }
        if (qwu_utf8_simple_casefold_length(sharp8, 3u, &valid) != 2u || !valid ||
            qwu_utf8_simple_casefold(sharp8, 3u, o8, 8u, &oc) != 1 || oc != 2u ||
            o8[0] != 0xC3u || o8[1] != 0x9Fu) {
            return 1;
        }
        if (qwu_utf16_simple_casefold_length(s16, 3u, &valid) != 3u || !valid ||
            qwu_utf16_simple_casefold(s16, 3u, o16, 4u, &oc) != 1 || oc != 3u ||
            o16[0] != 'a' || o16[2] != 'c') {
            return 1;
        }
        if (qwu_utf16_simple_casefold_length(sharp16, 1u, &valid) != 1u || !valid ||
            qwu_utf16_simple_casefold(sharp16, 1u, o16, 4u, &oc) != 1 || oc != 1u || o16[0] != 0x00DFu) {
            return 1;
        }
        if (qwu_utf16_simple_casefold_length(sigma16, 2u, &valid) != 2u || !valid ||
            qwu_utf16_simple_casefold(sigma16, 2u, o16, 4u, &oc) != 1 || oc != 2u ||
            o16[0] != 0x03C3u || o16[1] != 0x03C3u) {
            return 1;
        }
    }
    {
        const uint32_t decomp_in[] = {0x00C0u, 0xFB01u, 0xFDFAu, 0xAC01u};
        uint32_t nfd[32];
        uint32_t nfkd[32];
        if (qwu_nfd_normalize_length(decomp_in, 4u) != 7u ||
            qwu_nfkd_normalize_length(decomp_in, 4u) != 25u ||
            qwu_nfd_normalize(decomp_in, 4u, nfd, 7u) != 7u ||
            qwu_nfkd_normalize(decomp_in, 4u, nfkd, 25u) != 25u ||
            qwu_nfd_normalize_length(NULL, 4u) != 0u ||
            qwu_nfkd_normalize_length(decomp_in, 0u) != 0u) {
            return 1;
        }
        if (nfd[0] != 0x0041u || nfd[1] != 0x0300u || nfd[2] != 0xFB01u ||
            nfkd[0] != 0x0041u || nfkd[1] != 0x0300u || nfkd[2] != 0x0066u ||
            nfkd[3] != 0x0069u || nfkd[24] != 0x11A8u) {
            return 1;
        }
    }
    {
        if (qwu_utf8_scalar_length(0x0000u) != 1u || qwu_utf8_scalar_length(0x007Fu) != 1u ||
            qwu_utf8_scalar_length(0x0080u) != 2u || qwu_utf8_scalar_length(0x07FFu) != 2u ||
            qwu_utf8_scalar_length(0x0800u) != 3u || qwu_utf8_scalar_length(0xFFFFu) != 3u ||
            qwu_utf8_scalar_length(0x10000u) != 4u || qwu_utf8_scalar_length(0x10FFFFu) != 4u ||
            qwu_utf8_scalar_length(0xD800u) != 0u || qwu_utf8_scalar_length(0x110000u) != 0u) {
            return 1;
        }
        if (qwu_utf16_scalar_length(0x0000u) != 1u || qwu_utf16_scalar_length(0xFFFFu) != 1u ||
            qwu_utf16_scalar_length(0x10000u) != 2u || qwu_utf16_scalar_length(0x10FFFFu) != 2u ||
            qwu_utf16_scalar_length(0xD800u) != 0u || qwu_utf16_scalar_length(0x110000u) != 0u) {
            return 1;
        }
        if (qwu_is_unassigned(0x0378u) != 1 || qwu_is_unassigned(0x10FFFFu) != 1 ||
            qwu_is_unassigned(0x0041u) != 0 || qwu_is_unassigned(0xD800u) != 0 ||
            qwu_is_unassigned(0xE000u) != 0) {
            return 1;
        }
    }
    {
        const uint8_t a8[] = {0xC3u, 0x80u};
        const uint8_t fi8[] = {0xEFu, 0xACu, 0x81u};
        const uint8_t fdfa8[] = {0xEFu, 0xB7u, 0xBAu};
        const uint8_t hang8[] = {0xEAu, 0xB0u, 0x81u};
        const uint16_t a16[] = {0x00C0u};
        const uint16_t fi16[] = {0xFB01u};
        const uint16_t fdfa16[] = {0xFDFAu};
        const uint16_t hang16[] = {0xAC01u};
        if (qwu_utf8_nfd_normalize_length(a8, 2u, &valid) != 3u || !valid ||
            qwu_utf8_nfkd_normalize_length(a8, 2u, &valid) != 3u || !valid ||
            qwu_utf8_nfd_normalize_length(fi8, 3u, &valid) != 3u ||
            qwu_utf8_nfkd_normalize_length(fi8, 3u, &valid) != 2u ||
            qwu_utf8_nfd_normalize_length(fdfa8, 3u, &valid) != 3u ||
            qwu_utf8_nfkd_normalize_length(fdfa8, 3u, &valid) != 33u ||
            qwu_utf8_nfd_normalize_length(hang8, 3u, &valid) != 9u ||
            qwu_utf8_nfkd_normalize_length(hang8, 3u, &valid) != 9u) {
            return 1;
        }
        if (qwu_utf16_nfd_normalize_length(a16, 1u, &valid) != 2u || !valid ||
            qwu_utf16_nfkd_normalize_length(a16, 1u, &valid) != 2u ||
            qwu_utf16_nfd_normalize_length(fi16, 1u, &valid) != 1u ||
            qwu_utf16_nfkd_normalize_length(fi16, 1u, &valid) != 2u ||
            qwu_utf16_nfd_normalize_length(fdfa16, 1u, &valid) != 1u ||
            qwu_utf16_nfkd_normalize_length(fdfa16, 1u, &valid) != 18u ||
            qwu_utf16_nfd_normalize_length(hang16, 1u, &valid) != 3u ||
            qwu_utf16_nfkd_normalize_length(hang16, 1u, &valid) != 3u) {
            return 1;
        }
        if (qwu_utf8_nfd_normalize_length(NULL, 0u, &valid) != 0u || !valid ||
            qwu_utf16_nfkd_normalize_length(NULL, 0u, &valid) != 0u || !valid) {
            return 1;
        }
    }
    {
        if (qwu_is_scalar_value(0x0000u) != 1 || qwu_is_scalar_value(0xD7FFu) != 1 ||
            qwu_is_scalar_value(0xE000u) != 1 || qwu_is_scalar_value(0x10FFFFu) != 1 ||
            qwu_is_scalar_value(0x0041u) != 1 || qwu_is_scalar_value(0xD800u) != 0 ||
            qwu_is_scalar_value(0xDBFFu) != 0 || qwu_is_scalar_value(0xDC00u) != 0 ||
            qwu_is_scalar_value(0xDFFFu) != 0 || qwu_is_scalar_value(0x110000u) != 0 ||
            qwu_is_scalar_value(0xFFFFFFFFu) != 0) {
            return 1;
        }
    }
    {
        const uint8_t ring8[] = {0x41u, 0xCCu, 0x8Au};
        const uint8_t exp_ring8[] = {0xC3u, 0x85u};
        const uint8_t fi8[] = {0xEFu, 0xACu, 0x81u};
        const uint8_t exp_fi8[] = {0x66u, 0x69u};
        const uint16_t acute16[] = {0x0065u, 0x0301u};
        const uint16_t exp_acute16[] = {0x00E9u};
        const uint16_t fdfa16[] = {0xFDFAu};
        uint8_t o8[64];
        uint16_t o16[64];
        size_t n8 = 0u;
        size_t n16 = 0u;
        if (qwu_utf8_nfd_normalize(ring8, 3u, o8, 64u, &n8) != 1 || n8 != 3u ||
            o8[0] != 0x41u || o8[1] != 0xCCu || o8[2] != 0x8Au) {
            return 1;
        }
        if (qwu_utf8_nfkd_normalize(ring8, 3u, o8, 64u, &n8) != 1 || n8 != 3u ||
            qwu_utf8_nfc_normalize(ring8, 3u, o8, 64u, &n8) != 1 || n8 != 2u ||
            (o8[0] != exp_ring8[0] || o8[1] != exp_ring8[1]) ||
            qwu_utf8_nfkc_normalize(ring8, 3u, o8, 64u, &n8) != 1 || n8 != 2u ||
            (o8[0] != exp_ring8[0] || o8[1] != exp_ring8[1])) {
            return 1;
        }
        if (qwu_utf8_nfkd_normalize(fi8, 3u, o8, 64u, &n8) != 1 || n8 != 2u ||
            (o8[0] != exp_fi8[0] || o8[1] != exp_fi8[1]) ||
            qwu_utf8_nfkc_normalize(fi8, 3u, o8, 64u, &n8) != 1 || n8 != 2u ||
            (o8[0] != exp_fi8[0] || o8[1] != exp_fi8[1])) {
            return 1;
        }
        if (qwu_utf16_nfd_normalize(acute16, 2u, o16, 64u, &n16) != 1 || n16 != 2u ||
            o16[0] != 0x0065u || o16[1] != 0x0301u ||
            qwu_utf16_nfkd_normalize(acute16, 2u, o16, 64u, &n16) != 1 || n16 != 2u ||
            qwu_utf16_nfc_normalize(acute16, 2u, o16, 64u, &n16) != 1 || n16 != 1u ||
            o16[0] != exp_acute16[0] ||
            qwu_utf16_nfkc_normalize(acute16, 2u, o16, 64u, &n16) != 1 || n16 != 1u ||
            o16[0] != exp_acute16[0]) {
            return 1;
        }
        if (qwu_utf16_nfkd_normalize(fdfa16, 1u, o16, 64u, &n16) != 1 || n16 != 18u ||
            qwu_utf16_nfkc_normalize(fdfa16, 1u, o16, 64u, &n16) != 1 || n16 != 18u) {
            return 1;
        }
    }
    {
        const uint8_t ring8[] = {0x41u, 0xCCu, 0x8Au};
        const uint16_t acute16[] = {0x0065u, 0x0301u};
        uint8_t o8[64];
        uint16_t o16[64];
        size_t n8 = 0u;
        size_t n16 = 0u;
        if (qwu_utf8_normalize(ring8, 3u, QWU_NF_NFC, o8, 64u, &n8) != 1 || n8 != 2u ||
            o8[0] != 0xC3u || o8[1] != 0x85u) {
            return 1;
        }
        if (qwu_utf8_normalize(ring8, 3u, QWU_NF_NFD, o8, 64u, &n8) != 1 || n8 != 3u ||
            o8[0] != 0x41u || o8[1] != 0xCCu || o8[2] != 0x8Au) {
            return 1;
        }
        if (qwu_utf16_normalize(acute16, 2u, QWU_NF_NFKC, o16, 64u, &n16) != 1 || n16 != 1u ||
            o16[0] != 0x00E9u) {
            return 1;
        }
        if (qwu_utf16_normalize(acute16, 2u, QWU_NF_NFKD, o16, 64u, &n16) != 1 || n16 != 2u ||
            o16[0] != 0x0065u || o16[1] != 0x0301u) {
            return 1;
        }
        if (qwu_utf8_normalize(ring8, 3u, (QwuNormalizationForm)99, o8, 64u, &n8) != 0 || n8 != 0u) {
            return 1;
        }
        if (qwu_utf16_normalize(acute16, 2u, (QwuNormalizationForm)99, o16, 64u, &n16) != 0 || n16 != 0u) {
            return 1;
        }
    }
    {
        const uint32_t ring32[] = {0x0041u, 0x030Au};
        const uint32_t fi32[] = {0xFB01u};
        uint32_t o32[16];
        size_t n32 = 0u;
        n32 = qwu_normalize(ring32, 2u, QWU_NF_NFC, o32, 16u);
        if (n32 != 1u || o32[0] != 0x00C5u) {
            return 1;
        }
        n32 = qwu_normalize(ring32, 2u, QWU_NF_NFD, o32, 16u);
        if (n32 != 2u || o32[0] != 0x0041u || o32[1] != 0x030Au) {
            return 1;
        }
        n32 = qwu_normalize(fi32, 1u, QWU_NF_NFKC, o32, 16u);
        if (n32 != 2u || o32[0] != 0x0066u || o32[1] != 0x0069u) {
            return 1;
        }
        if (qwu_normalize(ring32, 2u, (QwuNormalizationForm)99, o32, 16u) != 0u) {
            return 1;
        }
    }
    {
        const uint8_t sharp8[] = {0xE1u, 0xBAu, 0x9Eu};
        const uint8_t soft8[] = {0xC2u, 0xADu};
        const uint16_t idot16[] = {0x0130u};
        const uint16_t sharp16[] = {0x1E9Eu};
        uint8_t o8[32];
        uint16_t o16[32];
        size_t n8 = 0u;
        size_t n16 = 0u;
        if (qwu_utf8_nfkc_casefold(sharp8, 3u, o8, 32u, &n8) != 1 || n8 != 2u ||
            o8[0] != 0x73u || o8[1] != 0x73u) {
            return 1;
        }
        if (qwu_utf8_nfkc_casefold(soft8, 2u, o8, 32u, &n8) != 1 || n8 != 0u) {
            return 1;
        }
        if (qwu_utf16_nfkc_casefold(idot16, 1u, o16, 32u, &n16) != 1 || n16 != 2u ||
            o16[0] != 0x0069u || o16[1] != 0x0307u) {
            return 1;
        }
        if (qwu_utf16_nfkc_casefold(sharp16, 1u, o16, 32u, &n16) != 1 || n16 != 2u ||
            o16[0] != 0x0073u || o16[1] != 0x0073u) {
            return 1;
        }
    }
    {
        const uint8_t ae8[] = {0x65u, 0xCCu, 0x81u};
        const uint8_t idot8[] = {0xC4u, 0xB0u};
        const uint8_t fi8[] = {0xEFu, 0xACu, 0x81u};
        const uint8_t bad8[] = {0xC0u, 0xAFu};
        const uint16_t ae16[] = {0x0065u, 0x0301u};
        const uint16_t idot16[] = {0x0130u};
        const uint16_t fi16[] = {0xFB01u};
        int v = -1;
        size_t n = 0u;
        n = qwu_utf8_nfkc_casefold_length(idot8, 2u, &v);
        if (n != 3u || v != 1) {
            return 1;
        }
        n = qwu_utf16_nfkc_casefold_length(idot16, 1u, &v);
        if (n != 2u || v != 1) {
            return 1;
        }
        n = qwu_utf8_nfc_normalize_length(ae8, 3u, &v);
        if (n != 2u || v != 1) {
            return 1;
        }
        n = qwu_utf8_nfkc_normalize_length(fi8, 3u, &v);
        if (n != 2u || v != 1) {
            return 1;
        }
        n = qwu_utf8_nfc_normalize_length(bad8, 2u, &v);
        if (n != 0u || v != 0) {
            return 1;
        }
        n = qwu_utf16_nfc_normalize_length(ae16, 2u, &v);
        if (n != 1u || v != 1) {
            return 1;
        }
        n = qwu_utf16_nfc_normalize_length(fi16, 1u, &v);
        if (n != 1u || v != 1) {
            return 1;
        }
        n = qwu_utf16_nfkc_normalize_length(fi16, 1u, &v);
        if (n != 2u || v != 1) {
            return 1;
        }
    }
    {
        const uint8_t ae8[] = {0x65u, 0xCCu, 0x81u};
        const uint16_t ae16[] = {0x0065u, 0x0301u};
        int v = -1;
        size_t n = 0u;
        n = qwu_utf8_normalize_length(ae8, 3u, QWU_NF_NFD, &v);
        if (n != 3u || v != 1) {
            return 1;
        }
        n = qwu_utf8_normalize_length(ae8, 3u, QWU_NF_NFC, &v);
        if (n != 2u || v != 1) {
            return 1;
        }
        n = qwu_utf8_normalize_length(ae8, 3u, QWU_NF_NFKC, &v);
        if (n != 2u || v != 1) {
            return 1;
        }
        n = qwu_utf8_normalize_length(ae8, 3u, (QwuNormalizationForm)99, &v);
        if (n != 0u || v != 0) {
            return 1;
        }
        n = qwu_utf16_normalize_length(ae16, 2u, QWU_NF_NFD, &v);
        if (n != 2u || v != 1) {
            return 1;
        }
        n = qwu_utf16_normalize_length(ae16, 2u, QWU_NF_NFC, &v);
        if (n != 1u || v != 1) {
            return 1;
        }
        n = qwu_utf16_normalize_length(ae16, 2u, QWU_NF_NFKC, &v);
        if (n != 1u || v != 1) {
            return 1;
        }
        n = qwu_utf16_normalize_length(ae16, 2u, (QwuNormalizationForm)99, &v);
        if (n != 0u || v != 0) {
            return 1;
        }
    }
    {
        const uint8_t ae8[] = {0x65u, 0xCCu, 0x81u};
        const uint8_t idot8[] = {0xC4u, 0xB0u};
        const uint16_t ring16[] = {0x0041u, 0x030Au};
        const uint16_t ae16[] = {0x0065u, 0x0301u};
        const uint16_t idot16[] = {0x0130u};
        uint8_t o8[32];
        uint16_t o16[32];
        size_t n = 0u;
        (void)qwu_utf8_nfkc_normalize(ae8, 3u, o8, 2u, &n);
        if (n != 2u || o8[0] != 0xC3u || o8[1] != 0xA9u) {
            return 1;
        }
        if (qwu_utf8_nfkc_normalize(ae8, 3u, o8, 1u, &n) != 0 || n != 0u) {
            return 1;
        }
        (void)qwu_utf8_nfkc_casefold(idot8, 2u, o8, 3u, &n);
        if (n != 3u || o8[0] != 0x69u || o8[1] != 0xCCu || o8[2] != 0x87u) {
            return 1;
        }
        if (qwu_utf8_nfkc_casefold(idot8, 2u, o8, 2u, &n) != 0 || n != 0u) {
            return 1;
        }
        (void)qwu_utf16_nfc_normalize(ring16, 2u, o16, 1u, &n);
        if (n != 1u || o16[0] != 0x00C5u) {
            return 1;
        }
        if (qwu_utf16_nfc_normalize(ring16, 2u, o16, 0u, &n) != 0 || n != 0u) {
            return 1;
        }
        (void)qwu_utf16_nfkc_normalize(ae16, 2u, o16, 1u, &n);
        if (n != 1u || o16[0] != 0x00E9u) {
            return 1;
        }
        if (qwu_utf16_nfkc_normalize(ae16, 2u, o16, 0u, &n) != 0 || n != 0u) {
            return 1;
        }
        (void)qwu_utf16_nfkc_casefold(idot16, 1u, o16, 2u, &n);
        if (n != 2u || o16[0] != 0x0069u || o16[1] != 0x0307u) {
            return 1;
        }
        if (qwu_utf16_nfkc_casefold(idot16, 1u, o16, 1u, &n) != 0 || n != 0u) {
            return 1;
        }
    }
    std::printf("unicode_cpp_test: ok\n");
    return 0;
}
