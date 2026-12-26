#include "quirewise/unicode/unicode.h"

#include <inttypes.h>
#include <stdio.h>

int main(void) {
    const uint32_t word[] = {0x0644u, 0x0627u};
    const uint32_t *expansion = NULL;
    uint32_t ligature_count = 0u;
    /* "Cafe<acute> na<diaeresis>ve. <A-ring>ngstr<ouml>m!" as UTF-8 bytes;
     * hex escapes keep this source file ASCII-only. */
    static const uint8_t text[] = "Caf\xC3\xA9 na\xC3\xAFve. \xC3\x85ngstr\xC3\xB6m!";
    const size_t length = sizeof text - 1u;
    uint32_t scalars[32];
    size_t scalar_count = 0u;
    size_t counted;
    size_t boundaries;
    size_t offsets[32];
    int valid = 0;
    QwuQuickCheck nfc;

    if (!qwu_expand_latin_ligature(0xFB01u, &expansion, &ligature_count) || ligature_count != 2u) {
        return 1;
    }
    printf("quirewise-unicode %s: U+FB01 -> U+%04X U+%04X; bidi(U+05D0)=%d; lam-alef=%d\n",
           qwu_version_string(), (unsigned)expansion[0], (unsigned)expansion[1],
           (int)qwu_bidi_class(0x05D0u),
           qwu_is_arabic_ligature_sequence(word, 2u));

    /* The UTF-8 pipeline: validate, size the UTF-32 buffer, convert, then use
     * the UTF-32 counting/boundary APIs, or count graphemes directly in UTF-8. */
    if (!qwu_is_valid_utf8(text, length)) {
        return 1;
    }
    counted = qwu_utf8_scalar_count(text, length, &valid);
    if (!valid || counted == 0u || counted > sizeof scalars / sizeof scalars[0]) {
        return 1;
    }
    if (!qwu_utf8_to_utf32(text, length, scalars, counted, &scalar_count) ||
        scalar_count != counted) {
        return 1;
    }
    boundaries = qwu_grapheme_boundaries_utf8(text, length, offsets,
                                              sizeof offsets / sizeof offsets[0]);
    nfc = qwu_normalization_quick_check_utf8(text, length, QWU_NF_NFC);
    printf("UTF-8 %u bytes: scalars=%u graphemes=%u words=%u sentences=%u NFC=%s\n",
           (unsigned)length, (unsigned)scalar_count,
           (unsigned)qwu_grapheme_cluster_count_utf8(text, length),
           (unsigned)qwu_word_boundary_count(scalars, scalar_count),
           (unsigned)qwu_sentence_boundary_count(scalars, scalar_count),
           nfc == QWU_QC_YES ? "yes" : (nfc == QWU_QC_MAYBE ? "maybe" : "no"));
    if (boundaries < 2u || offsets[0] != 0u || offsets[boundaries - 1u] != length) {
        return 1;
    }
    {
        QwuNumericValue numeric;
        uint32_t cp_at = 0u;
        int numeric_ok = qwu_numeric_value(scalars[3], &numeric);
        if (qwu_utf8_scalar_at(text, length, 3u, &cp_at) != 1 || cp_at != scalars[3]) {
            return 1;
        }
        /* Numeric, digit and offset helpers on the fourth scalar (U+00E9). */
        printf("probe U+%04X: decimal=%d digit=%d hex=%d numeric=%s; casefold_length=%u offset[3]=%u scalar_at(3)=U+%04X\n",
               (unsigned)scalars[3], qwu_decimal_digit_value(scalars[3]),
               qwu_digit_value(scalars[3]), qwu_hex_digit_value(scalars[3]),
               numeric_ok ? "yes" : "none",
               (unsigned)qwu_casefold_length(scalars, scalar_count),
               (unsigned)offsets[3], (unsigned)cp_at);
    }
    return 0;
}
