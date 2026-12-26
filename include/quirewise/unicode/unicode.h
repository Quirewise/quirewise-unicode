#ifndef QUIREWISE_UNICODE_UNICODE_H
#define QUIREWISE_UNICODE_UNICODE_H

/*
 * Quirewise Unicode - dependency-free Unicode scalar property subset and
 * ligature classification extracted from the PDF complex-text engine.
 *
 * Version 0.1.0, ABI 1. Pure C11; no allocation, I/O, global mutable state,
 * Quirewise Core/PDF dependency or third-party library/tables. Byte character
 * encodings remain in quirewise-charset. This first extraction covers the
 * self-authored classification ranges used by complex PDF text:
 * whitespace, combining marks, Indic bases/pre-base marks, a bidi class
 * subset, bidi mirroring pairs (Unicode 18.0.0 BidiMirroring.txt) and
 * Latin/Arabic ligature sequences. Full Unicode normalization,
 * case folding and general grapheme segmentation are not implemented here.
 *
 * All functions are reentrant and thread-safe. Returned scalar pointers refer
 * to immutable static storage and remain valid for the process lifetime.
 */

#include <stddef.h>
#include <stdint.h>

#if defined(_WIN32)
#  if defined(QUIREWISE_UNICODE_SHARED)
#    if defined(QUIREWISE_UNICODE_EXPORTS)
#      define QWU_API __declspec(dllexport)
#    else
#      define QWU_API __declspec(dllimport)
#    endif
#  else
#    define QWU_API
#  endif
#elif defined(__GNUC__) && defined(QUIREWISE_UNICODE_SHARED)
#  define QWU_API __attribute__((visibility("default")))
#else
#  define QWU_API
#endif

#ifdef __cplusplus
extern "C" {
#endif

#define QWU_VERSION_MAJOR 0
#define QWU_VERSION_MINOR 1
#define QWU_VERSION_PATCH 0
#define QWU_VERSION_STRING "0.1.0"
#define QWU_ABI_VERSION 1u

/* Subset of UAX #9 bidirectional character types used by the PDF engine.
 * Numeric values are stable in ABI 1. Unknown/unlisted scalars are ON. */
typedef enum QwuBidiClass {
    QWU_BIDI_L = 1,
    QWU_BIDI_R = 2,
    QWU_BIDI_EN = 3,
    QWU_BIDI_AN = 4,
    QWU_BIDI_WS = 5,
    QWU_BIDI_ON = 6
} QwuBidiClass;

/* Bidi_Paired_Bracket_Type values from UCD BidiBrackets.txt. Numeric values
 * are stable in ABI 1; unknown/unlisted scalars are QWU_BRACKET_NONE. */
typedef enum QwuBidiBracketType {
    QWU_BRACKET_NONE = 0,
    QWU_BRACKET_OPEN = 1,
    QWU_BRACKET_CLOSE = 2
} QwuBidiBracketType;

/* Indic_Conjunct_Break (InCB) values from UCD DerivedCoreProperties.txt.
 * Numeric values are stable in ABI 1; every scalar not listed with Linker,
 * Consonant or Extend is QWU_INCB_NONE (in particular all ASCII scalars). */
typedef enum QwuIndicConjunctBreak {
    QWU_INCB_NONE = 0,
    QWU_INCB_LINKER = 1,
    QWU_INCB_CONSONANT = 2,
    QWU_INCB_EXTEND = 3
} QwuIndicConjunctBreak;

/* East_Asian_Width values from UCD EastAsianWidth.txt (UAX #11). Numeric
 * values are stable in ABI 1. QWU_EAW_N (Neutral) is also the default for
 * every scalar not explicitly listed with another value (the file header
 * says unlisted code points are N). */
typedef enum QwuEastAsianWidth {
    QWU_EAW_N = 0,   /* Neutral (default for unlisted scalars) */
    QWU_EAW_A = 1,   /* Ambiguous */
    QWU_EAW_F = 2,   /* Fullwidth */
    QWU_EAW_H = 3,   /* Halfwidth */
    QWU_EAW_NA = 4,  /* Narrow */
    QWU_EAW_W = 5    /* Wide */
} QwuEastAsianWidth;

/* Grapheme_Cluster_Break (GCB) values from UCD auxiliary/
 * GraphemeBreakProperty.txt (UAX #29 property value). Numeric values are
 * stable in ABI 1; QWU_GCB_OTHER is the default for every unlisted scalar. */
typedef enum QwuGraphemeClusterBreak {
    QWU_GCB_OTHER = 0,
    QWU_GCB_CR = 1,
    QWU_GCB_LF = 2,
    QWU_GCB_CONTROL = 3,
    QWU_GCB_EXTEND = 4,
    QWU_GCB_ZWJ = 5,
    QWU_GCB_REGIONAL_INDICATOR = 6,
    QWU_GCB_PREPEND = 7,
    QWU_GCB_SPACING_MARK = 8,
    QWU_GCB_L = 9,
    QWU_GCB_V = 10,
    QWU_GCB_T = 11,
    QWU_GCB_LV = 12,
    QWU_GCB_LVT = 13
} QwuGraphemeClusterBreak;

/* Sentence_Break (SB) values from UCD auxiliary/SentenceBreakProperty.txt
 * (UAX #29 property value). Numeric values are stable in ABI 1;
 * QWU_SBP_OTHER is the default for every unlisted scalar. */
typedef enum QwuSentenceBreak {
    QWU_SBP_OTHER = 0,
    QWU_SBP_ATERM = 1,
    QWU_SBP_CR = 2,
    QWU_SBP_CLOSE = 3,
    QWU_SBP_EXTEND = 4,
    QWU_SBP_FORMAT = 5,
    QWU_SBP_LF = 6,
    QWU_SBP_LOWER = 7,
    QWU_SBP_NUMERIC = 8,
    QWU_SBP_OLETTER = 9,
    QWU_SBP_SCONTINUE = 10,
    QWU_SBP_STERM = 11,
    QWU_SBP_SEP = 12,
    QWU_SBP_SP = 13,
    QWU_SBP_UPPER = 14
} QwuSentenceBreak;

/* Hangul_Syllable_Type (HST) values from UCD HangulSyllableType.txt.
 * Numeric values are stable in ABI 1; QWU_HST_NA (Not_Applicable) is the
 * default for every unlisted scalar (in particular all ASCII). */
typedef enum QwuHangulSyllableType {
    QWU_HST_NA = 0,
    QWU_HST_L = 1,
    QWU_HST_LV = 2,
    QWU_HST_LVT = 3,
    QWU_HST_T = 4,
    QWU_HST_V = 5
} QwuHangulSyllableType;

/* Vertical_Orientation (vo) values from UCD VerticalOrientation.txt
 * (UAX #50). Numeric values are stable in ABI 1; QWU_VO_R (Rotated) is
 * also the default for every unlisted scalar (including all ASCII). */
typedef enum QwuVerticalOrientation {
    QWU_VO_R = 0,   /* Rotated (default for unlisted scalars) */
    QWU_VO_TR = 1,  /* Transformed_Rotated */
    QWU_VO_TU = 2,  /* Transformed_Upright */
    QWU_VO_U = 3    /* Upright */
} QwuVerticalOrientation;

/* Word_Break (WB) values from UCD auxiliary/WordBreakProperty.txt
 * (UAX #29 property value). Numeric values are stable in ABI 1;
 * QWU_WB_OTHER is the default for every unlisted scalar. */
typedef enum QwuWordBreak {
    QWU_WB_OTHER = 0, QWU_WB_ALETTER = 1, QWU_WB_CR = 2, QWU_WB_DOUBLE_QUOTE = 3,
    QWU_WB_EXTEND = 4, QWU_WB_EXTENDNUMLET = 5, QWU_WB_FORMAT = 6,
    QWU_WB_HEBREW_LETTER = 7, QWU_WB_KATAKANA = 8, QWU_WB_LF = 9,
    QWU_WB_MIDLETTER = 10, QWU_WB_MIDNUM = 11, QWU_WB_MIDNUMLET = 12,
    QWU_WB_NEWLINE = 13, QWU_WB_NUMERIC = 14, QWU_WB_REGIONAL_INDICATOR = 15,
    QWU_WB_SINGLE_QUOTE = 16, QWU_WB_WSEGSPACE = 17, QWU_WB_ZWJ = 18
} QwuWordBreak;

QWU_API unsigned int qwu_version_number(void);
QWU_API const char *qwu_version_string(void);
QWU_API uint32_t qwu_abi_version(void);

/* 1 when scalar is in the documented whitespace range table. */
QWU_API int qwu_is_whitespace(uint32_t scalar);
/* 1 for listed combining marks, variation selectors and ZWJ/ZWNJ. */
QWU_API int qwu_is_combining(uint32_t scalar);
/* 1 for the Indic block 0x0900..0x0DFF, independent of category. */
QWU_API int qwu_is_indic(uint32_t scalar);
/* 1 for the explicit pre-base vowel-sign scalar list. */
QWU_API int qwu_is_prebase_matra(uint32_t scalar);
/* 1 when scalar is Indic, not combining, not a pre-base matra and appears
 * in the listed strong-LTR letter ranges. */
QWU_API int qwu_is_indic_base(uint32_t scalar);
/*
 * Default_Ignorable_Code_Point (Unicode 18.0.0 DerivedCoreProperties.txt,
 * property "Default_Ignorable_Code_Point"; 27 listed ranges merging to 17
 * disjoint inclusive ranges, 4174 scalar values in total): 1 for the listed
 * code points (soft hyphen U+00AD, combining grapheme joiner, Arabic letter
 * mark, Hangul fillers, Khmer inherent vowels, Mongolian free variation
 * selectors, zero-width (non-)joiners and bidi controls, U+3164, variation
 * selectors U+FE00..FE0F, BOM, halfwidth Hangul filler, unassigned
 * U+FFF0..FFF8, shorthand/musical format controls, the U+E0000..E0FFF
 * tags/variation-selector block); 0 for every other uint32_t value including
 * surrogates, unassigned code points outside the property and values above
 * U+10FFFF. A pure property lookup: it does not ignore, strip, reorder or
 * assign bidi classes. No allocation.
 */
QWU_API int qwu_is_default_ignorable(uint32_t scalar);
/*
 * Bidi_Control from Unicode 18.0.0 PropList.txt: 1 for exactly these 12
 * scalars — U+061C, U+200E..200F, U+202A..202E, U+2066..2069 (ALM, LRM/RLM,
 * the embedding/override/isolate controls) — and 0 for every other value.
 */
QWU_API int qwu_is_bidi_control(uint32_t scalar);
/*
 * Variation_Selector from Unicode 18.0.0 PropList.txt: 1 for exactly these
 * 260 scalars — U+180B..180D, U+180F (Mongolian free variation selectors),
 * U+FE00..FE0F (16 variation selectors) and U+E0100..E01EF (240 variation
 * selectors supplement) — and 0 for every other value. Does not imply that a
 * selector is valid after any particular base character.
 */
QWU_API int qwu_is_variation_selector(uint32_t scalar);
/*
 * Join_Control from Unicode 18.0.0 PropList.txt: 1 for exactly U+200C
 * (ZERO WIDTH NON-JOINER) and U+200D (ZERO WIDTH JOINER), 0 otherwise.
 * Only the code-point property: no Arabic/Indic joining behaviour.
 */
QWU_API int qwu_is_join_control(uint32_t scalar);
/*
 * Noncharacter_Code_Point from Unicode 18.0.0 PropList.txt: 1 for the 66
 * noncharacters — U+FDD0..FDEF and the last two code points of every plane
 * (U+nFFFE..nFFFF for n=0..16, including U+FFFE/U+FFFF and
 * U+10FFFE/U+10FFFF) — and 0 for every other uint32_t value. They are
 * permanently reserved for internal use, not unassigned characters.
 */
QWU_API int qwu_is_noncharacter(uint32_t scalar);
/*
 * Pattern_White_Space from Unicode 18.0.0 PropList.txt: 1 for exactly these
 * 11 scalars — U+0009..000D, U+0020, U+0085, U+200E..200F, U+2028, U+2029 —
 * and 0 otherwise. Not the same set as White_Space: U+00A0, U+1680,
 * U+2000..200A, U+202F, U+205F, U+3000 are White_Space but not
 * Pattern_White_Space, while U+200E/U+200F are Pattern_White_Space but not
 * White_Space. Pattern syntax parsing is not implemented here.
 */
QWU_API int qwu_is_pattern_white_space(uint32_t scalar);
/*
 * Ideographic from Unicode 18.0.0 PropList.txt: 1 for the 123244 scalars in
 * its 26 ranges — CJK unified ideographs and extensions A-I (including the
 * supplementary-plane ranges), CJK compatibility ideographs, the
 * ideographic iteration/closure/zero marks U+3006/U+3007, U+3021..3029 and
 * U+3038..303A, the Khitan/Tangut/Nushu/Khitan-small-script ideographs and
 * unassigned code points reserved inside those ideographic blocks as listed
 * by the property — and 0 for every other uint32_t value. This is the
 * Unicode Ideographic property, not Unified_Ideograph and not a line-break
 * class; no East Asian Width or ID_Start/ID_Continue data is added.
 */
QWU_API int qwu_is_ideographic(uint32_t scalar);
/*
 * Unified_Ideograph from Unicode 18.0.0 PropList.txt: 1 for the 101997
 * scalars in its 16 ranges — CJK unified ideographs and extensions A-I
 * (3400..4DBF, 4E00..9FFF, FA0E..FA0F, FA11, FA13..FA14, FA1F, FA21,
 * FA23..FA24, FA27..FA29, 20000..2A6DF, 2A700..2B81E, 2B820..2CEAD,
 * 2CEB0..2EBE0, 2EBF0..2EE5D, 30000..3134A, 31350..33479) — and 0 for every
 * other uint32_t value. This is a strict subset of qwu_is_ideographic()
 * (ideographic marks, Khitan/Tangut/Nushu characters and reserved
 * ideographic-block code points are not Unified_Ideograph); assigned
 * characters only, not a width or line-break property.
 */
QWU_API int qwu_is_unified_ideograph(uint32_t scalar);
/*
 * Hex_Digit from Unicode 18.0.0 PropList.txt: 1 for the 44 scalars in its 6
 * ranges — ASCII 0-9, A-F, a-f plus their fullwidth forms U+FF10..FF19,
 * U+FF21..FF26, U+FF41..FF46 — and 0 otherwise. Pure code-point property:
 * no ASCII-only value check, numeric value or parsing.
 */
QWU_API int qwu_is_hex_digit(uint32_t scalar);
/*
 * ASCII_Hex_Digit from Unicode 18.0.0 PropList.txt: 1 for exactly the 22
 * ASCII scalars 0-9, A-F, a-f (U+0030..0039, U+0041..0046, U+0061..0066)
 * and 0 otherwise; a strict subset of qwu_is_hex_digit() (fullwidth hex
 * digits are Hex_Digit but not ASCII_Hex_Digit).
 */
QWU_API int qwu_is_ascii_hex_digit(uint32_t scalar);
/*
 * Dash from Unicode 18.0.0 PropList.txt: 1 for the 31 scalars in its 24
 * ranges (U+002D, U+058A, U+05BE, U+1400, U+1806, U+2010..2015, U+2053,
 * U+207B, U+208B, U+2212, U+2E17, U+2E1A, U+2E3A..2E3B, U+2E40, U+2E5D,
 * U+301C, U+3030, U+30A0, U+FE31..FE32, U+FE58, U+FE63, U+FF0D,
 * U+10D6E, U+10EAD) and 0 otherwise. Pure code-point property; not a
 * line-break opportunity or a width/name check.
 */
QWU_API int qwu_is_dash(uint32_t scalar);
/*
 * Hyphen from Unicode 18.0.0 PropList.txt: 1 for the 11 scalars in its 10
 * ranges (U+002D, U+00AD, U+058A, U+1806, U+2010..2011, U+2E17, U+30FB,
 * U+FE63, U+FF0D, U+FF65) and 0 otherwise. Neither a subset nor a superset
 * of qwu_is_dash(): U+00AD/U+30FB/U+FF65 are Hyphen only, U+2015/U+10EAD
 * are Dash only. Pure code-point property.
 */
QWU_API int qwu_is_hyphen(uint32_t scalar);
/*
 * Quotation_Mark from Unicode 18.0.0 PropList.txt: 1 for the 30 scalars in
 * its 28 ranges (U+0022, U+0027, U+00AB, U+00BB, U+2018..201F,
 * U+2039..203A, U+2E42, U+300C..300F, U+301D..301F, U+FE41..FE44, U+FF02,
 * U+FF07, U+FF62..FF63) and 0 otherwise. Pure code-point property: says
 * nothing about language-specific quote pairing, opening/closing direction,
 * mirroring or nesting (those are Bidi_Mirrored / Bidi_Paired_Bracket data
 * or higher-level rules).
 */
QWU_API int qwu_is_quotation_mark(uint32_t scalar);
/*
 * Pattern_Syntax from Unicode 18.0.0 PropList.txt: 1 for the 2760 scalars in
 * its 259 listed ranges — ASCII punctuation plus symbols, general
 * punctuation, mathematical/currency operators and bracket-like symbols
 * (e.g. U+0021..0023, U+00A1, U+00A2..00A5, U+00D7, U+00F7, U+2010..2015,
 * U+2016..2017, U+2020..2027, U+2030..2038, U+3010..301F, U+FD3E..FD3F,
 * U+FE45..FE46) — and 0 for every other uint32_t value. It is the
 * Pattern_Syntax property from PropList (the binary property of that name),
 * the class of characters reserved for pattern-syntax use; it is not a
 * "printable punctuation" or "operator precedence" predicate. No parsing,
 * tokenization or Unicode UAX #31 identifier rules.
 */
QWU_API int qwu_is_pattern_syntax(uint32_t scalar);
/*
 * Sentence_Terminal from Unicode 18.0.0 PropList.txt: 1 for the 172 scalars
 * in its 89 listed ranges — ASCII '!' (0021), '.' (002E), '?' (003F),
 * danda/double danda and script full stops such as U+0589, U+061D..061F,
 * U+0964..0965, U+104A..104B, U+2024, U+203C..203D, U+2CF9..2CFB, U+2E2E,
 * U+2E3C, U+2E53..2E54, U+3002, U+16E98, U+1DA88 — and 0 for every other
 * uint32_t value. Pure code-point property (PropList `Sentence_Terminal`):
 * not a tokenizer, sentence splitter or abbreviation rule; many scripts'
 * sentence terminators are not in this small property.
 */
QWU_API int qwu_is_sentence_terminal(uint32_t scalar);
/*
 * Terminal_Punctuation from Unicode 18.0.0 PropList.txt: 1 for the 293
 * scalars in its 117 listed ranges and 0 for every other uint32_t value.
 * ASCII members are exactly '!' (0021), ',' (002C), '.' (002E), ':' (003A),
 * ';' (003B) and '?' (003F); the rest are dandas, full stops and
 * script-specific terminators such as U+061D..061F, U+0700..070A,
 * U+0964..0965, U+104A..104B, U+2024, U+203C..203D, U+3001..3002,
 * U+16E97..16E98, U+1DA87..1DA8A (last range). A wider PropList property than
 * Sentence_Terminal (e.g. ':', ';', ',' and many abbreviations are here but
 * not Sentence_Terminal). Pure code-point property: not a tokenizer, line/
 * sentence breaker, abbreviation table or numeric punctuation rule.
 */
QWU_API int qwu_is_terminal_punctuation(uint32_t scalar);
/*
 * Regional_Indicator from Unicode 18.0.0 PropList.txt: 1 for the 26 scalars
 * U+1F1E6..1F1FF (the regional indicator symbols A..Z at the end of the
 * range) and 0 otherwise. Pure code-point property; not flag/emoji sequence
 * detection or segmentation.
 */
QWU_API int qwu_is_regional_indicator(uint32_t scalar);
/*
 * Deprecated from Unicode 18.0.0 PropList.txt: 1 for the 15 scalars in its 9
 * ranges — U+0149, U+0673, U+0F77, U+0F79, U+17A3..17A4, U+206A..206F,
 * U+2329..232A, U+E0001 — and 0 otherwise. Pure code-point property: not a
 * normalization rule (several are normalization-correction/deprecated
 * characters) or a validation policy.
 */
QWU_API int qwu_is_deprecated(uint32_t scalar);
/*
 * Soft_Dotted from Unicode 18.0.0 PropList.txt: 1 for the 54 scalars in its
 * 36 listed ranges — ASCII 'i' (0069) and 'j' (006A) plus dotted-letter
 * forms such as U+012F, U+0249, U+0268, U+029D, U+0456, U+2071,
 * U+2148..2149, U+1D422..1D423, U+1D4BE..1D4BF, U+1D526..1D527,
 * U+1E04C..1E04D, U+1E068 — and 0 otherwise. Pure code-point property; not
 * case mapping or dotted/dotless I (U+0130/U+0131 are not here), and not
 * canonical-equivalence handling.
 */
QWU_API int qwu_is_soft_dotted(uint32_t scalar);
/*
 * Extender from Unicode 18.0.0 PropList.txt: 1 for the 63 scalars in its 44
 * listed ranges — no ASCII member — e.g. U+00B7, U+02D0..02D1, U+0640,
 * U+0E46, U+1843, U+3005, U+3031..3035, U+309D..309E, U+30FC..30FE,
 * U+FF70, U+10781..10782, U+16B42..16B43, U+1E944..1E946 — and 0 otherwise.
 * Pure code-point property (characters that extend grapheme clusters);
 * not grapheme segmentation, ID_Continue or a normalization rule.
 */
QWU_API int qwu_is_extender(uint32_t scalar);
/*
 * Prepended_Concatenation_Mark from Unicode 18.0.0 PropList.txt: 1 for the
 * 13 scalars in its 7 ranges — U+0600..0605, U+06DD, U+070F, U+0890..0891,
 * U+08E2, U+110BD, U+110CD — and 0 otherwise. Pure code-point property;
 * not number parsing or normalization.
 */
QWU_API int qwu_is_prepended_concatenation_mark(uint32_t scalar);
/*
 * Modifier_Combining_Mark from Unicode 18.0.0 PropList.txt: 1 for the 17
 * scalars in its 12 ranges — U+0654..0655, U+0658, U+06DC, U+06E3,
 * U+06E7..06E8, U+08CA..08CB, U+08CD..08CF, U+08D3, U+08F3, U+10EF4,
 * U+10EF6, U+10EF9 — and 0 otherwise. Pure code-point property; not
 * canonical combining class, normalization or rendering.
 */
QWU_API int qwu_is_modifier_combining_mark(uint32_t scalar);
/*
 * Other_ID_Start from Unicode 18.0.0 PropList.txt: 1 for the 6 scalars in
 * its 4 ranges — U+1885..1886, U+2118, U+212E, U+309B..309C — and 0
 * otherwise. This is the exception list that DerivedCoreProperties adds to
 * ID_Start, NOT the full ID_Start / XID_Start property: ordinary identifier
 * start letters (e.g. U+0041) return 0 here.
 */
QWU_API int qwu_is_other_id_start(uint32_t scalar);
/*
 * Other_ID_Continue from Unicode 18.0.0 PropList.txt: 1 for the 16 scalars
 * in its 7 ranges — U+00B7, U+0387, U+1369..1371, U+19DA, U+200C..200D,
 * U+30FB, U+FF65 — and 0 otherwise. Exception list added to ID_Continue by
 * DerivedCoreProperties, NOT the full ID_Continue/XID_Continue property
 * (ordinary letters/digits return 0 here); no UAX #31 identifier parsing.
 */
QWU_API int qwu_is_other_id_continue(uint32_t scalar);
/*
 * Other_Uppercase from Unicode 18.0.0 PropList.txt: 1 for the 120 scalars
 * in its 5 ranges — U+2160..216F, U+24B6..24CF, U+1F130..1F149,
 * U+1F150..1F169, U+1F170..1F189 — and 0 otherwise. This is only the
 * DerivedCoreProperties exception list added to Uppercase (no ASCII
 * member; ordinary capitals such as U+0041 return 0), not the full
 * Uppercase/ uppercase mapping property; not case mapping.
 */
QWU_API int qwu_is_other_uppercase(uint32_t scalar);
/*
 * Other_Lowercase from Unicode 18.0.0 PropList.txt: 1 for the 374 scalars
 * in its 31 ranges — U+00AA, U+00BA, U+02B0..02B8, U+02C0..02C1,
 * U+02E0..02E4, U+0345, U+037A, U+0558, U+058B..058C, U+10FC,
 * U+1D2C..1D6A, U+1D78, U+1D9B..1DBF, U+2071, U+207F, U+2090..209F,
 * U+2170..217F, U+24D0..24E9, U+2C7C..2C7D, U+A69C..A69D, U+A770,
 * U+A7F1..A7F4, U+A7F8..A7F9, U+AB5C..AB5F, U+AB69, U+10780,
 * U+10783..10785, U+10787..107B0, U+107B2..107BF, U+1DFCD..1DFFF,
 * U+1E030..1E06D — and 0 otherwise. Only the exception list added to
 * Lowercase by DerivedCoreProperties (no ASCII member; ordinary lowercase
 * letters return 0), not the full Lowercase property and not case mapping.
 */
QWU_API int qwu_is_other_lowercase(uint32_t scalar);
/*
 * Other_Default_Ignorable_Code_Point from Unicode 18.0.0 PropList.txt: 1
 * for the 3776 scalars in its 11 listed ranges — U+034F, U+115F..1160,
 * U+17B4..17B5, U+2065, U+3164, U+FFA0, U+FFF0..FFF8, U+E0000,
 * U+E0002..E001F, U+E0080..E00FF, U+E01F0..E0FFF — and 0 otherwise (no
 * ASCII member). This is ONLY the PropList "Other_" range list that
 * DerivedCoreProperties folds into Default_Ignorable_Code_Point, not the
 * full Default_Ignorable_Code_Point (already available separately as
 * qwu_is_default_ignorable): e.g. U+00AD is derived default-ignorable but
 * not in this list, while U+E0080 is here. Not a stripping/rendering rule.
 */
QWU_API int qwu_is_other_default_ignorable_code_point(uint32_t scalar);
/*
 * Other_Grapheme_Extend from Unicode 18.0.0 PropList.txt: 1 for the 166
 * scalars in its 52 listed ranges — e.g. U+09BE, U+09D7, U+0B3E, U+0CC0,
 * U+1133E, U+114B0, U+1D165..1D166, U+1D16D..1D172, U+1D250..1D252,
 * U+1D280..1D281, U+E0020..E007F — and 0 otherwise (no ASCII member). This
 * is ONLY the PropList "Other_" exception list that
 * DerivedCoreProperties folds into Grapheme_Extend, not the full
 * Grapheme_Extend/Grapheme_Base property and not grapheme-cluster
 * segmentation (UAX #29) or normalization.
 */
QWU_API int qwu_is_other_grapheme_extend(uint32_t scalar);
/*
 * Diacritic from Unicode 18.0.0 PropList.txt: 1 for the 1334 scalars in its
 * 274 listed ranges — ASCII members are exactly U+005E ('^') and U+0060
 * ('`'); the rest are combining/spacing diacritical marks such as U+00A8,
 * U+00AF, U+00B4, U+02B0..02FF, U+0300..034E, U+0350..0357, U+05B4,
 * U+064B..0652, U+3099..309A, U+1D2C..1D6A, U+1D167..1D169, U+1E944..1E946
 * — and 0 otherwise. Pure code-point property; not canonical combining
 * class, normalization, grapheme segmentation or rendering.
 */
QWU_API int qwu_is_diacritic(uint32_t scalar);
/*
 * Other_Math from Unicode 18.0.0 PropList.txt: 1 for the 1379 scalars in
 * its 178 listed ranges, and 0 otherwise. The only ASCII member is U+005E
 * ('^'); ordinary ASCII operators/digits such as '+', '=', '<', '0' return
 * 0. The rest are mathematical symbols/letters such as U+03D0..03D2, U+03D5,
 * U+03F0..03F1, U+03F4..03F5, U+2061..2064, U+20D0..20DC, U+2102,
 * U+2145..2149, U+25A0..25A1, U+27E8..27E9, U+2983..2984, U+1D400..1D454,
 * U+1D6A8..1D7CB, U+1D7CE..1D7FF, U+1EE00..1EEBB. This is ONLY the
 * PropList "Other_" exception list that DerivedCoreProperties folds into
 * Math; not the full Math property and not math parsing.
 */
QWU_API int qwu_is_other_math(uint32_t scalar);
/*
 * Other_Alphabetic from Unicode 18.0.0 PropList.txt: 1 for the 1520 scalars
 * in its 434 listed ranges — no ASCII member — e.g. U+0345, U+0363..036F,
 * U+05B0..05BD, U+064B..0657, U+0659..065F, U+0903, U+093E..0940, U+0E31,
 * U+102B, U+17B6, U+1BC9E, U+1E000..1E006, U+1E008..1E018, U+1E01B..1E021,
 * U+1E023..1E024, U+1E026..1E02A, U+1E08F, U+1E6E3, U+1E6E6,
 * U+1E6EE..1E6EF, U+1E6F5, U+1E947, U+1F130..1F149, U+1F150..1F169,
 * U+1F170..1F189 — and 0 otherwise. This is ONLY the PropList "Other_"
 * exception list folded into Alphabetic by DerivedCoreProperties; not the
 * full Alphabetic property and not Unicode letter/identifier classification.
 * It is not disjoint from Other_Uppercase/Other_Lowercase (e.g. U+1F130 and
 * U+0345 are in both this list and those exception lists).
 */
QWU_API int qwu_is_other_alphabetic(uint32_t scalar);
/*
 * Math from Unicode 18.0.0 DerivedCoreProperties.txt: 1 for the 2384
 * scalars in its Math property (247 listed ranges merged into 145
 * contiguous inclusive ranges), and 0 otherwise. Unlike qwu_is_other_math
 * (the PropList "Other_" exception list only), this is the full derived
 * property: ASCII members are exactly '+', '<', '=', '>', '^', '|', '~'
 * (U+002B, U+003C..003E, U+005E, U+007C, U+007E); the rest includes both
 * the Other_Math set and Math-category symbols such as U+00AC, U+00B1,
 * U+00D7, U+00F7, U+03F6, U+2044, U+2052, U+214B, U+2190..21A7,
 * U+21F4..22FF, U+27C0..27FF, U+2900..2AFF, U+2B30..2B44, U+FF0B,
 * U+1D400..1D454, U+1D7CE..1D7FF, U+1EEF0..1EEF1. Pure code-point
 * property; not math parsing, evaluation or rendering.
 */
QWU_API int qwu_is_math(uint32_t scalar);
/*
 * Cased from Unicode 18.0.0 DerivedCoreProperties.txt: 1 for the 4797
 * scalars in its Cased property (180 listed ranges merged into 163
 * contiguous inclusive ranges), and 0 otherwise. This is the full derived
 * property, not just the Other_Uppercase/Other_Lowercase exception lists:
 * ASCII members are exactly A-Z (U+0041..005A) and a-z (U+0061..007A), 52
 * characters; it also includes U+00AA, U+00B5, U+00BA, U+00C0..00D6,
 * U+00D8..00F6, U+00F8..01BA, U+01BC..01BF, U+01C4..0293, U+0296..02B8,
 * U+02C0..02C1, ..., U+1E900..1E943, U+1F130..1F149, U+1F150..1F169,
 * U+1F170..1F189. Pure code-point property; not a case mapping or a
 * linguistic casing rule.
 */
QWU_API int qwu_is_cased(uint32_t scalar);
/*
 * Uppercase from Unicode 18.0.0 DerivedCoreProperties.txt: 1 for the 2026
 * scalars in its Uppercase property (678 listed ranges), and 0 otherwise.
 * This is the full derived property, not just the Other_Uppercase exception
 * list (which is unchanged): ASCII members are exactly A-Z
 * (U+0041..005A, 26 characters); ordinary capitals return 1 here and 0
 * there. It also includes non-ASCII forms such as U+00C0..00D6,
 * U+00D8..00DE, U+0100, U+0102, ..., U+0130, U+01C4, U+1E900..1E921,
 * U+1F130..1F149, U+1F150..1F169, U+1F170..1F189. Not Cased (U+0131 and
 * U+00DF are Cased but not Uppercase) and not a case mapping.
 */
QWU_API int qwu_is_uppercase(uint32_t scalar);
/*
 * Lowercase from Unicode 18.0.0 DerivedCoreProperties.txt: 1 for the 2740
 * scalars in its Lowercase property (711 listed ranges merged into 696
 * contiguous inclusive ranges), and 0 otherwise. This is the full derived
 * property, not just the Other_Lowercase exception list (which is
 * unchanged): ASCII members are exactly a-z (U+0061..007A, 26 characters);
 * ordinary lowercase letters return 1 here and 0 there. It also includes
 * U+00AA, U+00B5, U+00BA, U+00DF..00F6, U+00F8..00FF, U+0101, U+0103, ...,
 * U+1E922..1E943, U+1DFCD..1DFFF, U+1E030..1E06D. Not Uppercase and not a
 * case mapping (U+0131 is Lowercase=1, Uppercase=0, Cased=1; U+0130 is
 * Lowercase=0, Uppercase=1, Cased=1; U+1F130 is Lowercase=0, Cased=1).
 */
QWU_API int qwu_is_lowercase(uint32_t scalar);
/*
 * Case_Ignorable from Unicode 18.0.0 DerivedCoreProperties.txt: 1 for the
 * 2890 scalars in its Case_Ignorable property (524 listed ranges merged
 * into 468 contiguous inclusive ranges), and 0 otherwise. Full derived
 * property: ASCII members are exactly U+0027 ('), U+002E (.), U+003A (:),
 * U+005E (^) and U+0060 (`) — 5 characters; ordinary letters are 0. It
 * also includes U+00A8, U+00AD, U+00AF, U+00B4, U+00B7..00B8, U+02B0..036F,
 * U+0374..0375, ..., U+200B..200F, ..., U+1E944..1E94B, U+1F3FB..1F3FF,
 * U+E0001, U+E0020..E007F, U+E0100..E01EF. It overlaps
 * Other_Grapheme_Extend only partly (U+200C is both; U+200D is
 * Case_Ignorable only). Pure code-point property; not a case mapping and
 * not an ignorable-text stripping rule.
 */
QWU_API int qwu_is_case_ignorable(uint32_t scalar);
/*
 * Changes_When_Casemapped from Unicode 18.0.0 DerivedCoreProperties.txt: 1
 * for the 3078 scalars in its 142 listed ranges, and 0 otherwise. ASCII
 * members are exactly A-Z and a-z (52 characters). It says that at least
 * one of the lowercase/uppercase/titlecase mappings of the scalar differs
 * from it; it is a pure code-point predicate and does not return any
 * mapping. Cased does not imply this property: U+00AA and U+1F130 are
 * Cased=1 but Changes_When_Casemapped=0; U+00DF is here and Lowercase=1
 * while Uppercase=0. Other members include U+00B5, U+00C0..00D6,
 * U+00D8..00F6, U+00F8..0137, U+0139..018C, U+018E..01A9, ...,
 * U+1DF95, U+1E900..1E943.
 */
QWU_API int qwu_is_changes_when_casemapped(uint32_t scalar);
/*
 * Changes_When_Lowercased from Unicode 18.0.0 DerivedCoreProperties.txt: 1
 * for the 1508 scalars in its 636 listed ranges, and 0 otherwise. ASCII
 * members are exactly A-Z (U+0041..005A, 26 characters); ASCII lowercase
 * letters and digits are 0. It says the lowercase mapping of the scalar
 * differs from the scalar; it is a pure code-point predicate and returns
 * no mapping. Not Cased and not Changes_When_Casemapped: U+00DF (ß) and
 * U+0061 are Lowercase/Cased but here 0; U+0130 (İ) is here 1; U+0131 is
 * here 0 while Lowercase=1; U+1F130 is Cased=1 but here 0. Other members
 * include U+00C0..00D6, U+00D8..00DE, U+0100, U+0102, U+0104, ...,
 * U+0130, U+01C4, U+01C5, ..., U+1DF72..1DF7E, U+1E900..1E921.
 */
QWU_API int qwu_is_changes_when_lowercased(uint32_t scalar);
/*
 * Changes_When_Uppercased from Unicode 18.0.0 DerivedCoreProperties.txt: 1
 * for the 1601 scalars in its 653 listed ranges, and 0 otherwise. ASCII
 * members are exactly a-z (U+0061..007A, 26 characters); ASCII capitals and
 * digits are 0. It says the uppercase mapping of the scalar differs from
 * the scalar; it is a pure code-point predicate and returns no mapping.
 * Not Cased and not Changes_When_Lowercased: U+0041 and U+1F130 are Cased=1
 * but here 0; U+0061 is here 1 and Lowercase=1; U+00DF (ß) and U+00B5 are
 * here 1 and Lowercase=1 while Uppercase=0; U+0130 is here 0 and
 * Uppercase=1; U+0131 is here 1 and Lowercase=1. Other members include
 * U+00DF..00F6, U+00F8..00FF, U+0101, U+0103, ..., U+01C5, ..., U+0345,
 * U+1DF75, U+1DF77, U+1DF79, U+1DF7B, U+1DF7D, U+1DF7F, U+1DF95,
 * U+1E922..1E943.
 */
QWU_API int qwu_is_changes_when_uppercased(uint32_t scalar);
/*
 * Changes_When_Titlecased from Unicode 18.0.0 DerivedCoreProperties.txt: 1
 * for the 1528 scalars in its 652 listed ranges, and 0 otherwise. ASCII
 * members are exactly a-z (U+0061..007A, 26 characters); ASCII capitals and
 * digits are 0. It says the titlecase mapping of the scalar differs from
 * the scalar; it is a pure code-point predicate and returns no mapping.
 * Not Cased: U+0041, U+01C5 (titlecase Dž, maps to itself) and U+1F130 are
 * Cased=1 but here 0; U+0061 and U+0131 are here 1 and Lowercase=1;
 * U+00DF (ß) is here 1, Lowercase=1, Uppercase=0; U+01C4 and U+01C6 are
 * here 1; U+0130 is here 0 and Uppercase=1. Other members include
 * U+00B5, U+00DF..00F6, U+00F8..00FF, U+0101, U+0103, ..., U+1DF75,
 * U+1DF77, U+1DF79, U+1DF7B, U+1DF7D, U+1DF7F, U+1DF95, U+1E922..1E943.
 */
QWU_API int qwu_is_changes_when_titlecased(uint32_t scalar);
/*
 * Changes_When_Casefolded from Unicode 18.0.0 DerivedCoreProperties.txt: 1
 * for the 1582 scalars in its 649 listed ranges, and 0 otherwise. ASCII
 * members are exactly A-Z (U+0041..005A, 26 characters); ASCII lowercase
 * letters and digits are 0. It says the full case folding of the scalar
 * differs from the scalar; it is a pure code-point predicate and returns
 * no folding mapping itself. Not Cased: U+0061, U+0131, U+00AA and U+1F130
 * are not here; U+0041 is here 1; U+00DF (ß, folds to "ss"), U+00B5,
 * U+0130, titlecase U+01C5, U+212A (Kelvin sign) and U+2126 (Ohm sign)
 * are here 1. Other members include U+00C0..00D6, U+00D8..00DF, U+0100,
 * U+0102, ..., U+1DF74..1DF7E, U+1DF95, U+1E900..1E921.
 */
QWU_API int qwu_is_changes_when_casefolded(uint32_t scalar);
/*
 * ID_Start from Unicode 18.0.0 DerivedCoreProperties.txt: 1 for the 158739
 * scalars in its ID_Start property (789 listed ranges merged into 695
 * contiguous inclusive ranges), and 0 otherwise. This is the full derived
 * property, not just the Other_ID_Start exception list: ASCII members are
 * exactly A-Z and a-z (52 characters); ASCII underscore U+005F, all ASCII
 * digits, combining U+0345 and U+200D are 0. Other members include U+00AA,
 * U+00B5, U+00BA, U+00C0..00D6, U+00D8..00F6, U+00F8..02C1, U+02C6..02D1,
 * U+02E0..02E4, ..., U+0131, U+01C5, ..., U+1EEAB..1EEBB, U+20000..2A6DF,
 * U+2A700..2B81E, U+2B820..2CEAD, U+2CEB0..2EBE0, U+2EBF0..2EE5D,
 * U+2F800..2FA1D, U+30000..3134A, U+31350..33479, U+3D000..3FC3F.
 * U+1F130 is Cased=1 but ID_Start=0. Pure code-point property; not an
 * identifier validation routine and not XID_Start/ID_Continue.
 */
QWU_API int qwu_is_id_start(uint32_t scalar);
/*
 * ID_Continue from Unicode 18.0.0 DerivedCoreProperties.txt: 1 for the
 * 162100 scalars in its ID_Continue property (1437 listed ranges merged
 * into 814 contiguous inclusive ranges), and 0 otherwise. This is the full
 * derived property, wider than ID_Start: ASCII members are exactly 0-9,
 * A-Z, underscore U+005F and a-z (63 characters). U+00B7, U+0300, U+0345,
 * U+200C/U+200D, U+FE33 and the variation selectors U+E0100..E01EF are
 * members here but not ID_Start. Other members include
 * U+00AA, U+00B5, U+00B7, U+00BA, U+00C0..00D6, U+00D8..00F6, ...,
 * U+0300..036F, ..., U+20000..2A6DF, U+2A700..2B81E, U+2B820..2CEAD,
 * U+2CEB0..2EBE0, U+2EBF0..2EE5D, U+2F800..2FA1D, U+30000..3134A,
 * U+31350..33479, U+3D000..3FC3F, U+E0100..E01EF. U+1F130 is Cased=1 but
 * ID_Continue=0. Pure code-point property; not an identifier validation
 * routine and not XID_Continue.
 */
QWU_API int qwu_is_id_continue(uint32_t scalar);
/*
 * XID_Start from Unicode 18.0.0 DerivedCoreProperties.txt: 1 for the 158716
 * scalars in its XID_Start property (792 listed ranges merged into 702
 * contiguous inclusive ranges), and 0 otherwise. ASCII members are exactly
 * A-Z and a-z (52 characters); underscore U+005F and ASCII digits are 0.
 * It is a strict subset of ID_Start: the ID_Start members U+037A, U+0E33,
 * U+0EB3, U+309B, U+309C, U+FC5E..FC63, U+FDFA, U+FDFB, U+FE70, U+FE72,
 * U+FE74, U+FE76, U+FE78, U+FE7A, U+FE7C, U+FE7E, U+FF9E and U+FF9F
 * (23 scalars) are excluded here; no character is added. Other members
 * include U+00AA, U+00B5, U+00BA, U+00C0..00D6, U+00D8..00F6, ...,
 * U+30000..3134A, U+31350..33479, U+3D000..3FC3F. U+1F130 is Cased=1 but
 * XID_Start=0. Pure code-point property; not an identifier validation
 * routine, not XID_Continue.
 */
QWU_API int qwu_is_xid_start(uint32_t scalar);
/*
 * XID_Continue from Unicode 18.0.0 DerivedCoreProperties.txt: 1 for the
 * 162081 scalars in its XID_Continue property (1441 listed ranges merged
 * into 821 contiguous inclusive ranges), and 0 otherwise. ASCII members
 * are exactly 0-9, A-Z, underscore U+005F and a-z (63 characters). Wider
 * than XID_Start: ASCII digits/underscore, U+00B7, U+0300, U+0345,
 * U+200C/U+200D and variation selectors U+E0100..E01EF are here but not
 * XID_Start; U+0E33, U+0EB3, U+FF9E and U+FF9F are here too though they
 * are not XID_Start. It is a strict subset of ID_Continue: 19 members of
 * ID_Continue are excluded — U+037A, U+309B, U+309C, U+FC5E..FC63, U+FDFA,
 * U+FDFB, U+FE70, U+FE72, U+FE74, U+FE76, U+FE78, U+FE7A, U+FE7C, U+FE7E
 * — and none is added. Other members include U+00AA, U+00B5, U+00BA,
 * U+00C0..00D6, U+30000..3134A, U+31350..33479, U+3D000..3FC3F. U+1F130 is
 * Cased=1 but XID_Continue=0. Pure code-point property; not an identifier
 * validation routine and not normalization.
 */
QWU_API int qwu_is_xid_continue(uint32_t scalar);
/*
 * Alphabetic from Unicode 18.0.0 DerivedCoreProperties.txt: 1 for the
 * 160254 scalars in its Alphabetic property (1220 listed ranges merged
 * into 775 contiguous inclusive ranges), and 0 otherwise. This is the full
 * derived property, much wider than Other_Alphabetic (which is unchanged):
 * ASCII members are exactly A-Z and a-z (52 characters); ASCII underscore
 * and digits are 0. It includes all letters plus Other_Alphabetic marks
 * and numbers: U+00AA, U+00B5, U+00BA, U+00C0..00D6, ..., U+0345
 * (combining, ID_Start=0), U+05B0, U+2160 (Roman numeral), U+24B6 (circled
 * A), U+3005, U+1F130, ..., U+30000..3134A, U+31350..33479,
 * U+3D000..3FC3F. U+1F1E6 is Alphabetic=0 (Regional_Indicator=1). Pure
 * code-point property; not a general letter/digit classification API.
 */
QWU_API int qwu_is_alphabetic(uint32_t scalar);
/*
 * Grapheme_Extend from Unicode 18.0.0 DerivedCoreProperties.txt: 1 for the
 * 2269 scalars in its Grapheme_Extend property (425 listed ranges merged
 * into 389 contiguous inclusive ranges), and 0 otherwise. The full derived
 * property has no ASCII members (all U+0000..007F are 0). Members include
 * U+0300..036F, U+0483..0489, U+0591..05BD, ..., U+094D (virama), U+0345,
 * U+05B0, ..., U+200C (ZWNJ, also Other_Grapheme_Extend=1), tag characters
 * U+E0020..E007F and variation selectors U+E0100..E01EF. U+200D (ZWJ) is 0
 * here while Case_Ignorable=1; U+093B, the emoji skin-tone modifiers
 * U+1F3FB..1F3FF and U+1F1E6 are 0. Pure code-point property; not grapheme
 * cluster segmentation.
 */
QWU_API int qwu_is_grapheme_extend(uint32_t scalar);
/*
 * Grapheme_Base from Unicode 18.0.0 DerivedCoreProperties.txt: 1 for the
 * 170464 scalars in its Grapheme_Base property (1819 listed ranges merged
 * into 910 contiguous inclusive ranges), and 0 otherwise. ASCII members
 * are exactly U+0020..007E (95 printable characters: space through tilde);
 * ASCII controls and U+007F are 0. Roughly the complement of
 * Grapheme_Extend at code-point level: U+00AD, U+0300, U+200B..U+200D,
 * U+E0020 and U+E0100 are not base; U+1F1E6 (Regional_Indicator=1) and the
 * skin-tone modifier U+1F3FB are base (though Grapheme_Extend=0 for the
 * latter). Other members include U+00A0..00AC, U+00AE..02FF, U+0370..0377,
 * U+037A..037F, ..., U+2160, U+3000, ..., U+1FB94..1FBFA, U+20000..2A6DF,
 * U+30000..3134A, U+31350..33479, U+3D000..3FC3F. Pure code-point
 * property; not grapheme cluster segmentation.
 */
QWU_API int qwu_is_grapheme_base(uint32_t scalar);
/*
 * Grapheme_Link from Unicode 18.0.0 DerivedCoreProperties.txt: 1 for the 69
 * virama-like scalars in its 64 listed ranges (merged into 58 contiguous
 * inclusive ranges), and 0 otherwise. No ASCII members. Members are
 * U+094D, U+09CD, U+0A4D, U+0ACD, U+0B4D, U+0BCD, U+0C4D, U+0CCD,
 * U+0D3B..0D3C, U+0D4D, U+0DCA, ..., U+A806, ..., U+10A3F, U+11046, ...,
 * U+11F41..11F42, U+1612F. It is a subset of Grapheme_Extend: U+094D is in
 * both, while U+0300 and U+200C are Extend-only (Grapheme_Link=0).
 * Grapheme_Link is deprecated by Unicode for grapheme segmentation in favour
 * of Indic_Conjunct_Break (InCB is not provided here); this is a pure
 * code-point predicate, not a conjunct or grapheme-break rule.
 */
QWU_API int qwu_is_grapheme_link(uint32_t scalar);
/*
 * Indic_Conjunct_Break (InCB) from Unicode 18.0.0 DerivedCoreProperties.txt:
 * a single-valued enum property over the whole scalar range. Returns
 * QWU_INCB_LINKER for the 23 scalars in 22 ranges (viramas: U+094D, U+09CD,
 * U+0ACD, U+0B4D, U+0C4D, U+0D4D, U+1039, U+17D2, U+1A60, U+1B44, U+1BAB,
 * U+1CF5..1CF6, U+A9C0, U+AAF6, U+10A3F, U+11133, U+113D0, U+1193E,
 * U+11A3A, U+11A47, U+11A99, U+11F42); QWU_INCB_CONSONANT for the 913
 * scalars in 78 ranges (e.g. U+0915..0939, U+0958..095F, ..., U+11F12..11F33);
 * QWU_INCB_EXTEND for the 2254 scalars in 383 merged ranges (415 listed;
 * e.g. U+0300..036F, U+0345, U+093C, U+200D, U+1F3FB..1F3FF,
 * U+E0020..E007F, U+E0100..E01EF); QWU_INCB_NONE for all other scalars
 * (including all ASCII, U+093B, U+093E, U+1F1E6 and U+200C). Linker is a
 * subset of Grapheme_Link/Grapheme_Extend; InCB Extend differs slightly
 * from Grapheme_Extend (U+200D and U+1F3FB..1F3FF are InCB Extend only;
 * U+200C is Grapheme_Extend only). Pure code-point values, not grapheme
 * cluster or conjunct segmentation.
 */
QWU_API QwuIndicConjunctBreak qwu_indic_conjunct_break(uint32_t scalar);
/*
 * East_Asian_Width from Unicode 18.0.0 EastAsianWidth-18.0.0.txt: a
 * single-valued enum over the whole scalar range. Returns QWU_EAW_A
 * (Ambiguous: 138739 scalars in 179 merged ranges of 198 listed, e.g.
 * U+00A1, U+E0100..E01EF, U+F0000..FFFFD, U+100000..10FFFD), QWU_EAW_F
 * (Fullwidth: 3 ranges, 104 scalars: U+3000, U+FF01..FF60, U+FFE0..FFE6),
 * QWU_EAW_H (Halfwidth: 7 ranges, 123 scalars, e.g. U+20A9, U+FF61..FFBE),
 * QWU_EAW_NA (Narrow: 7 ranges, 111 scalars, e.g. ASCII U+0020..007E and
 * U+00A2..00A3, U+00A5..00A6, U+00AC, U+00AF, U+27E6..27ED, U+2985..2986),
 * QWU_EAW_W (Wide: 125 ranges, 183762 scalars, e.g. U+1100..115F,
 * U+4E00..9FFF, U+1F300.., U+20000..2FFFD, U+30000..3FFFD) or QWU_EAW_N
 * (Neutral: 791273 scalars = 34387 explicitly listed + 756886 unlisted
 * defaults, including U+0000..001F, U+007F..00A0, U+00B5, U+1F1E6,
 * U+E0001, U+0378 and U+10FFFF). Total 1,114,112 scalars: N 791273,
 * A 138739, F 104, H 123, Na 111, W 183762. Pure code-point values; not
 * line breaking and not a terminal cell-width policy.
 */
QWU_API QwuEastAsianWidth qwu_east_asian_width(uint32_t scalar);
/*
 * Grapheme_Cluster_Break from Unicode 18.0.0 auxiliary/
 * GraphemeBreakProperty.txt: a single-valued enum over the whole scalar
 * range; @missing 0000..10FFFF; Other. Listed records cover 18138 scalars in
 * 1392 merged ranges; all other scalars are QWU_GCB_OTHER (1,095,974 of
 * 1,114,112). Values and counts: CR 1 (000D); LF 1 (000A); CONTROL 3893 in
 * 19 merged ranges (0000..0009, 000B..000C, 000E..001F, 007F..009F, 00AD,
 * 061C, 180E, 200B, 200E..200F, 2028..202E, 2060..206F, FEFF, FFF0..FFFB,
 * 13430..1343F, 1BCA0..1BCA3, 1D173..1D17A, E0000..E001F, E0080..E00FF,
 * E01F0..E0FFF); EXTEND 2274 in 390 merged ranges (0300..036F, 0483..0489,
 * ..., 200C, 1F3FB..1F3FF, E0020..E007F, E0100..E01EF); ZWJ 1 (200D);
 * REGIONAL_INDICATOR 26 (1F1E6..1F1FF); PREPEND 27 in 15 ranges
 * (0600..0605, 06DD, 070F, ..., 11D46, 11F02); SPACING_MARK 381 in 158
 * ranges (0903, 093B, 093E..0940, ...); L 125 (1100..115F, A960..A97C);
 * V 100 (1160..11A7, D7B0..D7C6, 16D63, 16D67..16D6A); T 137 (11A8..11FF,
 * D7CB..D7FB); LV 399 (AC00, AC1C, ...); LVT 10773 in 399 ranges
 * (AC01..AC1B, AC1D..AC37, ...). ASCII: LF 1, CR 1, CONTROL 31, OTHER 95.
 * Pure code-point values; not the pairwise UAX #29 break rules and not
 * cluster segmentation.
 */
QWU_API QwuGraphemeClusterBreak qwu_grapheme_cluster_break(uint32_t scalar);
/*
 * Sentence_Break from Unicode 18.0.0 auxiliary/SentenceBreakProperty.txt: a
 * single-valued enum over the whole scalar range; @missing 0000..10FFFF;
 * Other. Listed records cover 162813 scalars in 2549 merged ranges; the
 * remaining 951299 scalars are QWU_SBP_OTHER (default). Counts: ATERM 4
 * (002E, 2024, FE52, FF0E); CR 1 (000D); CLOSE 197 in 46 ranges (0022,
 * 0027..0029, ..., FF62..FF63, 1F676..1F678); EXTEND 2680 in 336 ranges
 * (0300..036F, ..., E0020..E007F, E0100..E01EF); FORMAT 60 in 15 ranges
 * (00AD, 061C, ..., 1D173..1D17A, E0001); LF 1 (000A); LOWER 2693 in 694
 * ranges (0061..007A, 00AA, ..., 1E922..1E943); NUMERIC 785 in 79 ranges
 * (0030..0039, ..., 1FBF0..1FBF9); OLETTER 154159 in 578 ranges (01BB,
 * 01C0..01C3, ..., 31350..33479, 3D000..3FC3F); SCONTINUE 31 in 20 ranges
 * (002C..002D, 003A..003B, ..., FF64); STERM 168 in 85 ranges (0021, 003F,
 * ..., 1DA88); SEP 3 (0085, 2028..2029); SP 20 in 9 ranges (0009,
 * 000B..000C, ..., 3000); UPPER 2011 in 679 ranges (0041..005A, ...,
 * 1F170..1F189). ASCII: ATERM 1, CR 1, CLOSE 8, LF 1, LOWER 26, NUMERIC 10,
 * SCONTINUE 4, STERM 2, SP 4, UPPER 26, OTHER 45. U+0040 is Other; U+2024
 * is ATERM; U+0085 and U+2028 are SEP; U+00AD and U+E0001 are FORMAT;
 * U+01BB is OLETTER. Pure code-point values; not UAX #29 sentence boundary
 * rules and not sentence segmentation.
 */
QWU_API QwuSentenceBreak qwu_sentence_break(uint32_t scalar);
/*
 * Hangul_Syllable_Type from Unicode 18.0.0 HangulSyllableType.txt: a
 * single-valued enum over the whole scalar range; @missing Not_Applicable.
 * No ASCII members. Listed records cover 11529 scalars in 804 merged
 * ranges: L 125 (1100..115F, A960..A97C); V 95 (1160..11A7, D7B0..D7C6);
 * T 137 (11A8..11FF, D7CB..D7FB); LV 399 (AC00, AC1C, ..., D788); LVT 10773
 * in 399 ranges (AC01..AC1B, AC1D..AC37, ..., D789..D7A3). QWU_HST_NA is
 * the default for the remaining 1102583 scalars (e.g. 0041, 10FFFF).
 * Pure code-point values; not syllable composition/decomposition and not
 * UAX #29 boundary rules.
 */
QWU_API QwuHangulSyllableType qwu_hangul_syllable_type(uint32_t scalar);
/*
 * Algorithmic Hangul syllable composition (Unicode Standard, Hangul
 * Syllable Composition, the arithmetic used by NFC). The modern jamo
 * counts are fixed: L 19 (U+1100..U+1112), V 21 (U+1161..U+1175),
 * T 28 (U+11A7..U+11C2, with U+11A7 itself not being a trailing jamo),
 * SBase U+AC00, LBase U+1100, VBase U+1161, TBase U+11A7, NCount 588,
 * SCount 11172.
 *
 * qwu_hangul_compose(first, second) returns the composed syllable:
 *   - first an L jamo and second a V jamo -> the LV syllable
 *     (e.g. U+1100 + U+1161 -> U+AC00);
 *   - first an LV syllable ((first - SBase) % TCount == 0) and second a
 *     trailing T jamo U+11A8..U+11C2 -> the LVT syllable
 *     (e.g. U+AC00 + U+11A8 -> U+AC01).
 * Any other pair returns 0 (including extended L jamo U+A960..U+A97C,
 * TBase U+11A7 as second, LVT+T, LV+V, LV+T out of range, non-Hangul
 * scalars). 0 is never a composed syllable.
 *
 * qwu_hangul_decompose(syllable, out) writes the canonical decomposition
 * of a precomposed syllable U+AC00..U+D7A3 into out[0]=L, out[1]=V and,
 * for LVT syllables, out[2]=T; out must have room for 3 scalars. Returns
 * 2 for an LV syllable (out[2] is not written), 3 for an LVT syllable,
 * and 0 for a non-syllable syllable value or NULL out (nothing written).
 * These are pure arithmetic helpers, not full NFC/NFD normalization.
 */
QWU_API uint32_t qwu_hangul_compose(uint32_t first, uint32_t second);
QWU_API int qwu_hangul_decompose(uint32_t syllable, uint32_t out[3]);
/*
 * Canonical_Combining_Class (ccc) from Unicode 18.0.0 UnicodeData.txt (field
 * 3; UAX #44): returns the class of the scalar, or 0 when the scalar has no
 * non-zero class. 1002 scalars have a non-zero class in 55 distinct values
 * (1..240, max 240); adjacent scalars with the same class are merged into
 * 422 ranges. All ASCII scalars, unlisted scalars and scalars above
 * U+10FFFF return 0 (1113110 of 1114112 scalars in U+0000..U+10FFFF are 0).
 * Examples: U+0300/U+0301/U+20D0 230, U+0315 232, U+0321/U+0322 202,
 * U+0334/U+1D167 1, U+05B0 10, U+093C 7, U+094D 9, U+3099/U+309A 8,
 * U+0F71 129, U+0F72 130. Pure data lookup in a 422-entry sorted table
 * (binary search); canonical ordering/composition is not implemented here.
 */
QWU_API uint8_t qwu_canonical_combining_class(uint32_t scalar);
/*
 * UAX #15 Canonical Ordering Algorithm (D109) for one scalar sequence:
 * stably sorts each maximal run of scalars with non-zero ccc into ascending
 * ccc order in place (the class is obtained with qwu_canonical_combining_class).
 * Scalars with ccc = 0 (starters) are never moved or crossed; scalars with
 * equal ccc keep their relative order. NULL and count < 2 are no-ops. This
 * performs the ordering step only; it does not decompose, compose or check
 * normalization forms, and it does not allocate.
 */
QWU_API void qwu_canonical_order(uint32_t *scalars, size_t count);
/*
 * Full canonical decomposition (NFD form) of a single scalar. Writes the
 * recursively expanded canonical decomposition into out and returns the
 * number of scalars written (1..4), or 0 when out is NULL or capacity is
 * too small (in that case nothing is written). Every scalar without a
 * canonical mapping decomposes to itself (returns 1); Hangul syllables
 * U+AC00..U+D7A3 decompose arithmetically to L, V (and T); the 2081
 * canonical mappings from UnicodeData.txt field 5 (no compatibility tags)
 * are expanded recursively so e.g. U+212B -> U+0041 U+030A and
 * U+1F82 -> U+03B1 U+0313 U+0300 U+0345. Compatibility decompositions
 * (e.g. U+FB01) are NOT applied; scalars above U+10FFFF return themselves.
 * Output is not reordered here (use qwu_canonical_order on the result);
 * this is canonical decomposition only, not normalization quick checks.
 */
QWU_API size_t qwu_canonical_decompose(uint32_t scalar, uint32_t *out, size_t capacity);
/*
 * String-level NFD (canonical decomposition + canonical ordering): for each
 * input scalar, appends its full canonical decomposition (as produced by
 * qwu_canonical_decompose) and then applies qwu_canonical_order (UAX #15
 * canonical ordering) to the whole output. Writes the normalized sequence
 * to out and returns the number of scalars written. Returns 0 without
 * writing anything when count == 0, scalars == NULL, out == NULL or
 * capacity is smaller than the required output length (two passes: the
 * required length is computed first). The required length is at most
 * 4 * count because every scalar decomposes to at most 4 scalars. Only
 * canonical NFD is computed: no compatibility decomposition, no canonical
 * composition, no normalization form checks, no allocation, and not full
 * Unicode normalization of arbitrary text (input is UTF-32 scalars only,
 * no validation of scalar values).
 */
QWU_API size_t qwu_nfd_normalize(const uint32_t *scalars, size_t count, uint32_t *out, size_t capacity);
/*
 * String-level NFC: the input is normalized to NFD with qwu_nfd_normalize
 * (which enforces capacity and returns 0 without writing when the NFD does
 * not fit), then canonical composition is applied in place: 961 primary
 * composite pairs from UnicodeData.txt canonical mappings minus
 * DerivedNormalizationProps.txt Full_Composition_Exclusion (85 excluded
 * two-scalar mappings), plus Hangul L+V and LV+T composition arithmetic.
 * A combining scalar composes with the current starter only when the
 * intervening class does not block it (lastClass < chClass or lastClass ==
 * 0) and the pair has a composite; ccc = 0 scalars become new starters.
 * Returns the NFC length, or 0 without writing for empty input, NULL
 * input/output, or capacity smaller than the NFD length (two passes, no
 * allocation). Canonical NFC only; no compatibility decomposition, no
 * NFKC/NFKD; input is UTF-32 scalars only and scalar values are not
 * validated.
 */
QWU_API size_t qwu_nfc_normalize(const uint32_t *scalars, size_t count, uint32_t *out, size_t capacity);
/*
 * String-level NFKD (compatibility decomposition + canonical ordering): for
 * each input scalar, applies the full compatibility decomposition
 * recursively (3,901 compatibility mappings with <tag> from UnicodeData.txt
 * field 5, 2,081 canonical mappings and Hangul arithmetic), writes the
 * result to out and then applies qwu_canonical_order to the whole output.
 * Returns the number of scalars written, or 0 without writing for empty
 * input, NULL pointers, or capacity smaller than the required output
 * length (two passes: length first; maximum per scalar is 18, from U+FDFA).
 * Examples: U+00A0 -> U+0020; U+FB01 -> U+0066 U+0069; U+2460 -> U+0031;
 * U+FF21 -> U+0041; U+FDFA -> 18 Arabic scalars; U+00C0 -> U+0041 U+0300;
 * U+AC01 -> U+1100 U+1161 U+11A8. NFKD only: no composition, no NFC/NFKC,
 * no normalization quick check, no allocation; UTF-32 scalars only, scalar
 * values are not validated.
 */
QWU_API size_t qwu_nfkd_normalize(const uint32_t *scalars, size_t count, uint32_t *out, size_t capacity);
/*
 * Output-size helpers for the full decompositions: qwu_nfd_normalize_length
 * (scalars, count) returns the number of scalars qwu_nfd_normalize would
 * write (sum over input scalars of each scalar's canonical decomposition
 * length; canonical reordering never changes the length, and per-scalar
 * decomposition is at most 4 scalars); qwu_nfkd_normalize_length returns the
 * same for qwu_nfkd_normalize (compatibility decomposition, at most 18
 * scalars per scalar ? U+FDFA). Both return 0 when scalars == NULL or
 * count == 0 (the same cases in which the normalizers return 0); scalar
 * values are not validated. Pass the returned count as capacity to the
 * corresponding normalizer to size a buffer in one call. No allocation or
 * locale. Examples (as scalar counts): 00C0 -> NFD 2 (0041 0300), NFKD 2;
 * FB01 -> NFD 1 (unchanged), NFKD 2 (0066 0069); FDFA -> NFD 1, NFKD 18;
 * AC01 -> NFD 3, NFKD 3; a 21-scalar NFC text -> NFD length equals the NFD
 * output. Note: NFC, NFKC and NFKC_Casefold output lengths are not provided
 * here because composition can shorten the decomposed output.
 */
QWU_API size_t qwu_nfd_normalize_length(const uint32_t *scalars, size_t count);
QWU_API size_t qwu_nfkd_normalize_length(const uint32_t *scalars, size_t count);
/*
 * Encoded UTF-8 output-size helpers for the full decompositions: return the
 * number of UTF-8 bytes that NFD / NFKD decomposition of the valid UTF-8
 * input would need (sum over decoded scalars of the UTF-8 encoded lengths
 * of each scalar's canonical / compatibility decomposition; canonical
 * reordering does not change the encoded byte count). *valid is set to 1
 * on success (empty input: 0 with valid 1) and to 0 (return 0) for
 * malformed UTF-8 or NULL bytes with length > 0. No UTF-32 buffer is
 * required, no allocation/locale. Examples: C3 80 (?) -> NFD 3 bytes
 * (41 CC 80), NFKD 3; EF AC 81 (?) -> NFD 3 (unchanged), NFKD 2 (fi);
 * EF B7 BA (FDFA) -> NFD 3, NFKD 33 (18 scalars: 15 Arabic letters at 2
 * bytes each plus 3 spaces at 1 byte each);
 * EA B0 81 (AC01) -> NFD 9 (three 3-byte jamo), NFKD 9. Note: these size
 * the decomposition output only; NFC/NFKC/NFKC_Casefold encoded output
 * sizes are not provided.
 */
QWU_API size_t qwu_utf8_nfd_normalize_length(const uint8_t *bytes, size_t length, int *valid);
QWU_API size_t qwu_utf8_nfkd_normalize_length(const uint8_t *bytes, size_t length, int *valid);
/*
 * Encoded UTF-16 output-size helpers for the full decompositions,
 * counterparts of qwu_utf8_nfd_normalize_length /
 * qwu_utf8_nfkd_normalize_length: return the number of UTF-16 code units
 * that NFD / NFKD decomposition of the valid UTF-16 input would need (sum
 * over decoded scalars of the UTF-16 encoded unit lengths of each scalar's
 * canonical / compatibility decomposition; reordering does not change the
 * encoded unit count). *valid is set to 1 on success (empty input: 0 with
 * valid 1) and to 0 (return 0) for malformed UTF-16 (lone surrogates,
 * truncated pairs) or NULL units with length > 0. No UTF-32 buffer is
 * required, no allocation/locale. Examples: 00C0 (?) -> NFD 2 units
 * (0041 0300), NFKD 2; FB01 (?) -> NFD 1 (unchanged), NFKD 2 (0066 0069);
 * FDFA -> NFD 1, NFKD 18; AC01 (?) -> NFD 3, NFKD 3. Note: these size the
 * decomposition output only; NFC/NFKC/NFKC_Casefold encoded output sizes
 * are not provided.
 */
QWU_API size_t qwu_utf16_nfd_normalize_length(const uint16_t *units, size_t length, int *valid);
QWU_API size_t qwu_utf16_nfkd_normalize_length(const uint16_t *units, size_t length, int *valid);
/*
 * qwu_utf8_nfd_normalize normalizes valid UTF-8 input to UTF-8 NFD
 * (UAX #15 canonical decomposition plus canonical ordering of combining
 * marks) without allocation or an intermediate UTF-32 buffer: returns 1 on
 * success and writes the number of output bytes to *out_count; returns 0 on
 * failure (*out_count = 0) for out_count == NULL, malformed UTF-8, NULL
 * bytes with length > 0, NULL out with non-empty output, or capacity
 * smaller than the required byte count (query it first with
 * qwu_utf8_nfd_normalize_length). Empty input succeeds with 0 bytes
 * (out may be NULL). On invalid input or insufficient capacity nothing is
 * written; out must not overlap bytes. Two passes: validate/size with
 * qwu_utf8_nfd_normalize_length, then emit decomposition/ordering
 * streaming. Examples: C3 80 (?) -> 41 CC 80; EA B0 81 (AC01) -> E1 84 80
 * E1 85 A1 E1 86 A8 (the three NFD jamo); 61 CC 87 CC A3 (a + dot above +
 * dot below) -> 61 CC A3 CC 87 (marks ordered CCC 220 before CCC 230);
 * 61 0300 + 0323 (precomposed a-grave + dot below) -> 61 0323 0300;
 * CE B1 (alpha) -> unchanged. No NFC/NFKC/NFKD encoded normalizer is
 * provided here.
 */
QWU_API int qwu_utf8_nfd_normalize(const uint8_t *bytes, size_t length, uint8_t *out, size_t capacity, size_t *out_count);
/*
 * qwu_utf8_nfkd_normalize is the compatibility-decomposition counterpart
 * of qwu_utf8_nfd_normalize: normalizes valid UTF-8 input to UTF-8 NFKD
 * (per-scalar compatibility decomposition, then canonical ordering of
 * combining marks) without allocation or a UTF-32 intermediate. Same
 * success/failure contract: returns 1 and writes output bytes to
 * *out_count on success; returns 0 (*out_count = 0, out untouched) for
 * out_count == NULL, malformed UTF-8, NULL bytes with positive length,
 * NULL out with non-empty output, or capacity smaller than the required
 * byte count (query with qwu_utf8_nfkd_normalize_length); empty input
 * succeeds with 0; out must not overlap bytes. Examples: C3 80 (?) ->
 * 41 CC 80; EF AC 81 (?) -> 66 69 (fi); EF B7 BA (FDFA) -> 33 bytes (18
 * scalars: 15 Arabic letters at 2 bytes plus 3 spaces at 1 byte); EA B0 81
 * (AC01) -> E1 84 80 E1 85 A1 E1 86 A8; C2 A0 (NBSP) -> 20; EF BC A1
 * (fullwidth A) -> 41; C2 B2 (superscript two) -> 32. No NFC/NFKC encoded
 * normalizer or UTF-16/UTF-32 encoded normalizer is provided here.
 */
QWU_API int qwu_utf8_nfkd_normalize(const uint8_t *bytes, size_t length, uint8_t *out, size_t capacity, size_t *out_count);
/*
 * qwu_utf16_nfd_normalize / qwu_utf16_nfkd_normalize are the UTF-16
 * counterparts of qwu_utf8_nfd_normalize / qwu_utf8_nfkd_normalize:
 * normalize valid UTF-16 input to UTF-16 NFD (per-scalar canonical
 * decomposition + canonical ordering of combining marks) or UTF-16 NFKD
 * (per-scalar compatibility decomposition + canonical ordering) without
 * allocation or a UTF-32 intermediate buffer. Return 1 on success and write
 * the number of output UTF-16 code units to *out_count; return 0
 * (*out_count = 0, out untouched) for out_count == NULL, malformed UTF-16
 * (lone surrogates / truncated pairs), NULL units with positive length,
 * NULL out with non-empty output, or capacity smaller than the required
 * unit count (query with qwu_utf16_nfd_normalize_length /
 * qwu_utf16_nfkd_normalize_length). Empty input succeeds with 0; out must
 * not overlap units. No allocation, no locale. Examples (units): NFD 00C0
 * -> 0041 0300; AC01 -> 1100 1161 11A8; 0061 0307 0323 -> 0061 0323 0307;
 * 0061 0300 0323 -> 0061 0323 0300; leading 0307 0323 -> 0323 0307. NFKD
 * 00C0 -> 0041 0300; FB01 -> 0066 0069; FDFA -> 18 units; AC01 -> 1100
 * 1161 11A8; 00A0 -> 0020; 00B2 -> 0032; FF21 -> 0041. No NFC/NFKC encoded
 * normalizer is provided here.
 */
QWU_API int qwu_utf16_nfd_normalize(const uint16_t *units, size_t length, uint16_t *out, size_t capacity, size_t *out_count);
QWU_API int qwu_utf16_nfkd_normalize(const uint16_t *units, size_t length, uint16_t *out, size_t capacity, size_t *out_count);
/*
 * qwu_utf8_nfc_normalize / qwu_utf8_nfkc_normalize normalize valid UTF-8
 * input to UTF-8 NFC / NFKC without allocation or a UTF-32 intermediate:
 * the input is canonically (NFC) or compatibility (NFKC) decomposed,
 * canonically ordered and canonically composed with the same pair
 * composition and blocking rules as qwu_nfc_normalize /
 * qwu_nfkc_normalize (including Hangul L+V and LV+T arithmetic). Ordered
 * decomposed scalars are emitted DIRECTLY into out: the starter is written
 * at its position and combining marks either compose with it in place
 * (already-written tail marks are shifted right when the composite starter
 * is longer) or are appended; the full decomposition is never staged.
 * Return 1 on success and write the actual output byte count to *out_count;
 * return 0 (*out_count = 0, out untouched) for out_count == NULL, malformed
 * UTF-8, NULL bytes with positive length, NULL out with non-empty output,
 * or capacity smaller than the FINAL NFC/NFKC output byte count (the exact
 * count is returned by qwu_utf8_nfc_normalize_length /
 * qwu_utf8_nfkc_normalize_length; capacity == final length suffices).
 * Empty input succeeds with 0; out must not overlap bytes.
 * No locale. Examples: NFC 0041 030A (A + ring above) -> C3 85 (?);
 * 0041 0301 -> C3 81 (?); E1 84 80 E1 85 A1 (Hangul jamo L V) -> EA B0 80
 * (?); 0061 0323 0307 -> E1 BA A1 0307; 0061 0323 0300 -> E1 BA A1 0300.
 * NFKC EF AC 81 (?) -> 66 69; C2 A0 -> 20; EF BC A1 -> 41; E2 91 A0 ->
 * 31; 0065 0301 -> C3 A9 (?); C3 80 -> C3 80.
 */

QWU_API int qwu_utf8_nfc_normalize(const uint8_t *bytes, size_t length, uint8_t *out, size_t capacity, size_t *out_count);
QWU_API int qwu_utf8_nfkc_normalize(const uint8_t *bytes, size_t length, uint8_t *out, size_t capacity, size_t *out_count);
/*
 * qwu_utf16_nfc_normalize / qwu_utf16_nfkc_normalize are the UTF-16
 * counterparts: allocation-free UTF-16 -> UTF-16 NFC / NFKC. Input is
 * canonically (NFC) or compatibility (NFKC) decomposed, canonically ordered
 * and composed with the same pair composition and blocking rules as
 * qwu_nfc_normalize / qwu_nfkc_normalize (including Hangul L+V and LV+T
 * arithmetic). Ordered decomposed scalars are emitted DIRECTLY into out
 * (no staged decomposition): the starter is written at its position and
 * combining marks compose with it in place (tail marks are shifted by
 * 1<->2 unit starter length changes) or are appended. Return 1 on success
 * and write the actual output unit count to *out_count; return 0
 * (*out_count = 0, out untouched) for out_count == NULL, malformed UTF-16
 * (lone surrogates / truncated pairs), NULL units with positive length,
 * NULL out with non-empty output, or capacity smaller than the FINAL
 * NFC/NFKC output unit count (exact count from
 * qwu_utf16_nfc_normalize_length / qwu_utf16_nfkc_normalize_length;
 * capacity == final length suffices).
 * Empty input succeeds with 0; out must not overlap units.
 * No locale. Examples (units): NFC 0041 030A -> 00C5 (?); 1100 1161 -> AC00
 * (?); 0061 0323 0307 -> 1EA1 0307; 0061 0323 0300 -> 1EA1 0300.
 * NFKC FB01 -> 0066 0069; 00A0 -> 0020; FF21 -> 0041; 2460 -> 0031;
 * 0065 0301 -> 00E9 (?); 00C0 -> 00C0.
 */
QWU_API int qwu_utf16_nfc_normalize(const uint16_t *units, size_t length, uint16_t *out, size_t capacity, size_t *out_count);
QWU_API int qwu_utf16_nfkc_normalize(const uint16_t *units, size_t length, uint16_t *out, size_t capacity, size_t *out_count);









/*
 * String-level NFKC: applies qwu_nfkd_normalize (full compatibility
 * decomposition + canonical ordering; returns 0 without writing for empty
 * input, NULL pointers or capacity below the NFKD length) and then the same
 * in-place canonical composition as qwu_nfc_normalize (961 primary pairs
 * plus Hangul L+V / LV+T, with the lastClass blocking rule). Returns the
 * NFKC length, or 0 without writing for empty input, NULL pointers or
 * capacity below the NFKD length. Examples: U+00A0 -> U+0020; U+FB01 ->
 * U+0066 U+0069; U+2460 -> U+0031; U+FF21 -> U+0041; U+0958 -> U+0915
 * U+093C (composition exclusion); U+00C0 -> U+00C0; U+212B -> U+00C5;
 * U+AC01 -> U+AC01; U+FDFA -> 18 Arabic scalars. NFKC only; no quick
 * check, no allocation, no locale; UTF-32 scalars only, values not
 * validated; single-scalar NFKC differs from the scalar for 5033 scalars.
 */
QWU_API size_t qwu_nfkc_normalize(const uint32_t *scalars, size_t count, uint32_t *out, size_t capacity);








/*
 * Vertical_Orientation from Unicode 18.0.0 VerticalOrientation.txt: a
 * single-valued enum over the whole scalar range; @missing 0000..10FFFF; R.
 * Explicit records cover 358195 scalars in 896 merged ranges; the 755917
 * unlisted scalars default to R. Totals: R 781387 (25470 explicitly listed
 * + 755917 unlisted), TR 51 in 16 ranges (2018..2019, 201C..201D,
 * 2329..232A, 3008..3011, ...), TU 163 in 40 ranges (3001..3002, 3041,
 * 3043, ...), U 332511 in 136 ranges (00A7, 00A9, 00AE, 00B1, 00BC..00BE,
 * 00D7, ..., 20000..2FFFD, 30000..3FFFD, F0000..FFFFD, 100000..10FFFD).
 * All ASCII scalars are R. Samples: 00A7, 3000, 1F600 and 20000 are U;
 * 0378, 10FFFF, E0100 and FF61 are R (0378/10FFFF unlisted defaults).
 * Pure code-point values; not vertical text layout or glyph rotation.
 */
QWU_API QwuVerticalOrientation qwu_vertical_orientation(uint32_t scalar);
/*
 * Word_Break from Unicode 18.0.0 auxiliary/WordBreakProperty.txt: a
 * single-valued enum over the whole scalar range; @missing 0000..10FFFF;
 * Other. Listed records cover 38516 scalars in 1114 merged ranges; the
 * remaining 1075596 scalars are QWU_WB_OTHER (default). Counts: ALETTER
 * 34488 (610 merged ranges), CR 1, DOUBLE_QUOTE 1, EXTEND 2684 (337),
 * EXTENDNUMLET 11 (7), FORMAT 58 (13), HEBREW_LETTER 75 (10), KATAKANA 337
 * (16), LF 1, MIDLETTER 9, MIDNUM 13 (12), MIDNUMLET 7 (6), NEWLINE 5 (3:
 * 000B..000C, 0085, 2028, 2029), NUMERIC 784 (79), REGIONAL_INDICATOR 26,
 * SINGLE_QUOTE 1, WSEGSPACE 14 (6), ZWJ 1. ASCII counts: ALetter 52, CR 1,
 * Double_Quote 1, ExtendNumLet 1, LF 1, MidLetter 1, MidNum 2, MidNumLet 1,
 * Newline 2, Numeric 10, Single_Quote 1, WSegSpace 1, Other 54 (sum 128).
 * Samples: 0041/0061 ALetter, 0030 Numeric, 0020 WSegSpace, 000A LF, 000D
 * CR, 0085 Newline, 00AD Format, 0300 Extend, 200D ZWJ, 05D0 Hebrew_Letter,
 * 30A1 Katakana, 005F ExtendNumLet, 2019 and 002E MidNumLet, 003A MidLetter,
 * 002C MidNum, 0027 Single_Quote, 0022 Double_Quote, 1F1E6
 * Regional_Indicator, 10FFFF Other. Pure code-point values; not UAX #29 word
 * boundary rules and not word segmentation.
 */
QWU_API QwuWordBreak qwu_word_break(uint32_t scalar);
/* Normalization forms (UAX #15) accepted by qwu_normalization_quick_check. */
typedef enum QwuNormalizationForm {
    QWU_NF_NFD = 0,
    QWU_NF_NFC = 1,
    QWU_NF_NFKD = 2,
    QWU_NF_NFKC = 3
} QwuNormalizationForm;
/*
 * Form-dispatching encoded normalizers: qwu_utf8_normalize /
 * qwu_utf16_normalize select one of the eight encoded normalizers by the
 * same QwuNormalizationForm enum used by the quick-check functions
 * (QWU_NF_NFD, QWU_NF_NFC, QWU_NF_NFKD, QWU_NF_NFKC) and have exactly the
 * selected normalizer's contract and failure semantics (return 1 on
 * success with output bytes/units in *out_count; 0 with *out_count = 0 on
 * invalid input, NULL output with non-empty output, insufficient capacity,
 * or out_count == NULL). For an enum value outside the four named forms
 * they return 0 and set *out_count = 0 without touching out (when
 * out_count != NULL). UTF-8 NFC/NFKC and UTF-16 NFC/NFKC keep the
 * final-output capacity bound of their specialized functions (capacity only
 * needs to cover the final composed output length; see above); NFD and
 * NFKD keep their decomposition-size output bounds. No allocation, no locale.
 * Examples: UTF-8 41 CC 8A with QWU_NF_NFC -> C3 85; QWU_NF_NFD -> 41 CC 8A;
 * UTF-16 {0065,0301} with QWU_NF_NFKC -> 00E9; QWU_NF_NFKD -> 0065 0301.
 */


/* Normalization quick-check values (per-scalar Quick_Check property). */
typedef enum QwuQuickCheck {
    QWU_QC_YES = 0,
    QWU_QC_NO = 1,
    QWU_QC_MAYBE = 2
} QwuQuickCheck;

/*
 * Per-scalar normalization quick check from Unicode 18.0.0
 * DerivedNormalizationProps.txt: returns QWU_QC_NO, QWU_QC_MAYBE (only NFC and
 * NFKC) or QWU_QC_YES for the given form. MAYBE exists only for NFC/NFKC
 * (49 shared ranges / 132 scalars, e.g. U+0300, U+0301, U+0323); N and M
 * counts: NFD No 13253 (242 ranges), NFC No 1120 (73), NFKC No 5033 (261),
 * NFKD No 17154 (413). Everything else is YES (including scalars above
 * U+10FFFF). Examples: U+00C0: NFD No, NFC Yes, NFKD No, NFKC Yes; U+0300:
 * NFC/NFKC Maybe, NFD/NFKD Yes; U+0958: NFC/NFKC No, NFD/NFKD No; U+212B:
 * NFC/NFKC No, NFD/NFKD No; U+FB01: NFC Yes, NFKC No, NFD Yes, NFKD No;
 * U+00A0: NFC Yes, NFKC No; U+AC00: NFC Yes, NFD No. An unknown form value
 * returns QWU_QC_NO conservatively. This reports the Quick_Check property
 * of one scalar only; it is not a whole-string quick check algorithm and
 * does no normalization.
 */
QWU_API int qwu_utf8_normalize(const uint8_t *bytes, size_t length, QwuNormalizationForm form, uint8_t *out, size_t capacity, size_t *out_count);
QWU_API int qwu_utf16_normalize(const uint16_t *units, size_t length, QwuNormalizationForm form, uint16_t *out, size_t capacity, size_t *out_count);
/*
 * qwu_normalize is the UTF-32 form dispatcher counterpart of
 * qwu_utf8_normalize / qwu_utf16_normalize: selects qwu_nfd_normalize,
 * qwu_nfc_normalize, qwu_nfkd_normalize or qwu_nfkc_normalize by the
 * QwuNormalizationForm enum (QWU_NF_NFD, QWU_NF_NFC, QWU_NF_NFKD,
 * QWU_NF_NFKC) and returns exactly the selected function's result: the
 * number of output scalars written to out, or 0 on failure (NULL
 * scalars/out with non-empty work, capacity too small, or invalid form;
 * count == 0 succeeds with 0). No allocation, no locale. Examples:
 * {0041, 030A} with QWU_NF_NFC -> {00C5}; with QWU_NF_NFD -> {0041, 030A};
 * {FB01} with QWU_NF_NFKC -> {0066, 0069}; with QWU_NF_NFD -> {FB01}.
 */
QWU_API size_t qwu_normalize(const uint32_t *scalars, size_t count, QwuNormalizationForm form, uint32_t *out, size_t capacity);
/*
 * qwu_utf8_nfkc_casefold normalizes valid UTF-8 input to UTF-8
 * NFKC_Casefold (qwu_nfkc_casefold semantics: map each scalar through
 * qwu_nfkc_casefold_scalar (0..18 scalars; some scalars delete), then
 * canonically order the mapped sequence and canonically compose it) without
 * allocation or a UTF-32 intermediate. Return 1 on success and write the
 * actual output byte count to *out_count; the output may be empty for
 * non-empty input (e.g. U+00AD soft hyphen maps to nothing). Return 0
 * (*out_count = 0, out untouched) for out_count == NULL, malformed UTF-8,
 * NULL bytes with positive length, NULL out with non-empty output, or
 * capacity smaller than the FINAL UTF-8 output byte count (the exact count
 * is also returned by qwu_utf8_nfkc_casefold_length). Emission composes
 * directly in out (canonical composition never shortens the encoded
 * starter), without staging the pre-composition mapped sequence, so
 * capacity == final length is sufficient and *out_count reports the actual
 * size. Empty input succeeds with 0. out must not overlap bytes. No locale. Examples:
 * C3 9F (sharp s) -> 73 73 (ss); E1 BA 9E (capital sharp S) -> 73 73;
 * C4 B0 (I with dot above) -> 69 CC 87; EF AC 81 (fi ligature) -> 66 69;
 * EF BC A1 (fullwidth A) -> 61; C2 AD (soft hyphen) -> 0 bytes;
 * C3 85 (A-ring) -> C3 A5 (a-ring); E2 84 AB (Kelvin sign) -> C3 A5;
 * E2 91 A0 (circled one) -> 31; CE A9 (Omega) -> CF 89 (omega).
 */
QWU_API int qwu_utf8_nfkc_casefold(const uint8_t *bytes, size_t length, uint8_t *out, size_t capacity, size_t *out_count);
/*
 * qwu_utf16_nfkc_casefold is the UTF-16 counterpart of
 * qwu_utf8_nfkc_casefold: allocation-free UTF-16 -> UTF-16 NFKC_Casefold
 * with the same result as qwu_nfkc_casefold (per-scalar
 * qwu_nfkc_casefold_scalar mapping 0..18 scalars, canonical ordering, then
 * canonical composition). Return 1 on success and write the actual output
 * unit count to *out_count; non-empty input may produce 0 units (e.g.
 * U+00AD). Return 0 (*out_count = 0, out untouched) for out_count == NULL,
 * malformed UTF-16 (lone surrogates / truncated pairs), NULL units with
 * positive length, NULL out with non-empty output, or capacity smaller
 * than the FINAL UTF-16 output unit count (the exact count is also returned
 * by qwu_utf16_nfkc_casefold_length). Emission composes directly in out
 * without staging the pre-composition mapped sequence, so capacity ==
 * final length is sufficient. Empty input succeeds with 0; out must not
 * overlap units. No allocation, no locale. Examples (units): 00DF -> 0073
 * 0073; 1E9E -> 0073 0073; 0130 -> 0069 0307; FB01 -> 0066 0069;
 * FF21 -> 0061; 00AD -> 0 units; 00C5 -> 00E5; 212B -> 00E5; 2460 -> 0031;
 * 03A9 -> 03C9; 0065 0301 with capacity 1 -> 00E9 (1 unit); capacity 0 ->
 * failure untouched.
 */
QWU_API int qwu_utf16_nfkc_casefold(const uint16_t *units, size_t length, uint16_t *out, size_t capacity, size_t *out_count);
/*
 * qwu_utf8_nfkc_casefold_length returns the exact byte count that
 * qwu_utf8_nfkc_casefold would produce for the same valid UTF-8 input
 * (after mapping, canonical ordering and canonical composition), without
 * needing a buffer and without allocation. It is the precise capacity
 * bound for qwu_utf8_nfkc_casefold (including empty outputs: 0). If valid
 * is not NULL, *valid is set to 1 for valid input (including empty) and 0
 * for malformed UTF-8 or bytes == NULL with length > 0 (returns 0 then).
 * Valid-but-empty mappings return 0 with *valid = 1. No locale.
 */
QWU_API size_t qwu_utf8_nfkc_casefold_length(const uint8_t *bytes, size_t length, int *valid);
/*
 * qwu_utf16_nfkc_casefold_length is the UTF-16 code-unit counterpart:
 * exact unit count that qwu_utf16_nfkc_casefold would produce for the same
 * valid UTF-16 input (0 with *valid = 1 for valid input that maps to
 * nothing). *valid (when not NULL) is 0 for malformed UTF-16 (lone
 * surrogates / truncated pairs) or units == NULL with length > 0 (returns
 * 0 then). No allocation, no locale.
 */
QWU_API size_t qwu_utf16_nfkc_casefold_length(const uint16_t *units, size_t length, int *valid);
/*
 * Exact final output lengths of the UTF-8 NFC / NFKC normalizers (after
 * canonical ordering and composition), computed by counting only: no
 * buffer, no allocation. qwu_utf8_nfc_normalize_length returns the byte
 * count that qwu_utf8_nfc_normalize would write to *out_count; the NFKC
 * variant does the same for qwu_utf8_nfkc_normalize (with compatibility
 * decomposition). This FINAL length is exactly the capacity that
 * qwu_utf8_nfc_normalize / qwu_utf8_nfkc_normalize require (they compose
 * directly into out), so these helpers are the exact capacity queries.
 * If valid is not NULL, *valid is 1 for valid UTF-8 (including
 * empty input: 0 bytes) and 0 for malformed UTF-8 or bytes == NULL with
 * length > 0 (returns 0 then). No locale. Examples: bytes 65 CC 81 (e +
 * acute) -> NFC 2 (C3 A9), NFKC 2; C3 85 -> 2; E2 84 AB (Angstrom) -> 2
 * (C3 A5); EF AC 81 (fi ligature) -> NFC 3, NFKC 2; 1100 1161 (Hangul
 * jamo) -> NFC 3 (EA B0 80), NFKC 3.
 */
QWU_API size_t qwu_utf8_nfc_normalize_length(const uint8_t *bytes, size_t length, int *valid);
QWU_API size_t qwu_utf8_nfkc_normalize_length(const uint8_t *bytes, size_t length, int *valid);
/*
 * UTF-16 code-unit counterparts: qwu_utf16_nfc_normalize_length /
 * qwu_utf16_nfkc_normalize_length return the exact final unit count that
 * qwu_utf16_nfc_normalize / qwu_utf16_nfkc_normalize would write, which is
 * exactly the capacity those normalizers require (they compose directly
 * into out).
 * valid (optional) 1 for valid UTF-16 (including empty: 0 units), 0 for
 * malformed UTF-16 or units == NULL with length > 0 (returns 0). Examples:
 * {0065, 0301} -> NFC 1, NFKC 1; {FB01} -> NFC 1, NFKC 2 (0066 0069);
 * {1100, 1161} -> NFC 1, NFKC 1; {212B} -> NFC 1, NFKC 1. No allocation,
 * no locale.
 */
QWU_API size_t qwu_utf16_nfc_normalize_length(const uint16_t *units, size_t length, int *valid);
QWU_API size_t qwu_utf16_nfkc_normalize_length(const uint16_t *units, size_t length, int *valid);
/*
 * qwu_utf8_normalize_length / qwu_utf16_normalize_length dispatch to the
 * four encoded output-length helpers using QwuNormalizationForm:
 * QWU_NF_NFD -> qwu_utf8/utf16_nfd_normalize_length (encoded decomposition
 * length; this is also the capacity bound for the NFD normalizer);
 * QWU_NF_NFKD -> qwu_utf8/utf16_nfkd_normalize_length (compatibility
 * decomposition length; capacity bound for the NFKD normalizer);
 * QWU_NF_NFC -> qwu_utf8/utf16_nfc_normalize_length (exact FINAL byte/unit
 * count of the NFC output); QWU_NF_NFKC -> qwu_utf8/utf16_nfkc_normalize_length
 * (exact FINAL count of the NFKC output, which is exactly the capacity the
 * NFC/NFKC normalizers require since they compose directly into out).
 * valid (optional) behaves as in the selected
 * helper; an enum value outside the four named forms returns 0 and sets
 * *valid = 0 (when valid != NULL) without touching any pointer. No
 * allocation. Examples (UTF-8 65 CC 81): NFD 3, NFKD 3, NFC 2, NFKC 2;
 * UTF-16 {0065, 0301}: NFD 2, NFKD 2, NFC 1, NFKC 1.
 */
QWU_API size_t qwu_utf8_normalize_length(const uint8_t *bytes, size_t length, QwuNormalizationForm form, int *valid);
QWU_API size_t qwu_utf16_normalize_length(const uint16_t *units, size_t length, QwuNormalizationForm form, int *valid);







QWU_API QwuQuickCheck qwu_normalization_quick_check(uint32_t scalar, QwuNormalizationForm form);
/*
 * Full case folding of one scalar (default, non-Turkic): uses the 1606
 * mappings with status C or F from Unicode 18.0.0 CaseFolding.txt (1501
 * single-scalar, 89 two-scalar, 16 three-scalar; T and S-only entries are
 * ignored). Writes 1..3 scalars to out and returns that count, or returns 0
 * when out is NULL (nothing written). Scalars without a mapping (including
 * scalars above U+10FFFF) are written unchanged with return count 1.
 * Examples: U+0041 -> 0061; U+00DF -> 0073 0073; U+0130 -> 0069 0307;
 * U+FB01 -> 0066 0069; U+1F88 -> 1F00 03B9; U+212A -> 006B; U+2126 -> 03C9;
 * U+0049 (T mapping ignored) -> 0069; U+0040 and U+AC00 unchanged.
 * This folds one scalar only; it is not string case folding, case mapping
 * (toLower/toUpper/titlecase), normalization or caseless matching.
 */
QWU_API size_t qwu_casefold_scalar(uint32_t scalar, uint32_t out[3]);
/*
 * String-level full case folding: each input scalar is mapped through
 * qwu_casefold_scalar (1..3 scalars) and the concatenated result is written
 * to out. Returns the number of scalars written, or 0 without writing when
 * count == 0, scalars == NULL, out == NULL, or capacity is smaller than the
 * required length (two passes: length first; output length is at most
 * 3 * count). The result is case-folded but NOT normalized; there is no
 * allocation and no locale dependence. Examples: 0041 00DF 0130 ->
 * 0061 0073 0073 0069 0307 (5); FB01 1F88 -> 0066 0069 1F00 03B9 (4);
 * AC00 0040 -> AC00 0040 (2). Folding is idempotent. UTF-32 scalars only;
 * scalar values are not validated.
 */
QWU_API size_t qwu_casefold(const uint32_t *scalars, size_t count, uint32_t *out, size_t capacity);
/*
 * Output-size helper for qwu_casefold: returns the number of scalars the
 * full case folding of scalars[0..count) would write (the sum of the 1..3
 * scalars produced by qwu_casefold_scalar for each input scalar), or 0 when
 * scalars == NULL or count == 0 (same cases in which qwu_casefold returns
 * 0). Pass the returned count as capacity to qwu_casefold to size a buffer
 * without guessing or allocating. No allocation, no locale.
 * Examples: 0041 00DF 0130 -> 5 (1+2+2); FB01 1F88 -> 4 (2+2);
 * AC00 0040 -> 2; empty/NULL -> 0.
 */
QWU_API size_t qwu_casefold_length(const uint32_t *scalars, size_t count);
/*
 * UTF-8 full case folding on encoded input: applies the same full case
 * folding as qwu_casefold_scalar / qwu_casefold directly to valid UTF-8 and
 * sizes/produces UTF-8 output without a UTF-32 buffer or allocation.
 * qwu_utf8_casefold_length(bytes, length, &valid) returns the number of
 * output bytes (0 for empty input); *valid is 1 on success and 0 (return 0)
 * for malformed UTF-8 or NULL bytes with length > 0.
 * qwu_utf8_casefold(bytes, length, out, capacity, &out_count) returns 1 on
 * success and sets *out_count to the bytes written; returns 0 and sets
 * *out_count = 0 without writing when out_count is NULL, bytes is NULL with
 * length > 0, the input is malformed UTF-8, or capacity/NULL out is too
 * small for the folded result. length == 0 returns 1 with *out_count == 0
 * (bytes/out may be NULL). Two passes (validate + size, then write).
 * Examples: "ABC" -> "abc"; "Stra?e" (C3 9F) -> "strasse"; C4 B0 (?) ->
 * 69 CC 87; EF AC 83 (?) -> "ffi". No normalization, no locale.
 */
QWU_API size_t qwu_utf8_casefold_length(const uint8_t *bytes, size_t length, int *valid);
QWU_API int qwu_utf8_casefold(const uint8_t *bytes, size_t length, uint8_t *out, size_t capacity, size_t *out_count);
/*
 * UTF-16 full case folding on encoded input (counterpart of
 * qwu_utf8_casefold): applies the full case folding of qwu_casefold_scalar
 * directly to valid UTF-16 code units, writing UTF-16 units; no UTF-32
 * buffer and no allocation/locale. qwu_utf16_casefold_length(units, length,
 * &valid) returns the folded unit count and *valid = 1, or 0 with
 * *valid = 0 for malformed UTF-16 (lone surrogates, truncated pairs) or
 * NULL units with length > 0. qwu_utf16_casefold(units, length, out,
 * capacity, &out_count) returns 1 and sets *out_count to units written;
 * returns 0 with *out_count = 0 without writing for NULL out_count,
 * malformed input, or capacity/NULL out too small; length 0 returns 1 with
 * *out_count = 0. Two passes. Result is folded, NOT normalized.
 * Examples: "ABC" -> "abc"; "Stra?e" (0053 0074 0072 0061 00DF 0065) ->
 * "strasse" (7 units); 0130 -> 0069 0307; FB03 -> 0066 0066 0069;
 * D801 DC00 (U+10400) -> D801 DC28 (U+10428).
 */
QWU_API size_t qwu_utf16_casefold_length(const uint16_t *units, size_t length, int *valid);
QWU_API int qwu_utf16_casefold(const uint16_t *units, size_t length, uint16_t *out, size_t capacity, size_t *out_count);




/*
 * NFKC_Casefold mapping of one scalar from Unicode 18.0.0
 * DerivedNormalizationProps.txt (NFKC_CF): writes the mapped sequence into
 * out (which must have room for 18 scalars; the longest mapping has 18
 * output scalars, U+FDFA) and returns its length 0..18. A length of 0 means
 * the scalar is removed by the mapping (4,174 default-ignorable-like
 * scalars, e.g. U+00AD, U+034F, U+200D). Scalars not listed in NFKC_CF are
 * written unchanged with return length 1 (e.g. U+AC00, U+0300, U+110000).
 * Returns 0 without writing when out is NULL. 10,671 scalars are listed
 * (5,188 map to 1 scalar, 787 to 2, 450 to 3, 53 to 4, 15 to 5, 2 to 6,
 * 1 to 8 and 1 to 18; 4,174 map to empty). The mapping is applied directly
 * to each scalar (it is already fully folded and normalized); it is not
 * recursive and does not normalize the surrounding text. Examples:
 * U+0041 -> U+0061; U+00DF -> U+0073 U+0073; U+0130 -> U+0069 U+0307;
 * U+FB01 -> U+0066 U+0069; U+00A0 -> U+0020; U+00C0 -> U+00E0; U+2460 ->
 * U+0031; U+212A -> U+006B; U+00AD/U+034F/U+200D -> empty; U+FDFA -> 18
 * Arabic scalars. This is a per-scalar mapping, not whole-string
 * NFKC_Casefold and not caseless matching.
 */
QWU_API size_t qwu_nfkc_casefold_scalar(uint32_t scalar, uint32_t out[18]);
/*
 * String-level NFKC_Casefold (default, non-Turkic): map every scalar through
 * qwu_nfkc_casefold_scalar (0..18 scalars each; 4,174 scalars map to
 * nothing), then canonical-order the mapped sequence and compose it in
 * place with the same canonical composition as qwu_nfc_normalize (961
 * primary pairs + Hangul arithmetic), i.e. NFC of the mapped concatenation.
 * Because the result can be empty for non-empty input, success is reported
 * by the return value and the length through out_count: returns 1 on
 * success and writes the final length (0..capacity) to *out_count; returns
 * 0 on failure and sets *out_count to 0 without writing: out_count == NULL,
 * scalars == NULL or out == NULL when count > 0, or capacity smaller than
 * the mapped length BEFORE composition (two passes: capacity is checked
 * against that intermediate length, e.g. 0041 0300 maps to 2 scalars and
 * composes to 1, so capacity 1 fails and capacity 2 succeeds with 1).
 * count == 0 returns 1 with *out_count == 0 (scalars/out may be NULL).
 * Examples: 0041 0300 -> 00E0; 0041 00DF 0130 -> 0061 0073 0073 0069 0307
 * (5); 0061 0301 0300 -> 00E1 0300; 0041 030A 0323 -> 1EA1 030A;
 * 00C5 0301 -> 01FB; 212B -> 00E5; AC00 -> AC00; FDFA -> 18 scalars;
 * 00AD -> empty (length 0). No allocation; no locale; UTF-32 scalars only,
 * values not validated. NFKC_Casefold only; no caseless matching, no
 * Turkic (T) mappings, no case mapping converters.
 */
QWU_API int qwu_nfkc_casefold(const uint32_t *scalars, size_t count, uint32_t *out, size_t capacity, size_t *out_count);
/*
 * Capacity helper for qwu_nfkc_casefold: returns the mapped length BEFORE
 * composition, i.e. the sum of the 0..18 scalars that qwu_nfkc_casefold_scalar
 * produces for each input scalar, or 0 when scalars == NULL or count == 0.
 * This is exactly the capacity qwu_nfkc_casefold checks (its capacity must
 * cover the intermediate mapped sequence, which can be longer than the final
 * composed output). Note that 0 is also returned for non-empty input whose
 * scalars all map to nothing (e.g. 00AD); in that case pass the returned 0 as
 * capacity with a non-NULL out pointer to get success with out_count 0.
 * No allocation, no locale. Examples: 0041 0300 -> 2 (mapping 0061 0300,
 * final composed output 1); 0041 00DF 0130 -> 5; FDFA -> 18; AC00 -> 1;
 * 00AD -> 0; empty/NULL -> 0.
 */
QWU_API size_t qwu_nfkc_casefold_length(const uint32_t *scalars, size_t count);

/*
 * Simple case folding of one scalar (default, non-Turkic): uses the 1533
 * one-to-one mappings with status C or S from Unicode 18.0.0 CaseFolding.txt
 * (T and F-only entries are ignored). Always returns exactly one scalar:
 * the mapped scalar if listed, otherwise the input scalar unchanged. No
 * buffers, no allocation, no locale. Examples: U+0041 -> U+0061;
 * U+1E9E -> U+00DF; U+1F88 -> U+1F80; U+0345 -> U+03B9; U+212A -> U+006B;
 * U+03C2 -> U+03C3; U+00DF -> U+00DF (only a full F mapping exists);
 * U+0130 -> U+0130; U+FB01 -> U+FB01; U+110000 -> U+110000. Simple folding
 * is not string case folding, not full case folding, not case mapping
 * (lower/upper/title), not normalization and not caseless matching. Full
 * folding is available through qwu_casefold_scalar / qwu_casefold.
 */
QWU_API uint32_t qwu_simple_casefold_scalar(uint32_t scalar);
/*
 * String-level simple case folding: map each input scalar through
 * qwu_simple_casefold_scalar (always one scalar) into out. The output length
 * equals count. Returns count on success, or 0 without writing when count
 * == 0, scalars == NULL, out == NULL or capacity < count. No allocation,
 * no locale; UTF-32 scalars only, values not validated. Examples:
 * 0041 00DF 1E9E 0130 FB01 0345 212A -> 0061 00DF 00DF 0130 FB01 03B9 006B.
 * Simple folding only: not full/string case folding, not case mapping, not
 * normalization and not caseless matching.
 */
QWU_API size_t qwu_simple_casefold(const uint32_t *scalars, size_t count, uint32_t *out, size_t capacity);
/* Simple (single-scalar) case mapping modes for qwu_case_map_scalar. */
typedef enum QwuCaseMapping {
    QWU_CASE_LOWER = 0,
    QWU_CASE_UPPER = 1,
    QWU_CASE_TITLE = 2
} QwuCaseMapping;

/*
 * Simple (single-scalar) case mapping from UnicodeData.txt fields 13/12/14
 * (lowercase/uppercase/titlecase; 3029 scalars where at least one mode
 * differs; lower differs for 1508, upper for 1525, title for 1479). Always
 * returns one scalar: the simple mapping for the requested mode, or the
 * input scalar unchanged when that mode has no mapping (or an unknown mode
 * value / unlisted scalar is given). No buffers, no allocation, no locale.
 * Simple mappings only: full/context-dependent mappings from
 * SpecialCasing.txt are NOT applied (e.g. U+00DF -> U+00DF, not "SS";
 * U+0130 -> U+0069, not "0069 0307"; U+FB01 unchanged). Examples:
 * U+0041: lower U+0061, upper/title U+0041; U+0061: lower U+0061, upper/
 * title U+0041; U+01C5: lower U+01C6, upper U+01C4, title U+01C5;
 * U+1E9E lower U+00DF; U+212A lower U+006B; U+1F88 lower U+1F80; U+03A3
 * lower U+03C3; U+03C2 upper U+03A3; U+AC00 and U+110000 unchanged.
 */
QWU_API uint32_t qwu_case_map_scalar(uint32_t scalar, QwuCaseMapping mapping);
/*
 * String-level simple case mapping: map each input scalar through
 * qwu_case_map_scalar for the requested mode (QWU_CASE_LOWER, UPPER or
 * TITLE; always one scalar, output length equals count). Returns count on
 * success, or 0 without writing when count == 0, scalars == NULL, out ==
 * NULL or capacity < count. No allocation, no locale; UTF-32 scalars only,
 * values not validated. Simple mappings only - full/context-dependent
 * SpecialCasing.txt mappings are NOT applied (U+00DF upper stays U+00DF,
 * U+0130 lower becomes U+0069, U+FB01 unchanged). Example for LOWER:
 * 0041 0061 01C5 00DF 1E9E 212A 0130 -> 0061 0061 01C6 00DF 00DF 006B 0069;
 * for UPPER: -> 0041 0041 01C4 00DF 1E9E 212A 0130; for TITLE: ->
 * 0041 0041 01C5 00DF 1E9E 212A 0130. Not normalization and not caseless
 * matching.
 */
QWU_API size_t qwu_case_map(const uint32_t *scalars, size_t count, uint32_t *out, size_t capacity, QwuCaseMapping mapping);

/*
 * UTF-8 simple case mapping on encoded input: applies qwu_case_map_scalar
 * with QWU_CASE_LOWER / QWU_CASE_UPPER / QWU_CASE_TITLE (simple single-scalar
 * mappings; no special casing, no normalization, no locale) directly to
 * valid UTF-8, sizing/producing UTF-8 output without a UTF-32 buffer or
 * allocation. qwu_utf8_case_map_length(bytes, length, mapping, &valid)
 * returns the output byte count (0 for empty input); *valid is 1 on success
 * and 0 (return 0) for an invalid mapping value, malformed UTF-8 or NULL
 * bytes with length > 0. qwu_utf8_case_map(bytes, length, mapping, out,
 * capacity, &out_count) returns 1 on success and sets *out_count to the
 * bytes written; returns 0 with *out_count = 0 without writing for invalid
 * mapping, NULL out_count, malformed input or insufficient capacity/NULL
 * out. length == 0 returns 1 with *out_count == 0. Two passes.
 * Example: "caf?" UPPER -> "CAF?" (C3 89); lower leaves it unchanged.
 */
QWU_API size_t qwu_utf8_case_map_length(const uint8_t *bytes, size_t length, QwuCaseMapping mapping, int *valid);
QWU_API int qwu_utf8_case_map(const uint8_t *bytes, size_t length, QwuCaseMapping mapping, uint8_t *out, size_t capacity, size_t *out_count);
/*
 * UTF-16 counterpart of qwu_utf8_case_map: apply qwu_case_map_scalar with
 * QWU_CASE_LOWER / QWU_CASE_UPPER / QWU_CASE_TITLE (simple single-scalar
 * mappings; no special casing, no normalization, no locale) directly to
 * valid UTF-16 code units, writing UTF-16 units; no UTF-32 buffer and no
 * allocation. qwu_utf16_case_map_length(units, length, mapping, &valid)
 * returns the output unit count and *valid = 1, or 0 with *valid = 0 for an
 * invalid mapping value, malformed UTF-16 (lone surrogates/truncated pairs)
 * or NULL units with length > 0 (0 is also the empty result).
 * qwu_utf16_case_map(units, length, mapping, out, capacity, &out_count)
 * returns 1 and sets *out_count to units written; returns 0 with *out_count
 * = 0 without writing for invalid mapping, NULL out_count, malformed input,
 * or capacity/NULL out too small; length == 0 returns 1 with *out_count == 0.
 * Two passes. Example: "caf?" UPPER -> 0043 0041 0046 00C9; U+10400
 * (D801 DC00) LOWER -> U+10428 (D801 DC28).
 */
QWU_API size_t qwu_utf16_case_map_length(const uint16_t *units, size_t length, QwuCaseMapping mapping, int *valid);
QWU_API int qwu_utf16_case_map(const uint16_t *units, size_t length, QwuCaseMapping mapping, uint16_t *out, size_t capacity, size_t *out_count);
/*
 * UTF-8 simple (single-scalar) case folding on encoded input: maps each
 * scalar through qwu_simple_casefold_scalar directly on valid UTF-8 and
 * writes UTF-8; no UTF-32 buffer, no allocation/locale. Unlike
 * qwu_utf8_casefold (full folding), simple folding is one scalar to one
 * scalar (e.g. U+1E9E ? -> U+00DF ?, so the UTF-8 length may shrink 3 -> 2;
 * ? itself stays ?; U+03C2 ? -> U+03C3 ?). qwu_utf8_simple_casefold_length
 * (bytes, length, &valid) returns the output byte count and *valid = 1, or
 * 0 with *valid = 0 for malformed UTF-8 or NULL bytes with length > 0 (0 is
 * also the empty result). qwu_utf8_simple_casefold(bytes, length, out,
 * capacity, &out_count) returns 1 and sets *out_count to bytes written; 0
 * with *out_count = 0 without writing for malformed input, NULL out_count,
 * or capacity/NULL out too small; length == 0 returns 1 with *out_count ==
 * 0. Two passes. Examples: "ABC" -> "abc"; E1 BA 9E (?) -> C3 9F (?);
 * F0 90 90 80 (U+10400) -> F0 90 90 A8 (U+10428). No normalization.
 */
QWU_API size_t qwu_utf8_simple_casefold_length(const uint8_t *bytes, size_t length, int *valid);
QWU_API int qwu_utf8_simple_casefold(const uint8_t *bytes, size_t length, uint8_t *out, size_t capacity, size_t *out_count);
/*
 * UTF-16 counterpart of qwu_utf8_simple_casefold: maps each scalar through
 * qwu_simple_casefold_scalar (simple single-scalar folding; one scalar to
 * one scalar ? ? U+1E9E folds to ? U+00DF, ? itself stays ?, ?/? ? ?, no
 * full folding ??ss, no normalization) directly on valid UTF-16 code units
 * and writes UTF-16 units; no UTF-32 buffer, no allocation/locale. Note that
 * simple folding never changes the UTF-16 unit count (a mapped scalar is
 * still at most a surrogate pair), so the output count equals the input
 * unit count; length helper and converter still validate input and follow
 * the same two-pass conventions as qwu_utf16_casefold:
 * qwu_utf16_simple_casefold_length(units, length, &valid) returns the unit
 * count and *valid = 1, or 0 with *valid = 0 for malformed UTF-16 (lone
 * surrogates/truncated pairs) or NULL units with length > 0 (0 is also the
 * empty result). qwu_utf16_simple_casefold(units, length, out, capacity,
 * &out_count) returns 1 and sets *out_count to units written; returns 0 with
 * *out_count = 0 without writing for malformed input, NULL out_count, or
 * capacity/NULL out too small; length == 0 returns 1 with *out_count == 0.
 * Examples: "ABC" -> "abc"; 1E9E -> 00DF; 03C2 -> 03C3; D801 DC00 (U+10400)
 * -> D801 DC28 (U+10428).
 */
QWU_API size_t qwu_utf16_simple_casefold_length(const uint16_t *units, size_t length, int *valid);
QWU_API int qwu_utf16_simple_casefold(const uint16_t *units, size_t length, uint16_t *out, size_t capacity, size_t *out_count);



/* UAX #14 Line_Break classes (Unicode 18.0.0 LineBreak.txt, 49 values). */
typedef enum QwuLineBreakClass {
    QWU_LB_AI = 0,
    QWU_LB_AK = 1,
    QWU_LB_AL = 2,
    QWU_LB_AP = 3,
    QWU_LB_AS = 4,
    QWU_LB_B2 = 5,
    QWU_LB_BA = 6,
    QWU_LB_BB = 7,
    QWU_LB_BK = 8,
    QWU_LB_CB = 9,
    QWU_LB_CJ = 10,
    QWU_LB_CL = 11,
    QWU_LB_CM = 12,
    QWU_LB_CP = 13,
    QWU_LB_CR = 14,
    QWU_LB_EB = 15,
    QWU_LB_EM = 16,
    QWU_LB_EX = 17,
    QWU_LB_GL = 18,
    QWU_LB_H2 = 19,
    QWU_LB_H3 = 20,
    QWU_LB_HH = 21,
    QWU_LB_HL = 22,
    QWU_LB_HY = 23,
    QWU_LB_ID = 24,
    QWU_LB_IN = 25,
    QWU_LB_IS = 26,
    QWU_LB_JL = 27,
    QWU_LB_JT = 28,
    QWU_LB_JV = 29,
    QWU_LB_LF = 30,
    QWU_LB_NL = 31,
    QWU_LB_NS = 32,
    QWU_LB_NU = 33,
    QWU_LB_OP = 34,
    QWU_LB_PO = 35,
    QWU_LB_PR = 36,
    QWU_LB_QU = 37,
    QWU_LB_RI = 38,
    QWU_LB_SA = 39,
    QWU_LB_SG = 40,
    QWU_LB_SP = 41,
    QWU_LB_SY = 42,
    QWU_LB_VF = 43,
    QWU_LB_VI = 44,
    QWU_LB_WJ = 45,
    QWU_LB_XX = 46,
    QWU_LB_ZW = 47,
    QWU_LB_ZWJ = 48,
} QwuLineBreakClass;

/*
 * UAX #14 Line_Break property of one scalar (Unicode 18.0.0 LineBreak.txt):
 * explicit ranges plus the file's defaults - unlisted scalars are XX, except
 * unassigned CJK ranges (3400..4DBF, 4E00..9FFF, F900..FAFF), unassigned
 * Plane 2/3 scalars (20000..2FFFD, 30000..3FFFD) and Plane 1 ranges
 * (1F000..1FAFF, 1FC00..1FFFD) which default to ID, and unassigned
 * 20A0..20CF which default to PR. Data: 2952 stored non-XX ranges, merged
 * from the explicit entries and defaults; a miss returns QWU_LB_XX.
 * Scalars above U+10FFFF return QWU_LB_XX. Counts over U+0000..U+10FFFF:
 * AI 717, AK 329, AL 27601, AP 6, AS 214, B2 3, BA 264, BB 56, BK 4, CB 1,
 * CJ 61, CL 96, CM 2549, CP 6, CR 1, EB 136, EM 5, EX 42, GL 41, H2 399,
 * H3 10773, HH 10, HL 75, HY 1, ID 173600, IN 6, IS 12, JL 125, JT 137,
 * JV 95, LF 1, NL 1, NS 37, NU 705, OP 96, PO 38, PR 67, QU 39, RI 26,
 * SA 757, SG 2048, SP 1, SY 1, VF 2, VI 7, WJ 2, XX 892917, ZW 1, ZWJ 1.
 * Examples: 0041 AL; 0020 SP; 000A LF; 000D CR; 000B BK; 0028 OP; 0029 CP;
 * 002D HY; 00A0 GL; 0300 CM; 200B ZW; 200D ZWJ; 1F1E6 RI; 1F600 ID;
 * 1100 JL; 4DB6 ID (default); 2A6E0 ID (default); 3FFFD ID (default);
 * 20CF PR (default); E0080 XX; 0378 XX. This is the property query only;
 * default UAX #14 rule evaluation is exposed by qwu_line_break_count and
 * qwu_line_break_offsets below.
 */
QWU_API QwuLineBreakClass qwu_line_break_class(uint32_t scalar);
/*
 * Default UAX #14 line breaking opportunities for a UTF-32 scalar sequence
 * (Unicode 18.0.0 LineBreak.txt and the default rules LB1-LB31).
 * qwu_line_break_count returns the number of allowed break positions after
 * scalars 1..count, including the always-allowed end-of-text position
 * (LB3); the start-of-text position is never a break (LB2). It returns 0 for
 * NULL scalars or count 0. `A` -> 1; `0028 0029` ("()") -> 1 (LB30); `0061
 * 0020 0062` ("a b") -> 2 (after SP via LB18 and at end); `000D 000A` -> 1
 * (CR x LF, then end); `200B 0061` -> 2 (break after ZW via LB8).
 *
 * qwu_line_break_offsets writes those scalar offsets in ascending order
 * (offsets[w-1] == count); with offsets == NULL or capacity smaller than
 * the needed count it writes nothing and returns the needed count (query
 * mode). NULL scalars or count 0 returns 0 and writes nothing.
 *
 * LB1 resolves AI/SG/XX to AL, SA to CM for General_Category Mn/Mc
 * (otherwise AL), and CJ to NS; LB9 attaches CM/ZWJ sequences and LB10
 * treats remaining CM/ZWJ as AL. Rules LB11-LB31 include Unicode 18 quote
 * (LB15a/LB15b/LB19/LB19a), Brahmic (LB28a), Hebrew hyphen (LB20a/LB21a),
 * number (LB25), Hangul, RI parity (LB30a) and emoji modifier (LB30b)
 * contexts. Unassigned Extended_Pictographic scalars in U+1F000..U+1FAFF
 * follow the official LineBreakTest XX_ExtPictUnassigned class (XX->AL);
 * unassigned scalars in U+1FC00..U+1FFFD keep the ID default. No allocation,
 * no locale, no dictionary or locale tailoring, hyphenation or line-width
 * measurement; scalars are not validated. This is the default UAX #14
 * opportunity set only. No heap scratch arrays are used: combining-mark
 * attachment is O(1) per boundary and RI parity is carried incrementally
 * while scanning, so long combining and regional-indicator runs are linear
 * (see the long-run checks in line_break_test). Other context look-around
 * may still revisit bounded prefixes of spaces/separators.
 */
QWU_API size_t qwu_line_break_count(const uint32_t *scalars, size_t count);
QWU_API size_t qwu_line_break_offsets(const uint32_t *scalars, size_t count, size_t *offsets, size_t capacity);
/*
 * Extended_Pictographic property from Unicode 18.0.0 emoji-data.txt
 * (ucd/emoji/emoji-data.txt): 1 for the 2,830 scalars in its 455 listed
 * ranges (merged to 156 stored ranges), 0 otherwise (0 for scalars above
 * U+10FFFF). Examples: U+00A9, U+1F468, U+1F600 -> 1; U+0041, U+0300,
 * U+1F3FB (skin tone is Emoji_Modifier, not Extended_Pictographic in this
 * file), U+110000 -> 0. Pure code-point property query; no segmentation.
 */
QWU_API int qwu_is_extended_pictographic(uint32_t scalar);

/*
 * UAX #29 extended grapheme cluster count of a UTF-32 scalar sequence:
 * returns the number of extended grapheme clusters (1..count) for non-empty
 * input, or 0 when scalars == NULL or count == 0. Implements GB1-GB13
 * except that the sot/eot-only rules are implicit: GB3 CR x LF; GB4/GB5
 * controls; GB6/7/8 Hangul L/V/T/LV/LVT; GB9 Extend/ZWJ; GB9a
 * SpacingMark; GB9b Prepend; GB9c Indic conjunct via InCB
 * (Linker Extend* x Consonant, i.e. p{InCB=Linker} p{InCB=Extend}* x
 * p{InCB=Consonant}, the Unicode 18.0.0 form of the rule);
 * GB11 Extended_Pictographic Extend* ZWJ x Extended_Pictographic;
 * GB12/13 Regional_Indicator pairing by parity; GB999 otherwise break.
 * Uses qwu_grapheme_cluster_break, qwu_indic_conjunct_break and
 * qwu_is_extended_pictographic. Examples: "a"+U+0301 -> 1 cluster;
 * CR LF -> 1; "a" LF "b" -> 3; U+1F468 ZWJ U+1F469 ZWJ U+1F467 ZWJ U+1F466
 * -> 1; two RI -> 1, three RI -> 2, four RI -> 2; U+0915 U+094D U+0937
 * -> 1 (GB9c); U+1100 U+1161 U+11A8 -> 1. No allocation, no locale;
 * scalar values are not validated. Not word/sentence segmentation and
 * not a break-position iterator: only the cluster count is returned.
 */
QWU_API size_t qwu_grapheme_cluster_count(const uint32_t *scalars, size_t count);
/*
 * Extended grapheme cluster count directly on encoded input, without an
 * intermediate UTF-32 buffer: qwu_grapheme_cluster_count_utf8 decodes UTF-8
 * bytes one scalar at a time; qwu_grapheme_cluster_count_utf16 decodes UTF-16
 * units (surrogate pairs give one scalar). Both feed the same streaming
 * state machine (wu_gc_init / wu_gc_step) as the UTF-32 entry point, so for
 * well-formed input they return the same cluster count as
 * qwu_grapheme_cluster_count over the decoded scalars (UAX #29 GB1-GB13,
 * GB9c, GB11, GB12/13). Return 0 for NULL or empty input and, by convention,
 * for malformed UTF-8/UTF-16 (invalid/truncated sequences; 0 is also the
 * empty result and is not an error code). Examples: UTF-8 "a" U+0301 "b"
 * (61 CC 81 62) -> 2 clusters; CRLF + "a" -> 2; three RI scalars -> 2;
 * U+1F468 ZWJ U+1F469 (F0 9F 91 A8 E2 80 8D F0 9F 91 A9) -> 1; Hangul
 * L V T -> 1. No allocation, no locale; scalar values are not validated by
 * the UTF-32 API, while the encoded APIs reject malformed bytes.
 */
QWU_API size_t qwu_grapheme_cluster_count_utf8(const uint8_t *bytes, size_t length);
QWU_API size_t qwu_grapheme_cluster_count_utf16(const uint16_t *units, size_t length);
/*
 * Grapheme-cluster boundary offsets directly on encoded input, using the
 * same streaming state machine as qwu_grapheme_cluster_count_utf8 / _utf16.
 * For valid non-empty input returns the number of boundaries = clusters + 1
 * (including offset 0 and the end offset); boundaries occur at byte offsets
 * (utf8) or UTF-16 code-unit offsets (utf16) of each cluster start and at
 * length. On return, if offsets != NULL and capacity >= boundary count, the
 * strictly increasing offsets[0..count-1] are written (offsets[0] == 0,
 * offsets[count-1] == length). If offsets is NULL or capacity is too small,
 * nothing is written and the required count is still returned (query mode).
 * NULL input, zero length or malformed UTF-8/UTF-16 returns 0 and writes
 * nothing (malformed input is not distinguished from empty). No allocation,
 * no locale. Example: UTF-8 "a" U+0301 "b" = 61 CC 81 62 (4 bytes) -> 4
 * boundaries {0, 1, 3, 4} (2 clusters); UTF-16 0061 0301 0062 -> {0, 1, 2, 3};
 * U+1F468 ZWJ U+1F469 UTF-8 (11 bytes) -> {0, 11} (1 cluster).
 */
QWU_API size_t qwu_grapheme_boundaries_utf8(const uint8_t *bytes, size_t length, size_t *offsets, size_t capacity);
QWU_API size_t qwu_grapheme_boundaries_utf16(const uint16_t *units, size_t length, size_t *offsets, size_t capacity);
/*
 * Grapheme-cluster boundary offsets on a UTF-32 scalar sequence (scalar
 * indices), using the same state machine as qwu_grapheme_cluster_count /
 * qwu_grapheme_boundaries_utf8 / _utf16. For valid non-empty input returns
 * the number of boundaries = clusters + 1 (including 0 and count). If
 * offsets != NULL and capacity >= count, writes the strictly increasing
 * scalar offsets offsets[0..count-1] (offsets[0] == 0, offsets[count-1] ==
 * count); with offsets == NULL or a too small capacity nothing is written
 * and the needed count is still returned (query mode). NULL scalars or
 * count 0 returns 0 and writes nothing. Scalars are not validated, matching
 * qwu_grapheme_cluster_count. No allocation, no locale. Example: 0061 0301
 * 0062 -> 3 boundaries {0, 2, 3} (2 clusters); RI RI RI -> 3 boundaries
 * {0, 2, 3} (2 clusters: pair + lone RI); 1F468 200D 1F469 -> 2
 * boundaries {0, 3} (1 cluster).
 */
QWU_API size_t qwu_grapheme_boundaries(const uint32_t *scalars, size_t count, size_t *offsets, size_t capacity);
/*
 * Grapheme-cluster index containing a scalar position: returns the 0-based
 * index of the extended grapheme cluster that contains the scalar at
 * scalars[scalar_index]. A scalar_index equal to count maps to the cluster
 * count (one past the last cluster, e.g. an end caret); scalars == NULL with
 * count > 0 or scalar_index > count is invalid: returns 0 with *valid = 0
 * (when valid != NULL). Otherwise *valid = 1. Empty input: index 0 returns
 * 0 with valid 1. Scalars are not validated (same as
 * qwu_grapheme_cluster_count). No allocation, no locale.
 * Example: 0061 0301 0062 (2 clusters) -> indices 0,1 map to cluster 0,
 * index 2 to cluster 1, index 3 to 2 (cluster count). RI RI RI (2 clusters)
 * -> 0,0,1,2. Use qwu_grapheme_boundaries for cluster boundary offsets.
 */
QWU_API size_t qwu_grapheme_cluster_index(const uint32_t *scalars, size_t count, size_t scalar_index, int *valid);
/*
 * Encoded-input version of qwu_grapheme_cluster_index: returns the 0-based
 * index of the extended grapheme cluster containing the byte offset
 * (UTF-8) / UTF-16 code-unit offset. Offsets in the middle of a multibyte
 * sequence or surrogate pair map to the scalar's cluster. An offset equal
 * to length maps to the cluster count; larger offsets or malformed input
 * return 0 with *valid = 0; otherwise *valid = 1. Empty input: offset 0
 * returns 0 valid 1. NULL pointer with positive length is invalid. No
 * allocation, no locale. Example: UTF-8 "Caf?. A" (8 bytes, 7 clusters)
 * offsets 0..8 map to 0,1,2,3,3,4,5,6,7; UTF-16 0041 D83D DE00 0042
 * (4 units, 3 clusters) offsets 0..4 map to 0,1,1,2,3.
 */
QWU_API size_t qwu_utf8_grapheme_cluster_index(const uint8_t *bytes, size_t length, size_t byte_offset, int *valid);
QWU_API size_t qwu_utf16_grapheme_cluster_index(const uint16_t *units, size_t length, size_t unit_offset, int *valid);





/*
 * UAX #29 word boundary count of a UTF-32 scalar sequence: returns the
 * number of word segments (1..count for non-empty input; 0 for NULL or
 * count 0). Implements the default word boundary rules WB1-WB16:
 * WB3 CR x LF; WB3a/b Newline|CR|LF boundaries; WB3c ZWJ x ExtPict;
 * WB3d WSegSpace x WSegSpace; WB4 ignore Extend/Format/ZWJ (except after
 * sot/CR/LF/Newline) via previous/next significant-scalar helpers;
 * WB5 AHLetter x AHLetter; WB6/7 AHLetter x MidLetter|MidNumLetQ AHLetter
 * (with context); WB7a/b/c Hebrew_Letter quote rules; WB8-10 Numeric and
 * AHLetter joins; WB11/12 Numeric with MidNum|MidNumLetQ context; WB13
 * Katakana; WB13a/b ExtendNumLet; WB15/16 Regional_Indicator pairing by
 * parity; otherwise break (WB999). Uses qwu_word_break and
 * qwu_is_extended_pictographic. No allocation, no locale; only the segment
 * count is returned (no boundary-position iterator). Not grapheme/sentence
 * segmentation, and not a dictionary-based word breaker.
 * Examples: 0061 0062 -> 1; 0061 0020 0062 -> 3 (space is its own word);
 * 0061 0027 0062 -> 1
 * (WB6); 0033 002E 0032 -> 1; 05D0 0027 -> 1 (WB7a); RI RI -> 1,
 * RI RI RI -> 2; 0061 200D 1F468 -> 1 (WB3c+WB4).
 */
QWU_API size_t qwu_word_boundary_count(const uint32_t *scalars, size_t count);
/*
 * Word segment boundary offsets on a UTF-32 scalar sequence (scalar
 * indices), using the same UAX #29 default word-boundary rules WB1-WB16 as
 * qwu_word_boundary_count (the scan logic is shared: qwu_word_boundary_count
 * now returns wu_word_scan(...) - 1). For valid non-empty input returns the
 * number of boundaries = word segments + 1 (including 0 and count); if
 * offsets != NULL and capacity >= count, writes the strictly increasing
 * scalar offsets (offsets[0] == 0, offsets[count-1] == count); with offsets
 * == NULL or too small a capacity writes nothing and still returns the
 * needed count (query mode). NULL scalars or count 0 returns 0 and writes
 * nothing. Scalars are not validated. No allocation, no locale.
 * Examples: 0061 0020 0062 ("a b") -> 4 boundaries {0, 1, 2, 3} (3 word
 * segments: "a", space, "b"); 0061 0027 0062 ("a'b") -> 2 boundaries {0, 3}
 * (one segment); 0033 002E 0032 ("3.2") -> 2 boundaries {0, 3}; three RI
 * scalars -> 3 boundaries {0, 2, 3}. RI pairing stays linear-time (the
 * incremental parity state of the count scan is inside the shared helper).
 */
QWU_API size_t qwu_word_boundaries(const uint32_t *scalars, size_t count, size_t *offsets, size_t capacity);

/*
 * UAX #29 sentence boundary count of a UTF-32 scalar sequence: returns the
 * number of sentence segments (1..count for non-empty input; 0 for NULL or
 * count 0). Implements the default sentence boundary rules SB1-SB11:
 * SB3 CR x LF; SB4 ParaSep boundaries; SB5 ignores Extend/Format (except
 * after sot/ParaSep) via previous/next significant-scalar helpers;
 * SB6 ATerm x Numeric; SB7 (Upper|Lower) ATerm x Upper; SB8 ATerm Close*
 * Sp* x (not in OLetter|Upper|Lower|ParaSep|SATerm)* Lower; SB8a SATerm
 * Close* Sp* x (SContinue|SATerm); SB9 SATerm Close* x (Close|Sp|ParaSep);
 * SB10 SATerm Close* Sp* x (Sp|ParaSep); SB11 SATerm Close* Sp* ParaSep?
 * breaks; otherwise no break (SB998). Uses qwu_sentence_break. No
 * allocation, no locale; only the segment count is returned (no
 * boundary-position iterator). Not grapheme/word segmentation and not a
 * statistical sentence splitter.
 * Examples: 0041 002E 0020 0042 -> 2 ("A. B"); 0041 002E 0042 -> 1
 * (SB7 Upper ATerm Upper); 0041 002E 0031 -> 1 (SB6); "a.b" -> 1;
 * "Hello. World" -> 2; "hello world" -> 1; 0041 000D 000A 0042 -> 2.
 */
QWU_API size_t qwu_sentence_boundary_count(const uint32_t *scalars, size_t count);
/*
 * Sentence-segment boundary offsets on a UTF-32 scalar sequence (scalar
 * indices), using the same default UAX #29 sentence rules SB1-SB11 as
 * qwu_sentence_boundary_count (the scan logic is shared internally: the
 * count function now returns wu_sentence_scan(...) - 1). For valid non-empty
 * input returns boundaries = sentence segments + 1 (including 0 and count);
 * if offsets != NULL and capacity >= count, writes the strictly increasing
 * scalar offsets (offsets[0] == 0, offsets[count-1] == count); with offsets
 * == NULL or too small a capacity writes nothing and still returns the
 * needed count (query mode). NULL scalars or count 0 returns 0 and writes
 * nothing. Scalars are not validated. No allocation, no locale.
 * Examples: 0041 002E 0020 0042 ("A. B") -> 3 boundaries {0, 3, 4}
 * (2 sentence segments, break before B); 0041 002E 0031 ("A.1") -> 2
 * boundaries {0, 3}; "Hello. World" -> 3 boundaries {0, 7, 12};
 * 0041 000D 000A 0042 ("A\r\nB") -> 3 boundaries {0, 3, 4} (CRLF stays
 * together; boundary after the paragraph separator).
 */
QWU_API size_t qwu_sentence_boundaries(const uint32_t *scalars, size_t count, size_t *offsets, size_t capacity);
/*
 * Segment-index queries for the UAX #29 default word and sentence rules:
 * return the 0-based word/sentence segment containing scalars[scalar_index]
 * (same rules as qwu_word_boundary_count / qwu_word_boundaries and
 * qwu_sentence_boundary_count / qwu_sentence_boundaries; the scans are
 * shared internally). scalar_index == count maps to the segment count;
 * NULL scalars with count > 0 or scalar_index > count is invalid (returns 0
 * and sets *valid = 0 when valid != NULL); otherwise *valid = 1. Empty
 * input: index 0 returns 0 with valid 1. Scalars are not validated. No
 * allocation, no locale. Examples: 0061 0020 0062 ("a b") word indices
 * 0..3 -> 0,1,2,3; 0061 0027 0062 ("a'b") -> 0,0,0,1; RI RI RI -> 0,0,1,2;
 * 0041 002E 0020 0042 ("A. B") sentence indices 0..4 -> 0,0,0,1,2;
 * 0041 002E 0031 ("A.1") -> 0,0,0,1.
 */
QWU_API size_t qwu_word_segment_index(const uint32_t *scalars, size_t count, size_t scalar_index, int *valid);
QWU_API size_t qwu_sentence_segment_index(const uint32_t *scalars, size_t count, size_t scalar_index, int *valid);

/*
 * Encoding validity checks: return 1 when the whole input is well-formed
 * UTF-8 / UTF-16, else 0. Zero length is valid (pointer may be NULL); a NULL
 * pointer with positive length is invalid. UTF-8 rules are those of
 * qwu_utf8_decode_scalar (rejects invalid lead/continuation bytes, truncated
 * or overlong sequences, surrogates, values above U+10FFFF). UTF-16 rules are
 * those of qwu_utf16_decode_scalar (rejects lone low surrogates, high
 * surrogates not followed by a low surrogate, truncated high surrogates).
 * No decoding output, no allocation, no locale. Examples: UTF-8 "AB", C3 80,
 * F0 9F 98 80 valid; C0 AF, 80, C2, 41 E2 82, ED A0 80, F4 90 80 80 invalid.
 * UTF-16 0041, 00A9, D83D DE00 valid; D800, DC00, D800 0041, D83D 0042
 * invalid.
 */
QWU_API int qwu_is_valid_utf8(const uint8_t *bytes, size_t length);
QWU_API int qwu_is_valid_utf16(const uint16_t *units, size_t length);
/*
 * Count the scalar values in a UTF-8 byte sequence / UTF-16 unit sequence
 * (without producing them): returns the number of decoded scalars on success
 * and, when valid != NULL, sets *valid = 1. On malformed input (same rules
 * as qwu_is_valid_utf8 / qwu_is_valid_utf16) returns 0 and sets *valid = 0
 * (if valid != NULL); an empty input (length 0, pointer may be NULL) is
 * valid and returns 0. A NULL pointer with length > 0 is invalid. valid may
 * be NULL when only the count is needed (0 then signals either invalid or
 * empty; use qwu_is_valid_* to distinguish). No allocation, no locale.
 * Examples: UTF-8 "AB" -> 2; C3 80 -> 1; F0 9F 98 80 -> 1; 41 C2 A9 E2 82 AC
 * F0 9F 98 80 (10 bytes) -> 4; invalid C0 AF / 80 / trailing partial -> 0
 * with valid = 0. UTF-16 0041 -> 1; D83D DE00 -> 1; 0041 D83D DE00 -> 2;
 * lone D800 or D800 0041 -> 0 with valid = 0. Useful for sizing buffers for
 * qwu_utf8_to_utf32 / qwu_utf16_to_utf32 before converting without
 * allocation.
 */
QWU_API size_t qwu_utf8_scalar_count(const uint8_t *bytes, size_t length, int *valid);
QWU_API size_t qwu_utf16_scalar_count(const uint16_t *units, size_t length, int *valid);
/*
 * Output-size helpers for qwu_utf32_to_utf8 / qwu_utf32_to_utf16: return
 * how many UTF-8 bytes / UTF-16 code units those converters would emit for
 * the scalar sequence, and set *valid = 1 when valid != NULL. A scalar is
 * invalid when it is a surrogate (D800..DFFF) or above 10FFFF (same rules
 * as qwu_utf8_encode_scalar / qwu_utf16_encode_scalar and the converters);
 * on any invalid scalar the functions return 0 and set *valid = 0. Empty
 * input (count 0, pointer may be NULL) is valid and returns 0. A NULL
 * scalars pointer with count > 0 is invalid. valid may be NULL when only
 * the size is needed. No allocation, no locale. Examples: 0041 0042 -> 2
 * UTF-8 bytes / 2 UTF-16 units; 00C0 -> 2 / 1; 20AC -> 3 / 1; 1F600 -> 4 /
 * 2; D800 or 110000 -> 0 with valid = 0. Callers can pass the returned
 * size as capacity to the converters without guessing or allocating.
 */
QWU_API size_t qwu_utf32_to_utf8_length(const uint32_t *scalars, size_t count, int *valid);
QWU_API size_t qwu_utf32_to_utf16_length(const uint32_t *scalars, size_t count, int *valid);
/*
 * Output-size helpers for the direct UTF-8 <-> UTF-16 converters:
 * qwu_utf8_to_utf16_length returns how many UTF-16 code units
 * qwu_utf8_to_utf16 would emit for the input bytes; qwu_utf16_to_utf8_length
 * returns how many UTF-8 bytes qwu_utf16_to_utf8 would emit for the input
 * units. On valid input the count is returned and *valid is set to 1 (if
 * valid != NULL); on malformed input (same rules as qwu_utf8_decode_scalar /
 * qwu_utf16_decode_scalar) 0 is returned and *valid is set to 0. Zero length
 * is valid and returns 0 (pointer may be NULL); NULL pointer with positive
 * length is invalid; valid may be NULL when only the size is needed. No
 * allocation, no locale. Examples: UTF-8 "AB" -> 2 UTF-16 units; C3 80 ->
 * 1; F0 9F 98 80 -> 2; C0 AF / 80 / 41 E2 82 -> 0 valid 0. UTF-16 0041 ->
 * 1 UTF-8 byte; 00C0 -> 2; 20AC -> 3; D83D DE00 -> 4; D800 / D83D 0041 ->
 * 0 valid 0. Use the returned size as capacity for the converter.
 */
QWU_API size_t qwu_utf8_to_utf16_length(const uint8_t *bytes, size_t length, int *valid);
QWU_API size_t qwu_utf16_to_utf8_length(const uint16_t *units, size_t length, int *valid);
/*
 * Map a scalar index to its byte offset (UTF-8) or code-unit offset (UTF-16)
 * in an encoded string: qwu_utf8_scalar_offset returns the offset of the
 * scalar at 0-based index scalar_index; index == scalar count returns
 * length. The whole input is validated (same rules as qwu_is_valid_utf8 /
 * qwu_is_valid_utf16): on malformed input or scalar_index > scalar count,
 * 0 is returned and *valid is set to 0 (if valid != NULL); otherwise *valid
 * is set to 1. Empty input: index 0 returns 0 with valid 1; any other index
 * is out of range (valid 0, returns 0). A NULL pointer with positive length
 * is invalid. valid may be NULL. No allocation, no locale. Examples: UTF-8
 * "Caf?. A" (8 bytes, 7 scalars: C a f ? . space A) offsets 0..7 are 0,1,2,
 * 3,5,6,7,8; UTF-16 0041 D83D DE00 0042 (4 units, 3 scalars) offsets 0..3
 * are 0,1,3,4. Useful for mapping a UTF-32 caret/boundary index back to an
 * encoded string offset for slicing or editing.
 */
QWU_API size_t qwu_utf8_scalar_offset(const uint8_t *bytes, size_t length, size_t scalar_index, int *valid);
QWU_API size_t qwu_utf16_scalar_offset(const uint16_t *units, size_t length, size_t scalar_index, int *valid);
/*
 * Map an encoded offset to the scalar that contains it: qwu_utf8_scalar_index_at_offset
 * returns the 0-based index of the scalar whose UTF-8 byte range contains
 * byte_offset (bytes in the middle of a multibyte scalar map to that
 * scalar); UTF-16 unit offsets in the middle of a surrogate pair map to the
 * scalar represented by that pair. An offset equal to length maps to the
 * scalar count (one past the end); offsets greater than length are invalid.
 * The whole input is validated: on malformed input or out-of-range offset 0
 * is returned with *valid = 0 (when valid != NULL), otherwise *valid = 1.
 * Empty input: offset 0 returns 0 with valid 1. A NULL pointer with positive
 * length is invalid; valid may be NULL. No allocation, no locale. Examples:
 * UTF-8 "Caf?. A" (8 bytes, 7 scalars: C a f ? . space A) offsets 0..8 map
 * to 0,1,2,3,3,4,5,6,7; UTF-16 0041 D83D DE00 0042 (4 units, 3 scalars)
 * unit offsets 0..4 map to 0,1,1,2,3. This is the reverse-direction lookup
 * for qwu_utf8_scalar_offset / qwu_utf16_scalar_offset when only an encoded
 * caret or boundary offset is known.
 */
QWU_API size_t qwu_utf8_scalar_index_at_offset(const uint8_t *bytes, size_t length, size_t byte_offset, int *valid);
QWU_API size_t qwu_utf16_scalar_index_at_offset(const uint16_t *units, size_t length, size_t unit_offset, int *valid);
/*
 * Random access by scalar index on encoded input: qwu_utf8_scalar_at and
 * qwu_utf16_scalar_at decode and return the scalar at 0-based
 * scalar_index (UTF-16 surrogate pairs yield one scalar). Return 1 on
 * success and write the scalar to *scalar when scalar != NULL. Return 0 when
 * scalar_index is out of range, the input is malformed anywhere (same rules
 * as the scalar decoders / qwu_is_valid_*), or a NULL pointer is paired with
 * positive length; on failure *scalar is left untouched. Empty input always
 * returns 0 (no scalar at any index). No allocation, no locale. Examples:
 * UTF-8 "Caf?. A" indices 0..6 are 0043,0061,0066,00E9,002E,0020,0041;
 * index 7 returns 0. UTF-16 0041 D83D DE00 0042 indices 0..2 are 0041,
 * 1F600, 0042; index 3 returns 0.
 */
QWU_API int qwu_utf8_scalar_at(const uint8_t *bytes, size_t length, size_t scalar_index, uint32_t *scalar);
QWU_API int qwu_utf16_scalar_at(const uint16_t *units, size_t length, size_t scalar_index, uint32_t *scalar);
/*
 * Unicode digit values (UnicodeData.txt fields 6 and 7, Unicode 18.0.0):
 * qwu_decimal_digit_value returns the decimal digit value 0..9 for scalars
 * with a decimal digit value (general category Nd), else -1;
 * qwu_digit_value returns the digit value 0..9 for all scalars that have
 * one (Nd plus e.g. superscript/subscript digits and circled digits), else
 * -1. Surrogates and values above 10FFFF return -1. No allocation, no
 * locale, no numeric-value (fractions/large values) support here.
 * Examples: '0'..'9' (0030..0039) -> 0..9 for both; Arabic-Indic 0660..0669,
 * Devanagari 0966..096F, fullwidth FF10..FF19 -> 0..9 for both; 00B2 SUPERSCRIPT
 * TWO -> decimal -1, digit 2; 00B3 -> -1/3; 00B9 -> -1/1; 2460 CIRCLED DIGIT
 * ONE -> -1/1; 2468 -> -1/9; 2469 CIRCLED NUMBER TEN -> -1/-1; 2070
 * SUPERSCRIPT ZERO -> -1/0; 2080 SUBSCRIPT ZERO -> -1/0; 2167 ROMAN NUMERAL
 * EIGHT -> -1/-1; 'A' -> -1/-1.
 */
QWU_API int qwu_decimal_digit_value(uint32_t scalar);
QWU_API int qwu_digit_value(uint32_t scalar);
/*
 * qwu_hex_digit_value returns the value 0..15 of a scalar with the
 * Hex_Digit property (the same 6 ranges as qwu_is_hex_digit: ASCII 0-9,
 * A-F, a-f and fullwidth FF10-FF19, FF21-FF26, FF41-FF46; 44 scalars in
 * Unicode 18.0.0 PropList), and -1 for any other scalar. It combines the
 * decimal digit value and the letter offsets; ASCII_Hex_Digit is its ASCII
 * subset. Values: '0'..'9' -> 0..9; 'A'..'F' and 'a'..'f' -> 10..15;
 * FF10..FF19 -> 0..9; FF21..FF26 and FF41..FF46 -> 10..15. Other digits
 * (e.g. Arabic-Indic 0660, mathematical bold digit 1D7CE) are not Hex_Digit
 * in PropList and return -1. No allocation, no locale.
 */
QWU_API int qwu_hex_digit_value(uint32_t scalar);
/*
 * qwu_ascii_hex_digit_value returns 0..15 for scalars with the
 * ASCII_Hex_Digit property (exactly the scalars for which
 * qwu_is_ascii_hex_digit is true: ASCII '0'..'9' -> 0..9, 'A'..'F' ->
 * 10..15, 'a'..'f' -> 10..15; 22 scalars in 3 ranges) and -1 for every
 * other scalar (including fullwidth hex digits FF10..FF19/FF21..FF26/
 * FF41..FF46, for which qwu_hex_digit_value returns 0..15 but this returns
 * -1). No allocation, no locale.
 */
QWU_API int qwu_ascii_hex_digit_value(uint32_t scalar);

/*
 * Exact Unicode numeric value (UnicodeData.txt field 8, Unicode 18.0.0) for
 * a scalar. Returns 1 and, if out != NULL, fills *out with the canonical
 * rational value numerator/denominator (denominator >= 1, gcd(|numerator|,
 * denominator) == 1) when the scalar has Numeric_Value, else returns 0 and
 * leaves *out untouched. Integer values (e.g. 0..9 for '0'..'9', 8 for
 * ROMAN NUMERAL EIGHT 2167, 10 for CIRCLED NUMBER TEN 2469, 22 for 3252,
 * 1000 for 1085E, 1000000000000 for 16B61) have denominator 1. Fractions are
 * exact rationals: 00BC -> 1/4, 00BD -> 1/2, 00BE -> 3/4, 2153 -> 1/3,
 * 2154 -> 2/3, 09F4 -> 1/16, 09F5 -> 1/8, 0F33 -> -1/2. Scalars without
 * Numeric_Value (e.g. 'A', 4E00, 2F800, surrogates, > 10FFFF) return 0.
 * Canonicalized from field 8 (gcd reduced, positive denominator).
 * No allocation, no locale, no floating point (exact int64 numerator).
 */
typedef struct QwuNumericValue {
    int64_t numerator;
    uint32_t denominator;
} QwuNumericValue;
QWU_API int qwu_numeric_value(uint32_t scalar, QwuNumericValue *out);
/*
 * Convenience wrapper for callers that want a double: converts the exact
 * rational QwuNumericValue of qwu_numeric_value to
 * (double)numerator / (double)denominator (IEEE-754 round-to-nearest, so
 * values such as 1/3 are approximate on purpose). Returns 1 and, when out
 * != NULL, stores the double when the scalar has Numeric_Value; returns 0
 * and leaves *out untouched otherwise (out may be NULL to query presence).
 * No allocation, no locale. Examples: '9' -> 9.0; 00BD -> 0.5; 00BC -> 0.25;
 * 2153 -> 1.0/3.0; 0F33 -> -0.5; 2167 -> 8.0; 2469 -> 10.0; 3252 -> 22.0;
 * 1085E -> 1000.0; 16B61 -> 1000000000000.0. Use qwu_numeric_value for
 * exact rational values; 'A' and other scalars without Numeric_Value return
 * 0.
 */
QWU_API int qwu_numeric_value_double(uint32_t scalar, double *out);
/*
 * qwu_is_numeric returns 1 when scalar has a Numeric_Value (equivalently
 * qwu_numeric_value(scalar, NULL) succeeds: 2,263 scalars in Unicode
 * 18.0.0), and 0 otherwise. It is the predicate counterpart of
 * qwu_numeric_value / qwu_numeric_value_double: decimal digits, digit
 * characters, super/subscripts, numeric fractions and Chinese numerals all
 * count (see the numeric tables for the exact set). No allocation, no locale.
 * Examples: '9' -> 1; 00BD -> 1; 00B2 -> 1; 2153 -> 1; 0F33 -> 1; 16B61 -> 1;
 * 'A' -> 0; 4E00 -> 0; 2F800 -> 0; D800 -> 0; 110000 -> 0.
 */
QWU_API int qwu_is_numeric(uint32_t scalar);













/* UAX #24 Script property values (Unicode 18.0.0 Scripts.txt): 177 scripts
 * plus QWU_SC_UNKNOWN = 0 (default for unlisted scalars). ABI 1 numbering. */
typedef enum QwuScript {
    QWU_SC_UNKNOWN = 0,
    QWU_SC_ADLAM = 1,
    QWU_SC_AHOM = 2,
    QWU_SC_ANATOLIAN_HIEROGLYPHS = 3,
    QWU_SC_ARABIC = 4,
    QWU_SC_ARMENIAN = 5,
    QWU_SC_AVESTAN = 6,
    QWU_SC_BALINESE = 7,
    QWU_SC_BAMUM = 8,
    QWU_SC_BASSA_VAH = 9,
    QWU_SC_BATAK = 10,
    QWU_SC_BENGALI = 11,
    QWU_SC_BERIA_ERFE = 12,
    QWU_SC_BHAIKSUKI = 13,
    QWU_SC_BOPOMOFO = 14,
    QWU_SC_BRAHMI = 15,
    QWU_SC_BRAILLE = 16,
    QWU_SC_BUGINESE = 17,
    QWU_SC_BUHID = 18,
    QWU_SC_CANADIAN_ABORIGINAL = 19,
    QWU_SC_CARIAN = 20,
    QWU_SC_CAUCASIAN_ALBANIAN = 21,
    QWU_SC_CHAKMA = 22,
    QWU_SC_CHAM = 23,
    QWU_SC_CHEROKEE = 24,
    QWU_SC_CHORASMIAN = 25,
    QWU_SC_COMMON = 26,
    QWU_SC_COPTIC = 27,
    QWU_SC_CUNEIFORM = 28,
    QWU_SC_CYPRIOT = 29,
    QWU_SC_CYPRO_MINOAN = 30,
    QWU_SC_CYRILLIC = 31,
    QWU_SC_DESERET = 32,
    QWU_SC_DEVANAGARI = 33,
    QWU_SC_DIVES_AKURU = 34,
    QWU_SC_DOGRA = 35,
    QWU_SC_DUPLOYAN = 36,
    QWU_SC_EGYPTIAN_HIEROGLYPHS = 37,
    QWU_SC_ELBASAN = 38,
    QWU_SC_ELYMAIC = 39,
    QWU_SC_ETHIOPIC = 40,
    QWU_SC_GARAY = 41,
    QWU_SC_GEORGIAN = 42,
    QWU_SC_GLAGOLITIC = 43,
    QWU_SC_GOTHIC = 44,
    QWU_SC_GRANTHA = 45,
    QWU_SC_GREEK = 46,
    QWU_SC_GUJARATI = 47,
    QWU_SC_GUNJALA_GONDI = 48,
    QWU_SC_GURMUKHI = 49,
    QWU_SC_GURUNG_KHEMA = 50,
    QWU_SC_HAN = 51,
    QWU_SC_HANGUL = 52,
    QWU_SC_HANIFI_ROHINGYA = 53,
    QWU_SC_HANUNOO = 54,
    QWU_SC_HATRAN = 55,
    QWU_SC_HEBREW = 56,
    QWU_SC_HIRAGANA = 57,
    QWU_SC_IMPERIAL_ARAMAIC = 58,
    QWU_SC_INHERITED = 59,
    QWU_SC_INSCRIPTIONAL_PAHLAVI = 60,
    QWU_SC_INSCRIPTIONAL_PARTHIAN = 61,
    QWU_SC_JAVANESE = 62,
    QWU_SC_JURCHEN = 63,
    QWU_SC_KAITHI = 64,
    QWU_SC_KANNADA = 65,
    QWU_SC_KATAKANA = 66,
    QWU_SC_KAWI = 67,
    QWU_SC_KAYAH_LI = 68,
    QWU_SC_KHAROSHTHI = 69,
    QWU_SC_KHITAN_SMALL_SCRIPT = 70,
    QWU_SC_KHMER = 71,
    QWU_SC_KHOJKI = 72,
    QWU_SC_KHUDAWADI = 73,
    QWU_SC_KIRAT_RAI = 74,
    QWU_SC_LAO = 75,
    QWU_SC_LATIN = 76,
    QWU_SC_LEPCHA = 77,
    QWU_SC_LIMBU = 78,
    QWU_SC_LINEAR_A = 79,
    QWU_SC_LINEAR_B = 80,
    QWU_SC_LISU = 81,
    QWU_SC_LYCIAN = 82,
    QWU_SC_LYDIAN = 83,
    QWU_SC_MAHAJANI = 84,
    QWU_SC_MAKASAR = 85,
    QWU_SC_MALAYALAM = 86,
    QWU_SC_MANDAIC = 87,
    QWU_SC_MANICHAEAN = 88,
    QWU_SC_MARCHEN = 89,
    QWU_SC_MASARAM_GONDI = 90,
    QWU_SC_MEDEFAIDRIN = 91,
    QWU_SC_MEETEI_MAYEK = 92,
    QWU_SC_MENDE_KIKAKUI = 93,
    QWU_SC_MEROITIC_CURSIVE = 94,
    QWU_SC_MEROITIC_HIEROGLYPHS = 95,
    QWU_SC_MIAO = 96,
    QWU_SC_MODI = 97,
    QWU_SC_MONGOLIAN = 98,
    QWU_SC_MRO = 99,
    QWU_SC_MULTANI = 100,
    QWU_SC_MYANMAR = 101,
    QWU_SC_NABATAEAN = 102,
    QWU_SC_NAG_MUNDARI = 103,
    QWU_SC_NANDINAGARI = 104,
    QWU_SC_NEW_TAI_LUE = 105,
    QWU_SC_NEWA = 106,
    QWU_SC_NKO = 107,
    QWU_SC_NUSHU = 108,
    QWU_SC_NYIAKENG_PUACHUE_HMONG = 109,
    QWU_SC_OGHAM = 110,
    QWU_SC_OL_CHIKI = 111,
    QWU_SC_OL_ONAL = 112,
    QWU_SC_OLD_HUNGARIAN = 113,
    QWU_SC_OLD_ITALIC = 114,
    QWU_SC_OLD_NORTH_ARABIAN = 115,
    QWU_SC_OLD_PERMIC = 116,
    QWU_SC_OLD_PERSIAN = 117,
    QWU_SC_OLD_SOGDIAN = 118,
    QWU_SC_OLD_SOUTH_ARABIAN = 119,
    QWU_SC_OLD_TURKIC = 120,
    QWU_SC_OLD_UYGHUR = 121,
    QWU_SC_ORIYA = 122,
    QWU_SC_OSAGE = 123,
    QWU_SC_OSMANYA = 124,
    QWU_SC_PAHAWH_HMONG = 125,
    QWU_SC_PALMYRENE = 126,
    QWU_SC_PAU_CIN_HAU = 127,
    QWU_SC_PHAGS_PA = 128,
    QWU_SC_PHOENICIAN = 129,
    QWU_SC_PROTO_CUNEIFORM = 130,
    QWU_SC_PSALTER_PAHLAVI = 131,
    QWU_SC_REJANG = 132,
    QWU_SC_RUNIC = 133,
    QWU_SC_SAMARITAN = 134,
    QWU_SC_SAURASHTRA = 135,
    QWU_SC_SEAL = 136,
    QWU_SC_SHARADA = 137,
    QWU_SC_SHAVIAN = 138,
    QWU_SC_SIDDHAM = 139,
    QWU_SC_SIDETIC = 140,
    QWU_SC_SIGNWRITING = 141,
    QWU_SC_SINHALA = 142,
    QWU_SC_SOGDIAN = 143,
    QWU_SC_SORA_SOMPENG = 144,
    QWU_SC_SOYOMBO = 145,
    QWU_SC_SUNDANESE = 146,
    QWU_SC_SUNUWAR = 147,
    QWU_SC_SYLOTI_NAGRI = 148,
    QWU_SC_SYRIAC = 149,
    QWU_SC_TAGALOG = 150,
    QWU_SC_TAGBANWA = 151,
    QWU_SC_TAI_LE = 152,
    QWU_SC_TAI_THAM = 153,
    QWU_SC_TAI_VIET = 154,
    QWU_SC_TAI_YO = 155,
    QWU_SC_TAKRI = 156,
    QWU_SC_TAMIL = 157,
    QWU_SC_TANGSA = 158,
    QWU_SC_TANGUT = 159,
    QWU_SC_TELUGU = 160,
    QWU_SC_THAANA = 161,
    QWU_SC_THAI = 162,
    QWU_SC_TIBETAN = 163,
    QWU_SC_TIFINAGH = 164,
    QWU_SC_TIRHUTA = 165,
    QWU_SC_TODHRI = 166,
    QWU_SC_TOLONG_SIKI = 167,
    QWU_SC_TOTO = 168,
    QWU_SC_TULU_TIGALARI = 169,
    QWU_SC_UGARITIC = 170,
    QWU_SC_VAI = 171,
    QWU_SC_VITHKUQI = 172,
    QWU_SC_WANCHO = 173,
    QWU_SC_WARANG_CITI = 174,
    QWU_SC_YEZIDI = 175,
    QWU_SC_YI = 176,
    QWU_SC_ZANABAZAR_SQUARE = 177,
} QwuScript;

/*
 * UAX #24 Script property of one scalar from Unicode 18.0.0 Scripts.txt:
 * 177 scripts plus Unknown; 2321 explicit ranges covering 172,873 assigned
 * scalars; unlisted scalars (941,239, including scalars above U+10FFFF)
 * return QWU_SC_UNKNOWN. Stored as 999 merged non-Unknown ranges sorted by
 * lo with a binary search; a miss returns QWU_SC_UNKNOWN. Examples:
 * U+0041 Latin; U+0030 Common; U+0300 Inherited; U+0400 Cyrillic; U+05D0
 * Hebrew; U+4E00 Han; U+3042 Hiragana; U+1F600 and U+1F468 Common; U+0378,
 * U+110000 and U+10FFFF Unknown. This is the Script property only (not
 * Script_Extensions); no script-extension lookup, no script-run splitting,
 * no bidi itemization or shaping logic.
 */
QWU_API QwuScript qwu_script(uint32_t scalar);
/*
 * Script_Extensions (scx) membership test for one scalar: returns 1 when
 * the scalar's Script_Extensions set contains the given script, else 0
 * (also 0 for an out-of-range script value). Data: Unicode 18.0.0
 * ScriptExtensions.txt - 210 explicit ranges / 741 scalars, merged to 179
 * ranges with identical bitsets (3 x 64-bit words over the 178 QwuScript
 * values); short aliases mapped through PropertyValueAliases.txt (sc).
 * Scalars not listed in ScriptExtensions.txt use Script_Extensions =
 * { Script }, i.e. the result is (script == qwu_script(scalar)). Note that
 * for listed scalars the Script value is NOT necessarily a member of scx.
 * Examples: U+0964 DEVANAGARI DANDA has Script=Common and
 * Script_Extensions={Bengali, Devanagari, ...}: contains(scalar,
 * QWU_SC_COMMON) may be 0 while script-specific values are 1; check
 * specific values in tests. U+0041 Latin: only QWU_SC_LATIN is 1.
 * Pure property query; no script-run APIs, no allocation, no locale.
 */
QWU_API int qwu_script_extensions_contains(uint32_t scalar, QwuScript script);
/* General_Category values (Unicode 18.0.0 UnicodeData.txt field 2): 30
 * short values; QWU_GC_CN = 2 is Unassigned and the default. ABI 1. */
typedef enum QwuGeneralCategory {
    QWU_GC_CC = 0,
    QWU_GC_CF = 1,
    QWU_GC_CN = 2,
    QWU_GC_CO = 3,
    QWU_GC_CS = 4,
    QWU_GC_LL = 5,
    QWU_GC_LM = 6,
    QWU_GC_LO = 7,
    QWU_GC_LT = 8,
    QWU_GC_LU = 9,
    QWU_GC_MC = 10,
    QWU_GC_ME = 11,
    QWU_GC_MN = 12,
    QWU_GC_ND = 13,
    QWU_GC_NL = 14,
    QWU_GC_NO = 15,
    QWU_GC_PC = 16,
    QWU_GC_PD = 17,
    QWU_GC_PE = 18,
    QWU_GC_PF = 19,
    QWU_GC_PI = 20,
    QWU_GC_PO = 21,
    QWU_GC_PS = 22,
    QWU_GC_SC = 23,
    QWU_GC_SK = 24,
    QWU_GC_SM = 25,
    QWU_GC_SO = 26,
    QWU_GC_ZL = 27,
    QWU_GC_ZP = 28,
    QWU_GC_ZS = 29,
} QwuGeneralCategory;

/*
 * General_Category property of one scalar from Unicode 18.0.0 UnicodeData.txt
 * field 2 (30 short values; ranges with <..., First>/<..., Last> filled).
 * 312,389 non-Cn scalars stored as 3,467 merged ranges (4,202 ranges
 * including Cn before dropping it); the remaining 801,723 scalars, including
 * scalars above U+10FFFF, return QWU_GC_CN. Ranges sorted by lo, binary
 * search; a miss returns QWU_GC_CN. Examples: U+0041 Lu; U+0061 Ll; U+01C5
 * Lt; U+0300 Mn; U+0030 Nd; U+0028 Ps; U+0029 Pe; U+0024 Sc; U+0020 Zs;
 * U+000A Cc; U+D800 Cs; U+E000 Co; U+0378 Cn; U+4E00 Lo; U+1F600 So;
 * U+110000 Cn. Pure property query; not case mapping, not identifier
 * classification and no allocation/locale.
 */
QWU_API QwuGeneralCategory qwu_general_category(uint32_t scalar);
/*
 * qwu_is_unassigned returns 1 when qwu_general_category(scalar) is
 * QWU_GC_CN (Unassigned), 0 for every other general category (including
 * private-use Co and surrogates Cs, which are not category Cn; noncharacters
 * such as U+10FFFF are category Cn so return 1; values above U+10FFFF
 * default to QWU_GC_CN and return 1). 801,723 scalars in Unicode 18.0.0 are
 * category Cn. No allocation, no locale.
 * Examples: 'A' -> 0; 0061 -> 0; 00AD -> 0; E000 -> 0 (private use);
 * D800 -> 0 (surrogate); 0378 -> 1; 10FFFF -> 1; 110000 -> 1.
 */
QWU_API int qwu_is_unassigned(uint32_t scalar);
/*
 * qwu_is_scalar_value returns 1 when scalar is a Unicode scalar value:
 * 0x0000..0xD7FF or 0xE000..0x10FFFF (i.e. at most 0x10FFFF and not a
 * surrogate). Returns 0 for 0xD800..0xDFFF and for any value above
 * 0x10FFFF (e.g. 0x110000, 0xFFFFFFFF). This is exactly the validity
 * accepted by the UTF-8/UTF-16 encoders and qwu_utf32_to_utf8/16
 * converters; it says nothing about whether the scalar is assigned in the
 * UCD (see qwu_is_unassigned). 1,112,064 of the 0..0x10FFFF values are
 * scalar values. No allocation, no locale.
 * Examples: 0000 -> 1; D7FF -> 1; E000 -> 1; 10FFFF -> 1; D800 -> 0;
 * DFFF -> 0; 110000 -> 0; FFFFFFFF -> 0.
 */
QWU_API int qwu_is_scalar_value(uint32_t scalar);


/*
 * Decode one UTF-8 scalar from bytes[0..length): returns the number of bytes
 * consumed (1..4) and writes the scalar on success; returns 0 without
 * writing on invalid input - NULL bytes/scalar, length 0, an invalid lead
 * byte, a truncated sequence, a non-continuation byte, an overlong
 * encoding, a surrogate (D800..DFFF), or a value above U+10FFFF. Extra
 * trailing bytes are allowed (only the first scalar is consumed).
 * Examples: 41 -> U+0041 (1 byte); C2 A9 -> U+00A9 (2); E2 82 AC -> U+20AC
 * (3); F0 9F 98 80 -> U+1F600 (4); 80, C0 AF, E0 80 AF, ED A0 80, F4 90 80
 * 80, F5 80 80 80, C2 and E2 82 are rejected.
 */
QWU_API size_t qwu_utf8_decode_scalar(const uint8_t *bytes, size_t length, uint32_t *scalar);

/*
 * Encode one scalar to UTF-8 into out (room for 4 bytes): returns 1..4
 * bytes written, or 0 without writing for out == NULL, a surrogate
 * (D800..DFFF) or a value above U+10FFFF. Examples: U+0041 -> 41 (1);
 * U+00A9 -> C2 A9 (2); U+20AC -> E2 82 AC (3); U+1F600 -> F0 9F 98 80 (4);
 * U+10FFFF -> F4 8F BF BF (4); U+D800 and U+110000 -> 0.
 * Scalar encoding only: no surrogate-pair pairing for UTF-16, no validation
 * of surrounding text, no allocation or locale.
 */
QWU_API size_t qwu_utf8_encode_scalar(uint32_t scalar, uint8_t out[4]);
/*
 * Encoded length of one scalar without needing an output buffer:
 * qwu_utf8_scalar_length returns 1..4 for a Unicode scalar value
 * (U+0000..U+10FFFF excluding surrogates) and 0 for surrogates or values
 * above U+10FFFF ? exactly the length qwu_utf8_encode_scalar would write.
 * No allocation, no locale. Examples: 0000 -> 1; 007F -> 1; 0080 -> 2;
 * 07FF -> 2; 0800 -> 3; FFFF -> 3; 10000 -> 4; 10FFFF -> 4; D800 -> 0;
 * 110000 -> 0.
 */
QWU_API size_t qwu_utf8_scalar_length(uint32_t scalar);

/*
 * Whole-string UTF-8 decode: validates and decodes bytes[0..length) into
 * UTF-32 scalars in out (capacity scalars) without allocation. Returns 1 on
 * success and writes the scalar count (0..capacity) to *out_count; returns
 * 0 on failure and sets *out_count to 0 without writing: out_count == NULL,
 * bytes == NULL with length > 0, invalid UTF-8 (same rules as
 * qwu_utf8_decode_scalar: invalid lead/continuation bytes, truncated or
 * overlong sequences, surrogates, values above U+10FFFF), or capacity (or a
 * NULL out) too small for the scalar count. length == 0 returns 1 with
 * *out_count == 0 (bytes/out may be NULL). Two passes: validation and
 * count first, then writing; a failure leaves out untouched.
 */
QWU_API int qwu_utf8_to_utf32(const uint8_t *bytes, size_t length, uint32_t *out, size_t capacity, size_t *out_count);

/*
 * Whole-string UTF-8 encode: encodes scalars[0..count) to UTF-8 bytes in out
 * (capacity bytes) without allocation. Returns 1 on success and writes the
 * byte count (0..capacity) to *out_count; returns 0 on failure and sets
 * *out_count to 0 without writing: out_count == NULL, scalars == NULL with
 * count > 0, an invalid scalar (surrogate or above U+10FFFF), or capacity
 * too small. count == 0 returns 1 with *out_count == 0 (scalars/out may be
 * NULL). Two passes: validation and total length first, then writing.
 * Example: 0041 00A9 20AC 1F600 -> 41 C2 A9 E2 82 AC F0 9F 98 80 (10 bytes);
 * 0041 D800 -> 0 (nothing written).
 */
QWU_API int qwu_utf32_to_utf8(const uint32_t *scalars, size_t count, uint8_t *out, size_t capacity, size_t *out_count);
/*
 * Encode one scalar as UTF-16 into out (room for 2 units): returns 1 or 2
 * units written, or 0 without writing for out == NULL, a surrogate
 * (D800..DFFF) or a value above U+10FFFF. BMP scalars are one unit; scalars
 * U+10000..U+10FFFF become a high (D800..DBFF) + low (DC00..DFFF) pair.
 * Examples: U+0041 -> 0041 (1); U+00A9 -> 00A9 (1); U+D7FF -> D7FF (1);
 * U+10000 -> D800 DC00 (2); U+10FFFF -> DBFF DFFF (2); U+D800 and U+110000
 * -> 0. Scalar codec only; no whole-string UTF-16 conversion, no BOM
 * handling, no allocation or locale.
 */
QWU_API size_t qwu_utf16_encode_scalar(uint32_t scalar, uint16_t out[2]);
/*
 * UTF-16 code-unit length of one scalar without needing an output buffer:
 * qwu_utf16_scalar_length returns 1 for BMP scalar values (U+0000..U+FFFF
 * excluding surrogates), 2 for supplementary scalar values
 * (U+10000..U+10FFFF) and 0 for surrogates or values above U+10FFFF ?
 * exactly the length qwu_utf16_encode_scalar would write. No allocation,
 * no locale. Examples: 0000 -> 1; FFFF -> 1; 10000 -> 2; 10FFFF -> 2;
 * D800 -> 0; 110000 -> 0.
 */
QWU_API size_t qwu_utf16_scalar_length(uint32_t scalar);


/*
 * Decode one UTF-16 scalar from units[0..length): returns units consumed
 * (1 or 2) and writes the scalar; returns 0 without writing for NULL
 * units/scalar, length 0, a lone low surrogate (DC00..DFFF), a high
 * surrogate not followed by a low surrogate, or a truncated high surrogate
 * (length 1). Extra trailing units are allowed (only the first scalar is
 * consumed). Examples: 0041 -> U+0041 (1); D7FF -> U+D7FF (1); D800 DC00 ->
 * U+10000 (2); DBFF DFFF -> U+10FFFF (2); DC00, D800 0041, D800 (length 1)
 * are rejected.
 */
QWU_API size_t qwu_utf16_decode_scalar(const uint16_t *units, size_t length, uint32_t *scalar);
/*
 * Whole-string UTF-16 -> UTF-32: validates and decodes units[0..length) into
 * UTF-32 scalars in out (capacity scalars) without allocation. Returns 1 on
 * success and writes the scalar count (0..capacity) to *out_count; returns
 * 0 on failure and sets *out_count to 0 without writing: out_count == NULL,
 * units == NULL with length > 0, invalid UTF-16 (same rules as
 * qwu_utf16_decode_scalar: lone low surrogate, high surrogate not followed
 * by a low surrogate, truncated high surrogate), or capacity (or NULL out)
 * too small for the scalar count. length == 0 returns 1 with *out_count ==
 * 0 (units/out may be NULL). Two passes: validation and count first, then
 * writing; a failure leaves out untouched.
 * Example: 0041 00A9 20AC D83D DE00 (5 units) -> 0041 00A9 20AC 1F600
 * (4 scalars); 0041 D800 -> 0 (nothing written).
 */
QWU_API int qwu_utf16_to_utf32(const uint16_t *units, size_t length, uint32_t *out, size_t capacity, size_t *out_count);

/*
 * Whole-string UTF-32 -> UTF-16: encodes scalars[0..count) into UTF-16 code
 * units in out (capacity units) without allocation. Returns 1 on success
 * and writes the unit count (0..capacity) to *out_count; returns 0 on
 * failure and sets *out_count to 0 without writing: out_count == NULL,
 * scalars == NULL with count > 0, an invalid scalar (surrogate or above
 * U+10FFFF), or capacity too small. count == 0 returns 1 with *out_count ==
 * 0 (scalars/out may be NULL). Two passes: validation and total length
 * first, then writing. Example: 0041 00A9 20AC 1F600 -> 0041 00A9 20AC D83D
 * DE00 (5 units); 0041 D800 -> 0 (nothing written).
 */
QWU_API int qwu_utf32_to_utf16(const uint32_t *scalars, size_t count, uint16_t *out, size_t capacity, size_t *out_count);
/*
 * Direct whole-string UTF-8 -> UTF-16 without an intermediate UTF-32 buffer
 * (scalars are decoded/encoded one at a time into temporaries). Returns 1 on
 * success and writes the number of UTF-16 units (0..capacity) to
 * *out_count; returns 0 on failure with *out_count = 0 and out untouched:
 * out_count == NULL, bytes == NULL with length > 0, invalid UTF-8 (same
 * rules as qwu_utf8_decode_scalar), or capacity (or NULL out) too small for
 * the resulting unit count. length == 0 succeeds with count 0 (bytes/out may
 * be NULL). Two passes: validation and total length first, then writing.
 * Example: 41 C2 A9 E2 82 AC F0 9F 98 80 (10 UTF-8 bytes) -> 0041 00A9
 * 20AC D83D DE00 (5 UTF-16 units); 41 C2 (truncated) -> 0.
 */
QWU_API int qwu_utf8_to_utf16(const uint8_t *bytes, size_t length, uint16_t *out, size_t capacity, size_t *out_count);

/*
 * Direct whole-string UTF-16 -> UTF-8 without an intermediate UTF-32 buffer
 * (scalars are decoded/encoded one at a time into temporaries). Returns 1 on
 * success and writes the number of UTF-8 bytes (0..capacity) to *out_count;
 * returns 0 on failure with *out_count = 0 and out untouched: out_count ==
 * NULL, units == NULL with length > 0, invalid UTF-16 (same rules as
 * qwu_utf16_decode_scalar), or capacity (or NULL out) too small for the
 * resulting byte count. length == 0 succeeds with count 0 (units/out may be
 * NULL). Two passes: validation and total length first, then writing.
 * Example: 0041 00A9 20AC D83D DE00 (5 UTF-16 units) -> 41 C2 A9 E2 82 AC F0
 * 9F 98 80 (10 UTF-8 bytes); 0041 DC00 -> 0.
 */
QWU_API int qwu_utf16_to_utf8(const uint16_t *units, size_t length, uint8_t *out, size_t capacity, size_t *out_count);
/* Age property values (Unicode 18.0.0 DerivedAge.txt): 30 values =
 * QWU_AGE_UNASSIGNED = 0 plus 29 Unicode versions from 1.1 to 18.0. ABI 1. */
typedef enum QwuAge {
    QWU_AGE_UNASSIGNED = 0,
    QWU_AGE_V1_1 = 1,
    QWU_AGE_V2_0 = 2,
    QWU_AGE_V2_1 = 3,
    QWU_AGE_V3_0 = 4,
    QWU_AGE_V3_1 = 5,
    QWU_AGE_V3_2 = 6,
    QWU_AGE_V4_0 = 7,
    QWU_AGE_V4_1 = 8,
    QWU_AGE_V5_0 = 9,
    QWU_AGE_V5_1 = 10,
    QWU_AGE_V5_2 = 11,
    QWU_AGE_V6_0 = 12,
    QWU_AGE_V6_1 = 13,
    QWU_AGE_V6_2 = 14,
    QWU_AGE_V6_3 = 15,
    QWU_AGE_V7_0 = 16,
    QWU_AGE_V8_0 = 17,
    QWU_AGE_V9_0 = 18,
    QWU_AGE_V10_0 = 19,
    QWU_AGE_V11_0 = 20,
    QWU_AGE_V12_0 = 21,
    QWU_AGE_V12_1 = 22,
    QWU_AGE_V13_0 = 23,
    QWU_AGE_V14_0 = 24,
    QWU_AGE_V15_0 = 25,
    QWU_AGE_V15_1 = 26,
    QWU_AGE_V16_0 = 27,
    QWU_AGE_V17_0 = 28,
    QWU_AGE_V18_0 = 29,
} QwuAge;

/*
 * Age property of one scalar from Unicode 18.0.0 DerivedAge.txt: 312,455
 * explicit scalars (first coded in a given Unicode version) merged to 1,839
 * non-Unassigned ranges; the remaining 801,657 scalars, including scalars
 * above U+10FFFF, return QWU_AGE_UNASSIGNED. Sorted by lo, binary searched;
 * a miss returns QWU_AGE_UNASSIGNED. Examples: U+0041 and U+00A9 V1_1;
 * U+20AC V2_1; U+1F600 V6_1; U+1E4D0 V15_0; U+10FFFF V2_0; U+0378 and
 * U+110000 Unassigned. Pure property query; not a supported-version gate,
 * no allocation, no locale.
 */
QWU_API QwuAge qwu_age(uint32_t scalar);
/*
 * Whole-string normalization quick check: aggregates the per-scalar
 * Quick_Check property over scalars[0..count) for the given form. Returns
 * QWU_QC_NO if any scalar is NO; otherwise QWU_QC_MAYBE if any scalar is
 * MAYBE (only possible for NFC/NFKC); otherwise QWU_QC_YES. This is the
 * standard conservative string quick check: YES guarantees the string is
 * already normalized; NO guarantees it is not; MAYBE means normalization
 * may still change it and a full normalize-and-compare is needed. No
 * normalization is performed and nothing is allocated.
 * count == 0 returns QWU_QC_YES for a valid form (scalars may be NULL);
 * scalars == NULL with count > 0 returns QWU_QC_NO conservatively; an
 * unknown form value returns QWU_QC_NO conservatively (even for empty
 * input). Examples: "A B" -> YES for all forms; U+00C0: NFD/NFKD NO,
 * NFC/NFKC YES; U+0300: NFC/NFKC MAYBE, NFD/NFKD YES; U+00C0 U+0300:
 * NFC MAYBE, NFD NO; U+0300 U+0958: NFC NO (NO wins over MAYBE); "A" U+00A0:
 * NFC YES, NFKC NO. Pure quick-check aggregation; no canonical ordering or
 * composition is evaluated, no allocation, no locale.
 */
QWU_API QwuQuickCheck qwu_normalization_quick_check_string(const uint32_t *scalars, size_t count, QwuNormalizationForm form);


/*
 * UAX #31 identifier-shaped string check, built on the existing binary
 * properties (no new data tables): returns 1 when scalars[0..count) has the
 * form XID_Start XID_Continue* (qwu_is_xid_identifier) or ID_Start
 * ID_Continue* (qwu_is_id_identifier), else 0. NULL scalars or count 0
 * return 0 (no empty identifier). Every scalar is checked; the first must
 * be a Start scalar, all remaining scalars must be Continue scalars.
 * Examples: 0041 ("A") -> 1; 0041 0030 005F ("A0_") -> 1; 005F ("_") -> 0
 * (underscore is not a Start); 0030 ("0") -> 0; 0041 0020 0042 -> 0
 * (space is not Continue); empty -> 0. These are property-conjunction
 * checks only, not a full UAX #31 Default Identifier Syntax or UTS #39
 * profile: no normalization/confusable restriction, no leading-underscore
 * extension, no bidi or context rules, no allocation or locale.
 */
QWU_API int qwu_is_xid_identifier(const uint32_t *scalars, size_t count);
QWU_API int qwu_is_id_identifier(const uint32_t *scalars, size_t count);
/*
 * Emoji binary properties from Unicode 18.0.0 emoji-data.txt. Each returns
 * 1 when the scalar has the named property, else 0 (including scalars above
 * U+10FFFF); ranges are sorted by lo, non-overlapping, binary searched.
 * qwu_is_emoji (1447 scalars / 150 ranges), qwu_is_emoji_presentation (1228
 * / 80), qwu_is_emoji_modifier (5 / 1: skin tones U+1F3FB..1F3FF),
 * qwu_is_emoji_modifier_base (136 / 40), qwu_is_emoji_component (146 / 10).
 * Examples: U+0023 '#': Emoji and Emoji_Component only; U+00A9: Emoji only;
 * U+1F600: Emoji + Emoji_Presentation; U+1F3FB: Emoji, Emoji_Presentation,
 * Emoji_Modifier, Emoji_Component; U+1F44D (thumbs up): Emoji,
 * Emoji_Presentation, Emoji_Modifier_Base; U+200D ZWJ and U+FE0F: only
 * Emoji_Component; U+1F1FA regional indicator: Emoji, Emoji_Presentation,
 * Emoji_Component; U+0041 and U+110000: none. These are single-scalar
 * binary properties only: no Extended_Pictographic (separate API), no
 * emoji sequence/ZWJ validation, no presentation selection or text
 * rendering; no allocation, no locale.
 */
QWU_API int qwu_is_emoji(uint32_t scalar);
QWU_API int qwu_is_emoji_presentation(uint32_t scalar);
QWU_API int qwu_is_emoji_modifier(uint32_t scalar);
QWU_API int qwu_is_emoji_modifier_base(uint32_t scalar);
QWU_API int qwu_is_emoji_component(uint32_t scalar);
/*
 * Normalization quick check directly on UTF-8 bytes or UTF-16 units without
 * an intermediate UTF-32 buffer: decodes one scalar at a time and
 * aggregates qwu_normalization_quick_check exactly like
 * qwu_normalization_quick_check_string (any NO -> NO, else any MAYBE ->
 * MAYBE (NFC/NFKC only), else YES). An invalid form value returns NO; length
 * 0 returns YES for a valid form (pointer may be NULL); a NULL
 * bytes/units pointer with positive length returns NO; malformed UTF-8 or
 * UTF-16 (same rules as qwu_utf8_decode_scalar / qwu_utf16_decode_scalar:
 * truncated sequences, bad continuations, overlong forms, lone surrogates,
 * values above U+10FFFF) returns NO conservatively. This is the same
 * conservative string quick check as the UTF-32 entry point: YES
 * guarantees the text is normalized, NO guarantees it is not or is
 * malformed, MAYBE needs a normalize-and-compare. No normalization is
 * performed, no allocation, no locale. Example: UTF-8 "AB" -> YES all
 * forms; C3 80 (U+00C0) -> NFD NO, NFC YES, NFKC YES; CC 80 (U+0300) ->
 * NFC MAYBE, NFD YES; 41 CC 80 -> NFC MAYBE, NFD YES; 41 C2 A0 (U+00A0) ->
 * NFC YES, NFKC NO; EF AC 81 (U+FB01) -> NFC YES, NFKC NO; EA B0 80 (Hangul
 * AC00) -> NFD NO, NFC YES; C0 AF or a lone C2 -> NO.
 */
QWU_API QwuQuickCheck qwu_normalization_quick_check_utf8(const uint8_t *bytes, size_t length, QwuNormalizationForm form);

/*
 * UTF-16 units variant of qwu_normalization_quick_check_utf8: same
 * aggregation and conservative failure behavior; reads one or two units per
 * scalar via qwu_utf16_decode_scalar without allocation. Surrogate pairs
 * decode to one scalar (e.g. D83D DE00 = U+1F600 -> YES for all forms); a
 * lone low surrogate, high surrogate not followed by low, or truncated high
 * surrogate returns NO. Example: 0041 00C0 -> NFD NO, NFC YES for the 00C0
 * part; 0041 0300 -> NFD YES, NFC MAYBE; 0041 00A0 -> NFC YES, NFKC NO;
 * FB01 -> NFC YES, NFKC NO; AC00 -> NFD NO, NFC YES.
 */
QWU_API QwuQuickCheck qwu_normalization_quick_check_utf16(const uint16_t *units, size_t length, QwuNormalizationForm form);


























/* Whitespace wins over combining; ASCII/Latin-1 digits are EN; Arabic-Indic
 * and extended Arabic-Indic digits are AN; listed Hebrew/Arabic letters are R;
 * listed Latin/Greek/Cyrillic/CJK/Indic letters are L; all else ON. */
QWU_API QwuBidiClass qwu_bidi_class(uint32_t scalar);

/*
 * UCD Bidi_Mirroring_Glyph lookup (Unicode 18.0.0 BidiMirroring.txt): returns
 * the paired mirrored scalar for every listed code point (for example
 * U+0028 -> U+0029 and U+2264 -> U+2265) and `scalar` itself for everything
 * else, including Bidi_Mirrored characters without a paired scalar (for
 * example U+2202 PARTIAL DIFFERENTIAL) and out-of-range values. The mapping
 * is an involution: qwu_bidi_mirror(qwu_bidi_mirror(c)) == c for every
 * uint32_t c. This is a character-property lookup only; choosing a mirrored
 * font glyph or changing cluster order is the renderer's responsibility.
 */
QWU_API uint32_t qwu_bidi_mirror(uint32_t scalar);

/*
 * UCD Bidi_Paired_Bracket / Bidi_Paired_Bracket_Type lookup (Unicode 18.0.0
 * BidiBrackets.txt): returns QWU_BRACKET_OPEN or QWU_BRACKET_CLOSE for every
 * listed opening/closing paired bracket scalar and stores its counterpart
 * (for example U+0028 -> U+0029, U+300D -> U+300C) in *paired when that
 * pointer is non-NULL. For every other scalar (including FD3E/FD3F, which
 * BidiBrackets.txt deliberately leaves unpaired, and out-of-range values)
 * returns QWU_BRACKET_NONE without writing *paired. The paired scalar always
 * exists with the opposite type and has the same mirror mapping
 * (qwu_bidi_mirror). This is a character-property lookup only: bracket-pair
 * resolution (UAX #9 N0), glyph choice and cluster ordering remain the
 * caller's responsibility.
 */
QWU_API QwuBidiBracketType qwu_bidi_bracket(uint32_t scalar,
                                            uint32_t *paired);

/*
 * Expands Latin presentation forms U+FB00..U+FB06 to immutable scalar arrays
 * (ff, fi, fl, ffi, ffl, st). Returns 1 for those seven scalars. Otherwise
 * returns 0 and sets *out_scalars to NULL and *out_count to 0 when the output
 * pointers are non-NULL. A NULL output pointer is invalid and returns 0.
 */
QWU_API int qwu_expand_latin_ligature(uint32_t scalar,
                                      const uint32_t **out_scalars,
                                      uint32_t *out_count);
/* Exact sequences ff, fi, fl, ffi, ffl, st (count 2 or 3). */
QWU_API int qwu_is_latin_ligature_sequence(const uint32_t *scalars,
                                           uint32_t count);
/* Exactly two scalars: U+0644 LAM followed by one of U+0627, U+0622, U+0623,
 * U+0625 or U+0649. */
QWU_API int qwu_is_arabic_ligature_sequence(const uint32_t *scalars,
                                            uint32_t count);

#ifdef __cplusplus
}
#endif

#endif /* QUIREWISE_UNICODE_UNICODE_H */
