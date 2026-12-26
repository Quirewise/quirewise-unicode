# Quirewise Unicode 0.1 public API

Header: `quirewise/unicode/unicode.h`. CMake target: `Quirewise::Unicode`.
Version `0.1.0`, ABI `1`. Unicode data version: **18.0.0**.
The header comments are authoritative for every signature, edge case and
range; this file groups the public surface by area. At this revision the
shared library exports **197** `qwu_*` symbols; `unicode_test` runs **1445**
checks and `quirewise_unicode_linebreak_test` runs **47** checks (including
all **19,346** rows of Unicode 18.0.0 `LineBreakTest.txt`).
`quirewise_unicode_normalization_conformance_test` additionally checks all
**20,171** rows / four forms / five source columns = **403,420** cases of
Unicode 18.0.0 `NormalizationTest.txt` through the UTF-8 and UTF-16 encoded
normalizers (explicit and generic dispatchers, length and write APIs).
`quirewise_unicode_uax29_conformance_test` checks all **3,309** rows of the
official Unicode 18.0.0 UAX #29 files `GraphemeBreakTest.txt` (853),
`WordBreakTest.txt` (1,944) and `SentenceBreakTest.txt` (512) against both
the UTF-32 scalar count APIs (`qwu_grapheme_cluster_count`,
`qwu_word_boundary_count`, `qwu_sentence_boundary_count`) and their boundary
offset APIs (`qwu_grapheme_boundaries`, `qwu_word_boundaries`,
`qwu_sentence_boundaries`), plus UTF-8/UTF-16 grapheme boundary offsets
(`qwu_grapheme_boundaries_utf8`, `qwu_grapheme_boundaries_utf16`) derived from
the same rows, 0 failures.
`quirewise_unicode_casefold_conformance_test` checks the **1,606** C/F rows
of Unicode 18.0.0 `CaseFolding.txt` through `qwu_casefold` (34 S/T rows are
outside its documented full-case-folding contract), 0 failures.
`quirewise_unicode_nfkc_cf_conformance_test` checks all **6,271** NFKC_CF
rows (10,671 scalar values after expanding ranges, including 27 empty-removal
rows) of Unicode 18.0.0 `DerivedNormalizationProps.txt` through
`qwu_nfkc_casefold`, 0 failures.

## General rules

- Pure C11, no dependencies beyond libc, no allocation, no I/O, no mutable
  global state. All functions are reentrant and thread-safe.
- Most scalar queries take an unsigned 32-bit value. Out-of-range values
  (and surrogates where noted) are classified as false/neutral, age
  Unassigned, or `-1` for value-returning helpers; encoders and validators
  reject surrogates and values above `0x10FFFF`.
- `qwu_version_number()` is `0x000100`; `qwu_version_string()` is `"0.1.0"`;
  `qwu_abi_version()` is `1`.
- Failure conventions vary by family and are documented in the header:
  boolean predicates return 0/1; some count/length helpers return 0 for
  NULL/empty (and, for encoded text, malformed input); whole-string
  converters and some normalizers return 0 on failure and report success and
  length through an output parameter (or return the length directly);
  `qwu_is_valid_*` return 1 for valid and 0 for invalid; APIs with an
  `int *valid` parameter set it to 1 on success and 0 on malformed input.

## Unicode property queries

Data tables are derived from the Unicode 18.0.0 UCD files (see
"Coverage and provenance").

- `qwu_general_category` (`QwuGeneralCategory`), `qwu_script` (`QwuScript`),
  `qwu_script_extensions_contains`, `qwu_age` (`QwuAge`),
  `qwu_bidi_class` (`QwuBidiClass`), `qwu_bidi_mirror`, `qwu_bidi_bracket`
  (`QwuBidiBracketType`), `qwu_vertical_orientation`
  (`QwuVerticalOrientation`), `qwu_east_asian_width`
  (`QwuEastAsianWidth`), `qwu_hangul_syllable_type`
  (`QwuHangulSyllableType`), `qwu_canonical_combining_class` (uint8 ccc).
- Break properties: `qwu_grapheme_cluster_break`, `qwu_word_break`,
  `qwu_sentence_break`, `qwu_line_break_class`, `qwu_indic_conjunct_break`.
- Boolean properties (return 1/0): `qwu_is_whitespace`, `qwu_is_combining`,
  `qwu_is_indic`, `qwu_is_prebase_matra`, `qwu_is_indic_base`,
  `qwu_is_default_ignorable`, `qwu_is_bidi_control`,
  `qwu_is_variation_selector`, `qwu_is_join_control`, `qwu_is_noncharacter`,
  `qwu_is_pattern_white_space`, `qwu_is_ideographic`,
  `qwu_is_unified_ideograph`, `qwu_is_hex_digit`, `qwu_is_ascii_hex_digit`,
  `qwu_is_dash`, `qwu_is_hyphen`, `qwu_is_quotation_mark`,
  `qwu_is_pattern_syntax`, `qwu_is_sentence_terminal`,
  `qwu_is_terminal_punctuation`, `qwu_is_regional_indicator`,
  `qwu_is_deprecated`, `qwu_is_soft_dotted`, `qwu_is_extender`,
  `qwu_is_prepended_concatenation_mark`, `qwu_is_modifier_combining_mark`,
  `qwu_is_other_id_start`, `qwu_is_other_id_continue`,
  `qwu_is_other_uppercase`, `qwu_is_other_lowercase`,
  `qwu_is_other_default_ignorable_code_point`,
  `qwu_is_other_grapheme_extend`, `qwu_is_diacritic`, `qwu_is_other_math`,
  `qwu_is_other_alphabetic`, `qwu_is_math`, `qwu_is_cased`,
  `qwu_is_uppercase`, `qwu_is_lowercase`, `qwu_is_alphabetic`,
  `qwu_is_case_ignorable`, `qwu_is_id_start`, `qwu_is_id_continue`,
  `qwu_is_xid_start`, `qwu_is_xid_continue`, `qwu_is_grapheme_base`,
  `qwu_is_grapheme_extend`, `qwu_is_grapheme_link`,
  `qwu_is_changes_when_casefolded`, `qwu_is_changes_when_casemapped`,
  `qwu_is_changes_when_lowercased`, `qwu_is_changes_when_titlecased`,
  `qwu_is_changes_when_uppercased`, plus the emoji predicates below.
- `qwu_is_unassigned(scalar)`: 1 only when `qwu_general_category(scalar)`
  is `QWU_GC_CN` (Unassigned; 801,723 scalars in Unicode 18.0.0); private
  use (`Co`) and surrogates (`Cs`) return 0; noncharacters such as U+10FFFF
  are `Cn` and return 1; values above U+10FFFF default to `Cn` and return 1.
- Emoji: `qwu_is_emoji`, `qwu_is_emoji_presentation`,
  `qwu_is_emoji_modifier`, `qwu_is_emoji_modifier_base`,
  `qwu_is_emoji_component`, `qwu_is_extended_pictographic`.
- Identifiers: `qwu_is_xid_identifier`, `qwu_is_id_identifier` (property
  conjunction only, not full UAX #31/UAX #39 profiles).

## Numeric properties

- `qwu_decimal_digit_value`, `qwu_digit_value`: 0..9 or `-1`
  (UnicodeData fields 6/7; 770 / 898 scalars in 77 / 98 ranges).
- `qwu_hex_digit_value`: 0..15 or `-1` for the 44 `Hex_Digit` scalars
  (6 ranges, matching `qwu_is_hex_digit`).
- `qwu_ascii_hex_digit_value`: 0..15 or `-1` for the 22 `ASCII_Hex_Digit`
  scalars only (3 ASCII ranges, matching `qwu_is_ascii_hex_digit`;
  fullwidth hex digits return `-1` here).
- `qwu_numeric_value(uint32_t, QwuNumericValue *)`: exact canonical rational
  `QwuNumericValue { int64_t numerator; uint32_t denominator; }` from
  UnicodeData field 8; returns 1 and fills `*out` if present, else 0 and
  leaves `*out` unchanged (`out` may be NULL). 2,263 scalars (688 integer
  ranges + 132 fractions).
- `qwu_numeric_value_double`: double convenience over the exact rational
  (`(double)numerator / (double)denominator`).
- `qwu_is_numeric`: 1 when the scalar has a Numeric_Value (equivalent to
  `qwu_numeric_value(scalar, NULL)` succeeding; 2,263 scalars), else 0.

## Normalization

- Official conformance: `quirewise_unicode_normalization_conformance_test`
  reads `tests/data/NormalizationTest-18.txt` (Unicode 18.0.0, 20,171 rows)
  and checks every c1..c5 source through NFD/NFC/NFKD/NFKC (403,420
  row/form/source cases), for both UTF-8 and UTF-16, through each explicit
  form function and the generic `qwu_utf8_normalize` /
  `qwu_utf16_normalize` dispatcher, including `_length` helpers and exact
  output bytes; 0 failures.
- `qwu_nfd_normalize`, `qwu_nfc_normalize`, `qwu_nfkd_normalize`,
  `qwu_nfkc_normalize` (UTF-32 scalar in/out, caller capacity).
- `qwu_nfd_normalize_length` and `qwu_nfkd_normalize_length` return the
  output scalar count of the corresponding full decomposition (NFD / NFKD)
  so a caller can size a buffer; 0 for NULL or empty input. No output length
  helper is provided for NFC/NFKC (composition can shorten the output).
  `qwu_utf8_nfd_normalize_length(bytes, length, &valid)` and
  `qwu_utf8_nfkd_normalize_length` return the UTF-8 **byte** count of the
  decomposed output of valid UTF-8 input directly (`valid = 1`, or 0 for
  malformed UTF-8 / NULL bytes with positive length); canonical reordering
  does not change the encoded length. Example: C3 80 (À) → 3 bytes;
  EF AC 81 (ﬁ) → NFD 3, NFKD 2; EF B7 BA (FDFA) → NFD 3, NFKD 33 (18
  scalars: 15 Arabic letters × 2 bytes + 3 spaces × 1 byte); EA B0 81 (AC01)
  → NFD/NFKD 9 bytes. `qwu_utf16_nfd_normalize_length` and
  `qwu_utf16_nfkd_normalize_length` are the UTF-16 **code-unit** counterparts
  (same per-scalar decomposition sizing; lone surrogates/truncated pairs →
  `valid = 0`, return 0; empty → 0 valid 1). Example: 00C0 → 2 units; FB01 →
  NFD 1 / NFKD 2; FDFA → NFD 1 / NFKD 18; AC01 → 3.
- `qwu_utf8_nfd_normalize(bytes, length, out, capacity, &out_count)`: actual
  **UTF-8 → UTF-8 NFD** normalizer (canonical decomposition + canonical
  ordering of combining marks) without allocation or a UTF-32 intermediate;
  returns 1 on success and writes output bytes to `*out_count`; 0 on failure
  (`*out_count = 0`, nothing written) for malformed UTF-8, NULL out with
  non-empty output, or insufficient capacity (size first with
  `qwu_utf8_nfd_normalize_length`); empty input succeeds with 0. `out` must
  not overlap `bytes`. Examples: C3 80 → 41 CC 80; EA B0 81 → E1 84 80 E1
  85 A1 E1 86 A8; 61 CC 87 CC A3 → 61 CC A3 CC 87 (CCC 220 before 230);
  61 CC 80 CC A3 → 61 CC A3 CC 80; leading marks CC 87 CC A3 → CC A3 CC 87.
- `qwu_utf8_nfkd_normalize(bytes, length, out, capacity, &out_count)`: the
  compatibility-decomposition counterpart — actual **UTF-8 → UTF-8 NFKD**
  (per-scalar compatibility decomposition + canonical ordering of combining
  marks), same allocation-free two-pass contract and failure semantics as
  `qwu_utf8_nfd_normalize`. Examples: C3 80 → 41 CC 80; EF AC 81 (ﬁ) → 66
  69; EF B7 BA (FDFA) → 33 bytes; EA B0 81 → E1 84 80 E1 85 A1 E1 86 A8;
  C2 A0 (NBSP) → 20; EF BC A1 (fullwidth A) → 41; C2 B2 (²) → 32.
- `qwu_utf16_nfd_normalize(units, length, out, capacity, &out_count)` and
  `qwu_utf16_nfkd_normalize(...)`: UTF-16 code-unit counterparts — actual
  **UTF-16 → UTF-16 NFD / NFKD** normalizers with the same allocation-free
  two-pass contract and failure semantics (malformed UTF-16 such as lone
  surrogates/truncated pairs → 0, `*out_count = 0`, `out` untouched; empty
  input succeeds with 0; `out` must not overlap `units`). Units examples:
  NFD 00C0 → 0041 0300; AC01 → 1100 1161 11A8; 0061 0307 0323 → 0061 0323
  0307; 0061 0300 0323 → 0061 0323 0300; leading 0307 0323 → 0323 0307.
  NFKD 00C0 → 0041 0300; FB01 → 0066 0069; FDFA → 18 units; AC01 → 1100
  1161 11A8; 00A0 → 0020; 00B2 → 0032; FF21 → 0041.
- `qwu_utf8_nfc_normalize(bytes, length, out, capacity, &out_count)` and
  `qwu_utf8_nfkc_normalize(...)`: actual **UTF-8 → UTF-8 NFC / NFKC**
  normalizers, allocation-free. The input is decomposed, canonically
  ordered and composed with the same pair composition/blocking rules as
  `qwu_nfc_normalize` / `qwu_nfkc_normalize` (including Hangul L+V and LV+T
  arithmetic). Ordered decomposed scalars are emitted **directly** into
  `out`: the starter is written at its position, and combining marks either
  compose with it in place (already-written tail marks are shifted right if
  the composite starter is longer) or are appended; the full decomposition
  is never staged. Return 1 on success with the actual output bytes in
  `*out_count`; return 0 (`*out_count = 0`, `out` untouched) for
  `out_count == NULL`, malformed UTF-8, NULL `bytes` with positive length,
  NULL `out` with non-empty output, or capacity smaller than the **FINAL
  NFC/NFKC output byte count** (the exact count is returned by
  `qwu_utf8_nfc_normalize_length` / `qwu_utf8_nfkc_normalize_length`; now
  these are the exact capacity queries, `capacity == final length`
  suffices). Empty input succeeds with 0; `out` must not overlap `bytes`.
  Examples: NFC 0041 030A → C3 85; 0041 0301 →
  C3 81; E1 84 80 E1 85 A1 → EA B0 80; 0061 0323 0307 → E1 BA A1 0307;
  0061 0323 0300 → E1 BA A1 0300. NFKC EF AC 81 → 66 69; C2 A0 → 20;
  EF BC A1 → 41; E2 91 A0 → 31; 0065 0301 → C3 A9 (é); C3 80 → C3 80.
- `qwu_utf16_nfc_normalize(units, length, out, capacity, &out_count)` and
  `qwu_utf16_nfkc_normalize(...)`: UTF-16 code-unit counterparts — actual
  **UTF-16 → UTF-16 NFC / NFKC** normalizers, allocation-free: ordered
  decomposed scalars are emitted **directly** into `out` and composed with
  the same pair composition/blocking rules (including Hangul L+V and LV+T
  arithmetic and 1↔2 unit starter shifts); the full decomposition is never
  staged. Same success/failure contract: returns 1 with actual output units
  in `*out_count`; returns 0 (`*out_count = 0`, `out` untouched) for
  `out_count == NULL`, malformed UTF-16 (lone surrogates/truncated pairs),
  NULL `units` with positive length, NULL `out` with non-empty output, or
  capacity smaller than the **FINAL NFC/NFKC output unit count** (exact
  count from `qwu_utf16_nfc_normalize_length` / `qwu_utf16_nfkc_normalize_length`;
  `capacity == final length` suffices). Empty input succeeds with 0; `out`
  must not overlap `units`. Units
  examples: NFC 0041 030A → 00C5 (Å); 1100 1161 → AC00 (가); 0061 0323 0307
  → 1EA1 0307; 0061 0323 0300 → 1EA1 0300. NFKC FB01 → 0066 0069; 00A0 →
  0020; FF21 → 0041; 2460 → 0031; 0065 0301 → 00E9 (é); 00C0 → 00C0.
- Form dispatchers: `qwu_utf8_normalize(bytes, length, form, out, capacity,
  &out_count)` and `qwu_utf16_normalize(units, length, form, out, capacity,
  &out_count)` select the matching encoded normalizer using the same
  `QwuNormalizationForm` enum as the quick-check functions (`QWU_NF_NFD`,
  `QWU_NF_NFC`, `QWU_NF_NFKD`, `QWU_NF_NFKC`) — identical semantics and
  failure contract to that normalizer. For NFC/NFKC the capacity bound is
  the final NFC/NFKC output length; for NFD/NFKD it is the encoded
  decomposition length. An enum value outside the four named forms →
  0 with `*out_count = 0` and `out` untouched (when `out_count != NULL`).
  Example: UTF-8 41 CC 8A with `QWU_NF_NFC` → C3 85; `QWU_NF_NFD` → 41 CC
  8A; UTF-16 {0065, 0301} with `QWU_NF_NFKC` → 00E9; `QWU_NF_NFKD` → 0065
  0301. `qwu_normalize(scalars, count, form, out, capacity)` is the UTF-32
  form dispatcher: selects `qwu_nfd_normalize` / `qwu_nfc_normalize` /
  `qwu_nfkd_normalize` / `qwu_nfkc_normalize` by `QwuNormalizationForm` and
  returns the selected function's scalar count (0 on failure: NULL
  input/out with non-empty work, capacity too small, or invalid form;
  count == 0 succeeds with 0). Example: {0041, 030A} with `QWU_NF_NFC` →
  {00C5}; `QWU_NF_NFD` → {0041, 030A}; {FB01} with `QWU_NF_NFKC` → {0066,
  0069}.
- `qwu_utf8_nfkc_casefold(bytes, length, out, capacity, &out_count)`:
  allocation-free **UTF-8 → UTF-8 NFKC_Casefold** (same result as
  `qwu_nfkc_casefold`: per-scalar `qwu_nfkc_casefold_scalar` mapping 0..18
  scalars, then canonical ordering of the mapped sequence and canonical
  composition). Returns 1 on success with the actual output bytes in
  `*out_count`; non-empty input may produce 0 bytes (e.g. U+00AD soft
  hyphen, which maps to nothing). Returns 0 (`*out_count = 0`, `out`
  untouched) for `out_count == NULL`, malformed UTF-8, NULL `bytes` with
  positive length, NULL `out` with non-empty output, or capacity smaller
  than the **final** UTF-8 output byte count (the exact count is also
  returned by `qwu_utf8_nfkc_casefold_length`). Emission composes directly
  in `out` without staging the pre-composition mapped sequence, so
  `capacity == final length` is sufficient (canonical composition never
  shortens the encoded starter). Empty input
  succeeds with 0; `out` must not overlap `bytes`. Examples: C3 9F → 73 73
  (ss); E1 BA 9E → 73 73; C4 B0 → 69 CC 87; EF AC 81 → 66 69; EF BC A1 →
  61; C2 AD → 0 bytes; C3 85 → C3 A5; E2 84 AB → C3 A5; E2 91 A0 → 31;
  CE A9 → CF 89.
- `qwu_utf16_nfkc_casefold(units, length, out, capacity, &out_count)`: the
  UTF-16 code-unit counterpart (same mapping/ordering/composition and same
  result as `qwu_nfkc_casefold`, allocation-free; capacity must cover the
  **final** output units (the exact count is returned by
  `qwu_utf16_nfkc_casefold_length`; emission composes directly in `out`, so
  `capacity == final length` is sufficient); malformed UTF-16 → 0,
  untouched; non-empty input may produce 0 units). Units examples: 00DF →
  0073 0073; 1E9E → 0073 0073; 0130 → 0069 0307; FB01 → 0066 0069; FF21 →
  0061; 00AD → 0 units; 00C5 → 00E5; 212B → 00E5; 2460 → 0031; 03A9 →
  03C9; 0065 0301 with capacity 1 → 00E9 (1 unit), with capacity 0 →
  failure untouched.
- Exact NFKC_Casefold output lengths: `size_t
  qwu_utf8_nfkc_casefold_length(bytes, length, &valid)` and `size_t
  qwu_utf16_nfkc_casefold_length(units, length, &valid)` return the exact
  byte/unit count that `qwu_utf8_nfkc_casefold` / `qwu_utf16_nfkc_casefold`
  would produce for the same valid input (after mapping, canonical ordering
  and canonical composition) without a buffer or allocation — the precise
  capacity bound for those functions. `valid` (optional, may be NULL) is set
  to 1 for valid input (including empty: 0 with `*valid = 1`; valid input
  mapping to nothing also returns 0 with `*valid = 1`) and to 0 for
  malformed UTF-8/UTF-16 or NULL input with positive length (returns 0).
  Examples: UTF-8 `C3 9F` → 2; `C2 AD` → 0 valid; `65 CC 81` → 2 (é);
  UTF-16 `{0130}` → 2; `{0065, 0301}` → 1.
- Exact **final** output lengths of NFC/NFKC: `size_t
  qwu_utf8_nfc_normalize_length(bytes, length, &valid)`, `size_t
  qwu_utf8_nfkc_normalize_length(...)`, `size_t
  qwu_utf16_nfc_normalize_length(units, length, &valid)` and `size_t
  qwu_utf16_nfkc_normalize_length(...)` return the exact byte/unit count the
  corresponding NFC/NFKC normalizer would write (after canonical ordering
  and composition), computed by counting only (no buffer, no allocation;
  `valid` optional: 1 valid including empty, 0 malformed or NULL input with
  positive length, returns 0 then). This final length is exactly the
  capacity the NFC/NFKC normalizers require — they compose directly into
  `out`, so these helpers are the exact capacity queries (`capacity ==
  final length` succeeds; one less fails untouched). Examples:
  UTF-8 `65 CC 81` → NFC 2 (C3 A9), NFKC 2; `C3 85` → 2; `E2 84 AB` → 2;
  `EF AC 81` → NFC 3, NFKC 2; `E1 84 80 E1 85 A1` → NFC 3, NFKC 3. UTF-16
  `{0065, 0301}` → NFC 1, NFKC 1; `{FB01}` → NFC 1, NFKC 2; `{1100, 1161}`
  → NFC 1, NFKC 1; `{212B}` → NFC 1, NFKC 1.
- Form-dispatching lengths: `size_t qwu_utf8_normalize_length(bytes,
  length, form, &valid)` and `size_t qwu_utf16_normalize_length(units,
  length, form, &valid)` dispatch to the four output-length helpers by
  `QwuNormalizationForm`: `QWU_NF_NFD` → encoded NFD decomposition length,
  `QWU_NF_NFKD` → encoded NFKD decomposition length, `QWU_NF_NFC` → exact
  **final** NFC byte/unit count, `QWU_NF_NFKC` → exact **final** NFKC
  count. For NFC/NFKC the value is the final length, which is exactly the
  capacity the NFC/NFKC normalizers require; NFD/NFKD values are the
  decomposition lengths that bound those forms. `valid`
  behaves as in the selected helper; an enum value outside the four named
  forms returns 0 and sets `*valid = 0` (when `valid != NULL`). Examples
  (UTF-8 65 CC 81): NFD 3, NFKD 3, NFC 2, NFKC 2; UTF-16 {0065, 0301}:
  NFD 2, NFKD 2, NFC 1, NFKC 1. No UTF-32 encoded normalizer is provided
  yet.
- `qwu_normalization_quick_check(uint32_t, QwuNormalizationForm)` for one
  scalar; `qwu_normalization_quick_check_string` for UTF-32;
  `qwu_normalization_quick_check_utf8` and
  `qwu_normalization_quick_check_utf16` decode directly on encoded input.
  Results are `QWU_QC_YES`, `QWU_QC_NO`, `QWU_QC_MAYBE`; malformed encoded
  input / unknown form / NULL with positive length return `NO`
  conservatively.
- No normalization is performed by the quick-check functions.
- Normalization helper primitives (also documented in the header):
  `qwu_canonical_decompose(scalar, out, capacity)` decomposes one scalar
  canonically; `qwu_canonical_order(scalars, count)` reorders combining marks
  in place; `qwu_hangul_decompose(syllable, out[3])` returns 0/2/3 jamo and
  `qwu_hangul_compose(first, second)` returns the composed syllable or 0
  (Jamo/Hangul arithmetic helpers).

## Case folding and case mapping

- Full case folding: `qwu_casefold_scalar`, `qwu_casefold`,
  `qwu_casefold_length` (output scalar count; capacity helper).
- Simple case folding: `qwu_simple_casefold_scalar`, `qwu_simple_casefold`.
- Default case mapping: `qwu_case_map_scalar`, `qwu_case_map` with
  `QwuCaseMapping` (`QWU_CASE_LOWER`, `QWU_CASE_UPPER`, `QWU_CASE_TITLE`);
  simple mappings only (SpecialCasing.txt full/context mappings are not
  applied).
- `qwu_nfkc_casefold_scalar`, `qwu_nfkc_casefold`, and
  `qwu_nfkc_casefold_length` (capacity helper returning the mapped length
  before composition, i.e. the capacity `qwu_nfkc_casefold` checks).
- UTF-8 full case folding on encoded input (same mappings as the UTF-32
  functions, no normalization): `qwu_utf8_casefold_length(bytes, length,
  &valid)` returns the output byte count (`valid` 1, or 0 for malformed/NULL
  input), and `qwu_utf8_casefold(bytes, length, out, capacity, &out_count)`
  returns 1 and writes the folded UTF-8 (0 and `out_count = 0` without
  writing on malformed input or insufficient capacity). `qwu_utf16_casefold`
  and `qwu_utf16_casefold_length` are the UTF-16 counterparts with the same
  two-pass semantics (lone surrogates/truncated pairs are malformed; output
  counts are UTF-16 code units; the result is folded, not normalized).
- UTF-8 simple case mapping on encoded input: `qwu_utf8_case_map_length(bytes,
  length, mapping, &valid)` returns the output byte count and
  `qwu_utf8_case_map(bytes, length, mapping, out, capacity, &out_count)`
  applies `qwu_case_map_scalar` with `QWU_CASE_LOWER` / `UPPER` / `TITLE`
  directly to UTF-8 (simple single-scalar mappings, no special casing, no
  normalization; invalid mapping value / malformed input / insufficient
  capacity fail like the casefold pair; two passes). `qwu_utf16_case_map`
  and `qwu_utf16_case_map_length` are the UTF-16 counterparts with the same
  semantics (lone surrogates/truncated pairs are malformed; counts are
  UTF-16 code units).
- UTF-8 simple (single-scalar) case folding on encoded input:
  `qwu_utf8_simple_casefold` and `qwu_utf8_simple_casefold_length` map each
  scalar through `qwu_simple_casefold_scalar` directly on UTF-8 (one scalar
  to one scalar; e.g. ẞ U+1E9E → ß U+00DF shrinks 3 bytes to 2; ß stays ß;
  ς → σ; not full folding, not normalized; same validation/failure/two-pass
  conventions as the other encoded converters). `qwu_utf16_simple_casefold`
  and `qwu_utf16_simple_casefold_length` are the UTF-16 counterparts (same
  simple folding; simple folding never changes the UTF-16 unit count since
  one scalar maps to one scalar; lone surrogates/truncated pairs are
  malformed; result is folded, not normalized).

## Segmentation (UAX #29 default rules)

All return segment counts, boundary counts (= segments + 1), or boundary
offsets; scalar values passed to UTF-32 entry points are not validated.

- Grapheme clusters: `qwu_grapheme_cluster_count` (UTF-32);
  `qwu_grapheme_cluster_count_utf8`, `qwu_grapheme_cluster_count_utf16`
  (encoded input, 0 for NULL/empty/malformed);
  `qwu_grapheme_boundaries` (UTF-32 scalar offsets),
  `qwu_grapheme_boundaries_utf8` (byte offsets),
  `qwu_grapheme_boundaries_utf16` (code-unit offsets). Boundary functions
  return the needed count; offsets are written only when `offsets != NULL`
  and `capacity` suffices (query mode otherwise), and malformed encoded
  input returns 0 without writing. `qwu_grapheme_cluster_index(scalars,
  count, scalar_index, &valid)` returns the 0-based cluster containing a
  scalar position; `scalar_index == count` maps to the cluster count; NULL
  with positive count or index > count sets `valid = 0` and returns 0.
  `qwu_utf8_grapheme_cluster_index` and
  `qwu_utf16_grapheme_cluster_index` are the encoded-input versions (byte /
  unit offset → containing cluster; mid-scalar/mid-pair offsets map to that
  scalar's cluster; offset == length → cluster count; malformed input or
  larger offset → 0 with `valid = 0`).
- Words: `qwu_word_boundary_count` (UTF-32) and `qwu_word_boundaries`
  (UTF-32 scalar offsets, same query/write convention);
  `qwu_word_segment_index(scalars, count, scalar_index, &valid)` returns the
  containing word-segment index (index == count → segment count).
- Sentences: `qwu_sentence_boundary_count` (UTF-32) and
  `qwu_sentence_boundaries` (UTF-32 scalar offsets, same convention);
  `qwu_sentence_segment_index` is the analogous segment-index lookup.
- Line breaking: `qwu_line_break_count(const uint32_t *scalars, size_t
  count)` and `qwu_line_break_offsets(scalars, count, offsets, capacity)`
  implement the default **UAX #14 rules LB1–LB31** for Unicode 18.0.0.
  Offsets are scalar positions after which a break is allowed (mandatory or
  optional), sorted ascending, excluding start of text and including end of
  text for non-empty input. Query mode with `offsets == NULL` or too-small
  capacity returns the needed count without writing. Covers LB15a/b/LB19a
  quotes, LB20a/LB21a Hebrew hyphen, LB25 numbers, LB28a Brahmic syllables,
  LB30 East_Asian_Width restrictions, LB30a RI pairing and LB30b emoji
  modifiers. Unassigned Extended_Pictographic scalars in U+1F000..U+1FAFF
  follow the official `XX_ExtPictUnassigned` class (XX→AL); U+1FC00..U+1FFFD
  keep ID. No allocation, locale, dictionary tailoring, hyphenation or
  width measurement. Encoded boundary offsets exist for grapheme clusters
  only; line, word and sentence boundaries are UTF-32 only.

## Encoding conversion, validation and sizing

- Scalar codecs: `qwu_utf8_decode_scalar`, `qwu_utf8_encode_scalar`,
  `qwu_utf16_decode_scalar`, `qwu_utf16_encode_scalar`.
- `qwu_utf8_scalar_length` / `qwu_utf16_scalar_length` return the encoded
  length (1..4 bytes / 1..2 units) of one scalar without an output buffer;
  0 for surrogates or values above U+10FFFF (same validity as the
  encoders).
- `qwu_is_scalar_value(scalar)`: 1 when the value is a Unicode scalar value
  (0x0000..0xD7FF or 0xE000..0x10FFFF; 1,112,064 values), 0 for surrogates
  and anything above 0x10FFFF — the same validity accepted by the encoders;
  not an assignment predicate (see `qwu_is_unassigned`).
- Whole-string converters without allocation:
  `qwu_utf8_to_utf32`, `qwu_utf32_to_utf8`, `qwu_utf16_to_utf32`,
  `qwu_utf32_to_utf16`, `qwu_utf8_to_utf16`, `qwu_utf16_to_utf8`. They
  validate the input (malformed UTF-8/UTF-16 or invalid scalar → 0, nothing
  written, `*out_count = 0`), require caller capacity, and have no query
  mode.
- Validity: `qwu_is_valid_utf8`, `qwu_is_valid_utf16` (1 valid, 0 invalid;
  empty is valid; NULL with positive length is invalid).
- Input sizing: `qwu_utf8_scalar_count`, `qwu_utf16_scalar_count`
  (number of decoded scalars; `int *valid` set to 1/0; returns 0 on
  invalid).
- Output sizing: `qwu_utf32_to_utf8_length`, `qwu_utf32_to_utf16_length`,
  `qwu_utf8_to_utf16_length`, `qwu_utf16_to_utf8_length` (number of
  output bytes/units; `int *valid` set to 1/0; 0 on invalid).
- Offset mapping: `qwu_utf8_scalar_offset`, `qwu_utf16_scalar_offset`
  (scalar index → byte/unit offset; index == scalar count yields length);
  `qwu_utf8_scalar_index_at_offset`, `qwu_utf16_scalar_index_at_offset`
  (encoded offset → index of the containing scalar; offset == length yields
  the scalar count; a mid-scalar/mid-surrogate offset maps to its scalar).
  Malformed input or out-of-range index/offset returns 0 with `valid = 0`.
- Random access: `qwu_utf8_scalar_at`, `qwu_utf16_scalar_at` (return 1 and
  write the scalar at a 0-based index; 0 and untouched output on out of
  range/malformed input; scalar may be NULL to query presence).

## Ligatures

- `qwu_expand_latin_ligature(scalar, &out_scalars, &out_count)` maps
  `FB00..FB06` to `ff`, `fi`, `fl`, `ffi`, `ffl`, `st` (where `FB05` and
  `FB06` both map to `st`). For a non-ligature it clears both outputs and
  returns 0. A NULL output pointer returns 0. Returned arrays are immutable
  static storage, owned by the library, valid for process lifetime.
- `qwu_is_latin_ligature_sequence(scalars, count)` accepts exactly count 2
  or 3 for `ff`, `fi`, `fl`, `ffi`, `ffl`, `st`.
- `qwu_is_arabic_ligature_sequence(scalars, count)` accepts exactly
  `U+0644 LAM` followed by one of `U+0627`, `U+0622`, `U+0623`, `U+0625`,
  `U+0649`. Other counts/inputs return 0.

## Compatibility notes

- The original 0.1 subset helpers (`qwu_is_combining`, `qwu_is_indic`,
  `qwu_is_prebase_matra`, `qwu_is_indic_base`, `qwu_bidi_class`) are kept
  unchanged alongside the newer full-property queries above; see their
  header comments/source tables for their exact legacy coverage.
- Struct-free ABI in the original sense, extended by appended functions and
  the public `QwuNumericValue` struct; enum values may be appended. Changing
  existing values or signatures requires a new ABI/version.

## Coverage and provenance

- Unicode 18.0.0 UCD-derived tables: General_Category, Script,
  Script_Extensions, Age, Bidi_Class, Bidi_Mirroring_Glyph, BidiBrackets,
  Vertical_Orientation, Grapheme/Word/Sentence/Line break properties,
  Indic_Conjunct_Break, emoji properties, normalization mappings and
  quick-check properties, case folding/case mapping, decimal/digit/numeric
  values, and Hex_Digit (from PropList).
- The UCD source files are not distributed with the package; generated
  static tables are compiled into `src/unicode.c`, and the evidence directory
  records each extraction/generation step.
- Earlier 0.1 extraction notes and known limits for the legacy helpers are
  retained in the header and evidence; the header remains the definitive
  reference for exact ranges and edge cases.
