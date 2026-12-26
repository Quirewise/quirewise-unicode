# Quirewise Unicode

Quirewise Unicode is the dependency-free C11 Unicode property and ligature
classification package of the Quirewise document stack. It is the first
extraction of the PDF complex-text character logic: whitespace, combining
marks, Indic base/pre-base classification, Default_Ignorable_Code_Point,
Bidi_Control, Variation_Selector, Join_Control, Noncharacter_Code_Point,
Pattern_White_Space, Ideographic, Unified_Ideograph, Hex_Digit,
ASCII_Hex_Digit, Dash, Hyphen, Quotation_Mark, Pattern_Syntax,
Sentence_Terminal, Terminal_Punctuation, Regional_Indicator, Deprecated,
Soft_Dotted, Extender, Prepended_Concatenation_Mark and
Modifier_Combining_Mark, Other_ID_Start, Other_ID_Continue, Other_Uppercase,
Other_Lowercase, Other_Default_Ignorable_Code_Point, Other_Grapheme_Extend,
Diacritic, Other_Math, Other_Alphabetic, the full derived Math property, the
full derived Cased, Uppercase, Lowercase, Case_Ignorable,
Changes_When_Casemapped, Changes_When_Lowercased, Changes_When_Uppercased,
Changes_When_Titlecased, Changes_When_Casefolded, ID_Start, ID_Continue,
XID_Start, XID_Continue, Alphabetic, Grapheme_Extend, Grapheme_Base,
Grapheme_Link, the Indic_Conjunct_Break (InCB), East_Asian_Width (EAW),
Grapheme_Cluster_Break (GCB), Sentence_Break (SB) and Hangul_Syllable_Type
(HST), Vertical_Orientation (vo) and Word_Break (WB) enum properties, a
documented bidi subset, bidi mirroring-pair/bracket lookup, and Latin/Arabic
ligature recognition.

**Version** `0.1.0`, ABI `1`, Apache-2.0 License. This is a
deliberately bounded property subset, not a complete Unicode implementation or
a 1.0 compatibility commitment.
Unicode-derived character property data and UCD conformance files carry the
Unicode License V3, reproduced in
[THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md) and installed with the package
documentation; the project's own code remains Apache-2.0.

## Boundaries

- No dependency on Quirewise Core, Types, Charset, PDF, IR, or any third-party
  library. Byte encodings remain in `quirewise-charset`.
- No allocation, file I/O, mutable global state, or external code. The range
  tables were self-authored for this project from Unicode character
  properties; `qwu_bidi_mirror` uses a 219-pair table derived from the public
  Unicode 18.0.0 `BidiMirroring.txt` data and `qwu_bidi_bracket` uses a
  65-pair table derived from the public Unicode 18.0.0 `BidiBrackets.txt`
  data; `qwu_is_default_ignorable` uses 17 merged inclusive ranges (27
  listed ranges, 4174 scalar values) derived from the public Unicode 18.0.0
  `DerivedCoreProperties.txt` property `Default_Ignorable_Code_Point`
  data; `qwu_is_bidi_control` and `qwu_is_variation_selector` use the
  4-range tables (12 and 260 scalars, Unicode 18.0.0 `PropList.txt`
  properties `Bidi_Control` and `Variation_Selector`; provenance in
  `src/unicode.c`); `qwu_is_join_control` (U+200C..200D) and
  `qwu_is_noncharacter` (18 ranges, 66 scalars) use the same 18.0.0
  `PropList.txt` (`Join_Control`, `Noncharacter_Code_Point`). That file's
  `White_Space` property (11 ranges, 25 scalars) was checked to be identical
  to the existing self-authored `k_whitespace` table; `qwu_is_whitespace` is
  unchanged. `qwu_is_pattern_white_space` adds `Pattern_White_Space`
  (6 ranges, 11 scalars) from the same file — a deliberately different set
  (U+200E/U+200F are in it but not in White_Space; U+00A0/U+1680/U+2000..200A/
  U+202F/U+205F/U+3000 are White_Space but not Pattern_White_Space). The
  same file's `Ideographic` property backs `qwu_is_ideographic`
  (26 ranges, 123,244 scalars: CJK ideographs/extensions and compatibility
  ideographs, ideographic marks and Khitan/Tangut/Nushu ideographs; this is
  not `Unified_Ideograph`). `qwu_is_unified_ideograph` adds `Unified_Ideograph`
  (16 ranges, 101,997 scalars — assigned CJK unified ideographs and
  extensions A–I) from the same file; it is a strict subset of
  `qwu_is_ideographic`. `qwu_is_hex_digit` (6 ranges, 44 scalars: ASCII and
  fullwidth 0-9/A-F/a-f) and `qwu_is_ascii_hex_digit` (3 ranges, 22 ASCII
  scalars; a strict subset) use the same 18.0.0 `PropList.txt`
  (`Hex_Digit`, `ASCII_Hex_Digit`); `qwu_is_dash` (24 ranges, 31 scalars)
  and `qwu_is_hyphen` (10 ranges, 11 scalars) use the same file's `Dash` and
  `Hyphen` (overlapping sets, neither contains the other).
  `qwu_is_quotation_mark` uses the same file's `Quotation_Mark` (28 ranges,
  30 scalars; a pure code-point property, not quote-pairing/direction data).
  `qwu_is_pattern_syntax` adds `Pattern_Syntax` (259 ranges, 2,760 scalars:
  ASCII punctuation/symbols except U+005F `_`, plus non-ASCII symbols,
  punctuation, operators and brackets) from the same file.
  `qwu_is_sentence_terminal` adds `Sentence_Terminal` (89 ranges, 172
  scalars: ASCII `!`, `.`, `?` plus dandas, script full stops and other
  terminators) from the same file.
  `qwu_is_terminal_punctuation` adds `Terminal_Punctuation` (117 ranges, 293
  scalars: ASCII `!`, `,`, `.`, `:`, `;`, `?` plus dandas, full stops and
  script-specific terminators) from the same file.
  `qwu_is_regional_indicator` (1 range, 26 scalars U+1F1E6..1F1FF) and
  `qwu_is_deprecated` (9 ranges, 15 scalars) use the same file's
  `Regional_Indicator` and `Deprecated`.
  `qwu_is_soft_dotted` adds `Soft_Dotted` (36 ranges, 54 scalars: `i`, `j`
  and dotted-letter forms such as U+012F, U+0249, U+2148..2149,
  U+1D422..1D423, U+1E068) from the same file; not case mapping.
  `qwu_is_extender` adds `Extender` (44 ranges, 63 scalars, no ASCII
  member: U+00B7, U+02D0..02D1, U+0640, U+3005, U+3031..3035, U+FF70,
  U+1E944..1E946, ...) from the same file; not grapheme segmentation.
  `qwu_is_prepended_concatenation_mark` (7 ranges, 13 scalars: U+0600..0605,
  U+06DD, U+070F, U+0890..0891, U+08E2, U+110BD, U+110CD) and
  `qwu_is_modifier_combining_mark` (12 ranges, 17 scalars: U+0654..0655,
  U+0658, U+06DC, U+06E3, U+06E7..06E8, U+08CA..08CB, U+08CD..08CF, U+08D3,
  U+08F3, U+10EF4, U+10EF6, U+10EF9) use the same file's properties of the
  same names; the two sets are disjoint.
  `qwu_is_other_id_start` (4 ranges, 6 scalars: U+1885..1886, U+2118,
  U+212E, U+309B..309C) and `qwu_is_other_id_continue` (7 ranges, 16
  scalars: U+00B7, U+0387, U+1369..1371, U+19DA, U+200C..200D, U+30FB,
  U+FF65) are only the PropList **exception lists** that
  DerivedCoreProperties adds to ID_Start/ID_Continue — they are not the
  full ID_Start/XID_Start/ID_Continue/XID_Continue properties.
  `qwu_is_other_uppercase` (5 ranges, 120 scalars: U+2160..216F,
  U+24B6..24CF, U+1F130..1F149, U+1F150..1F169, U+1F170..1F189) and
  `qwu_is_other_lowercase` (31 ranges, 374 scalars: U+00AA, U+00BA, ...,
  U+1DFCD..1DFFF, U+1E030..1E06D) use the same file's `Other_Uppercase` and
  `Other_Lowercase`, which are the DerivedCoreProperties **exception lists**
  added to Uppercase/Lowercase — not the full properties and not case
  mapping; neither has an ASCII member.
  `qwu_is_other_default_ignorable_code_point` uses the same file's
  `Other_Default_Ignorable_Code_Point` (11 ranges, 3,776 scalars: U+034F,
  U+115F..1160, U+17B4..17B5, U+2065, U+3164, U+FFA0, U+FFF0..FFF8,
  U+E0000, U+E0002..E001F, U+E0080..E00FF, U+E01F0..E0FFF). It is only the
  PropList "Other_" list that DerivedCoreProperties folds into
  Default_Ignorable_Code_Point, **not** the full derived property
  (`qwu_is_default_ignorable` remains the full query; U+00AD is derived-only
  and not in this list).
  `qwu_is_other_grapheme_extend` uses the same file's `Other_Grapheme_Extend`
  (52 ranges, 166 scalars, no ASCII member: U+09BE, U+09D7, ..., U+1D165..
  1D166, U+1D16D..1D172, U+1D250..1D252, U+1D280..1D281, U+E0020..E007F):
  only the "Other_" exception list that DerivedCoreProperties folds into
  `Grapheme_Extend`, not the full Grapheme_Extend property and not UAX #29
  segmentation.
  `qwu_is_diacritic` uses the same file's `Diacritic` (274 ranges, 1,334
  scalars; ASCII members are exactly U+005E '^' and U+0060 '`'; combining/
  spacing marks such as U+0300..034E, U+05B4, U+064B..0652, U+3099..309A,
  U+1D167..1D169, U+1E944..1E946): pure code-point property, not canonical
  combining class, normalization, segmentation or rendering.
  `qwu_is_other_math` uses the same file's `Other_Math` (178 ranges, 1,379
  scalars; the only ASCII member is U+005E '^'; the rest are math symbols
  and math alphanumerics such as U+03D0..03D2, U+2061..2064, U+2102,
  U+2145..2149, U+25A0..25A1, U+27E8..27E9, U+1D400..1D454, U+1D7CE..1D7FF,
  U+1EE00..1EEBB): the "Other_" exception list folded into Math by
  DerivedCoreProperties, not the full Math property and not math parsing.
  `qwu_is_other_alphabetic` uses the same file's `Other_Alphabetic` (434
  ranges, 1,520 scalars, no ASCII member: U+0345, U+0363..036F,
  U+05B0..05BD, U+064B..0657, U+0659..065F, U+0903, U+093E..0940, ...,
  U+1E000..1E006, U+1E947, U+1F130..1F149, U+1F150..1F169, U+1F170..1F189):
  only the "Other_" exception list folded into Alphabetic by
  DerivedCoreProperties, not the full Alphabetic property. It overlaps the
  Other_Uppercase/Other_Lowercase exception lists (e.g. U+1F130, U+0345).
  `qwu_is_math` is the **full derived `Math` property** from
  `DerivedCoreProperties.txt` (247 listed ranges merged into 145 contiguous
  inclusive ranges, 2,384 scalars; ASCII members exactly `+ < = > ^ | ~`;
  the rest includes the Other_Math set plus Math-category symbols such as
  U+00AC, U+00B1, U+00D7, U+00F7, U+03F6, U+2190..21A7, U+27C0..27FF,
  U+2900..2AFF, U+FF0B, U+1D400..1D454, U+1D7CE..1D7FF). Pure code-point
  property; not math parsing, evaluation or rendering.
  `qwu_is_cased` is the **full derived `Cased` property** from
  `DerivedCoreProperties.txt` (180 listed ranges merged into 163 contiguous
  inclusive ranges, 4,797 scalars; ASCII members exactly A-Z and a-z, 52
  characters; also U+00AA, U+00B5, U+00C0..00D6, U+00F8..01BA,
  U+1E900..1E943, U+1F130..1F149, ...). It includes the Lowercase/Uppercase/
  Lt categories and the Other_ exception sets; not a case mapping or a
  linguistic casing rule.
  `qwu_is_uppercase` is the **full derived `Uppercase` property** from
  `DerivedCoreProperties.txt` (678 listed ranges, 2,026 scalars; ASCII
  members exactly A-Z, 26 characters; also U+00C0..00D6, U+00D8..00DE,
  U+0100, U+0102, ..., U+0130, U+01C4, U+1E900..1E921, U+1F130..1F149,
  ...). It includes Other_Uppercase but is wider; not Cased (U+0131 and
  U+00DF are Cased but not Uppercase) and not a case mapping.
  `qwu_is_lowercase` is the **full derived `Lowercase` property** from
  `DerivedCoreProperties.txt` (711 listed ranges merged into 696 contiguous
  ranges, 2,740 scalars; ASCII members exactly a-z, 26 characters; also
  U+00AA, U+00B5, U+00BA, U+00DF..00F6, U+00F8..00FF, U+0101, U+0103, ...,
  U+1DFCD..1DFFF, U+1E030..1E06D, U+1E922..1E943). It includes
  Other_Lowercase but is wider; not Uppercase and not a case mapping
  (U+0130 is Uppercase=1 but Lowercase=0; U+0131 is Lowercase=1 but
  Uppercase=0; both are Cased).
  `qwu_is_case_ignorable` is the **full derived `Case_Ignorable` property**
  from `DerivedCoreProperties.txt` (524 listed ranges merged into 468
  contiguous ranges, 2,890 scalars; ASCII members exactly `'`, `.`, `:`, `^`,
  `` ` `` — U+0027, U+002E, U+003A, U+005E, U+0060; also U+00A8, U+00AD,
  U+00AF, U+00B4, U+00B7..00B8, U+02B0..036F, ..., U+200B..200F, ...,
  U+1E944..1E94B, U+1F3FB..1F3FF, U+E0001, U+E0020..E007F,
  U+E0100..E01EF). It partly overlaps Other_Grapheme_Extend (U+200C is both,
  U+200D is only here); not a case mapping or an ignorable-text stripping
  rule.
  `qwu_is_changes_when_casemapped` is the **full derived
  `Changes_When_Casemapped` property** from `DerivedCoreProperties.txt`
  (142 listed ranges, 3,078 scalars; ASCII members exactly A-Z and a-z, 52
  characters; also U+00B5, U+00C0..00D6, U+00D8..00F6, U+00F8..0137,
  U+0139..018C, U+018E..01A9, ..., U+1DF95, U+1E900..1E943). It only says
  that a lowercase/uppercase/titlecase mapping differs — it returns no
  mapping; Cased does not imply it (U+00AA and U+1F130 are Cased=1 but here
  0; U+00DF is here and Lowercase=1 while Uppercase=0).
  `qwu_is_changes_when_lowercased` is the **full derived
  `Changes_When_Lowercased` property** from `DerivedCoreProperties.txt`
  (636 listed ranges, 1,508 scalars; ASCII members exactly A-Z, 26
  characters; also U+00C0..00D6, U+00D8..00DE, U+0100, U+0102, U+0104, ...,
  U+0130, U+01C4, U+01C5, ..., U+1DF72..1DF7E, U+1E900..1E921). It only says
  the lowercase mapping differs and returns no mapping; not all Cased
  characters are here (U+00DF, U+0061, U+1F130 are Cased=1 but here 0;
  U+0131 is Lowercase=1 but here 0).
  `qwu_is_changes_when_uppercased` is the **full derived
  `Changes_When_Uppercased` property** from `DerivedCoreProperties.txt`
  (653 listed ranges, 1,601 scalars; ASCII members exactly a-z, 26
  characters; also U+00B5, U+00DF..00F6, U+00F8..00FF, U+0101, U+0103, ...,
  U+0131, U+01C5, ..., U+0345, U+1DF75..1DF7F, U+1DF95, U+1E922..1E943).
  It only says the uppercase mapping differs and returns no mapping; not
  all Cased characters are here (U+0041 and U+1F130 are Cased=1 but here 0;
  U+0130 is Uppercase=1 but here 0; U+00DF and U+00B5 are here 1 while
  Uppercase=0).
  `qwu_is_changes_when_titlecased` is the **full derived
  `Changes_When_Titlecased` property** from `DerivedCoreProperties.txt`
  (652 listed ranges, 1,528 scalars; ASCII members exactly a-z, 26
  characters; also U+00B5, U+00DF..00F6, U+00F8..00FF, U+0101, U+0103, ...,
  U+0131, U+01C4, U+01C6, ..., U+0345, U+1DF75..1DF7F, U+1DF95,
  U+1E922..1E943). It only says the titlecase mapping differs and returns
  no mapping; not all Cased characters are here (U+0041, U+01C5 and
  U+1F130 are Cased=1 but here 0; U+01C5 is the titlecase letter Dž and
  maps to itself; U+0130 is Uppercase=1 but here 0; U+00DF is here 1 while
  Uppercase=0).
  `qwu_is_changes_when_casefolded` is the **full derived
  `Changes_When_Casefolded` property** from `DerivedCoreProperties.txt`
  (649 listed ranges, 1,582 scalars; ASCII members exactly A-Z, 26
  characters; also U+00B5, U+00C0..00D6, U+00D8..00DF, U+0100, U+0102, ...,
  U+0130, U+01C4, U+01C5, ..., U+1DF74..1DF7E, U+1DF95, U+1E900..1E921).
  It only says the full case folding differs and returns no folding
  mapping; not all Cased characters are here (U+0061, U+0131, U+00AA and
  U+1F130 are Cased=1 but here 0; U+00DF folds to "ss"; U+212A Kelvin sign
  and U+2126 Ohm sign are here 1).
  `qwu_is_id_start` is the **full derived `ID_Start` property** from
  `DerivedCoreProperties.txt` (789 listed ranges merged into 695 contiguous
  ranges, 158,739 scalars; ASCII members exactly A-Z and a-z, 52
  characters; U+005F underscore and ASCII digits are 0; also U+00AA, U+00B5,
  U+00BA, U+00C0..00D6, U+00D8..00F6, U+00F8..02C1, ..., U+1EEAB..1EEBB,
  U+20000..2A6DF, U+30000..3134A, U+31350..33479, U+3D000..3FC3F). It is
  wider than Other_ID_Start (unchanged); pure code-point property — not an
  identifier validation routine, not XID_Start and not ID_Continue.
  `qwu_is_id_continue` is the **full derived `ID_Continue` property** from
  `DerivedCoreProperties.txt` (1,437 listed ranges merged into 814
  contiguous ranges, 162,100 scalars; ASCII members exactly 0-9, A-Z,
  underscore and a-z, 63 characters; also U+00AA, U+00B5, U+00B7, U+00BA,
  U+0300, U+0345, U+200C/U+200D, U+FE33, U+30000..3134A, U+31350..33479,
  U+3D000..3FC3F, U+E0100..E01EF). It is wider than ID_Start (U+00B7,
  U+0300, U+0345, U+200C/U+200D, U+FE33 and variation selectors are here
  but not ID_Start); pure code-point property — not an identifier
  validation routine and not XID_Continue.
  `qwu_is_xid_start` is the **full derived `XID_Start` property** from
  `DerivedCoreProperties.txt` (792 listed ranges merged into 702 contiguous
  ranges, 158,716 scalars; ASCII members exactly A-Z and a-z, 52
  characters; also U+00AA, U+00B5, U+00BA, U+00C0..00D6, U+00D8..00F6, ...,
  U+30000..3134A, U+31350..33479, U+3D000..3FC3F). It is a strict subset of
  ID_Start: 23
  ID_Start members are excluded (U+037A, U+0E33, U+0EB3, U+309B, U+309C,
  U+FC5E..FC63, U+FDFA, U+FDFB, U+FE70, U+FE72, U+FE74, U+FE76, U+FE78,
  U+FE7A, U+FE7C, U+FE7E, U+FF9E, U+FF9F) and none is added. Pure
  code-point property — not identifier validation and not XID_Continue.
  `qwu_is_xid_continue` is the **full derived `XID_Continue` property** from
  `DerivedCoreProperties.txt` (1,441 listed ranges merged into 821
  contiguous ranges, 162,081 scalars; ASCII members exactly 0-9, A-Z,
  underscore and a-z, 63 characters; also U+00AA, U+00B5, U+00B7, U+00BA,
  U+0300, U+0345, U+200C/U+200D, U+0E33, U+0EB3, U+FF9E, U+FF9F,
  U+30000..3134A, U+31350..33479, U+3D000..3FC3F, U+E0100..E01EF). It is
  wider than XID_Start (digits, underscore, U+00B7, U+0300, U+0345,
  U+200C/U+200D and variation selectors are here but not there) and a
  strict subset of ID_Continue: 19 ID_Continue members are excluded
  (U+037A, U+309B, U+309C, U+FC5E..FC63, U+FDFA, U+FDFB, U+FE70, U+FE72,
  U+FE74, U+FE76, U+FE78, U+FE7A, U+FE7C, U+FE7E) and none is added. Pure
  code-point property — not an identifier validation routine and not
  normalization.
  `qwu_is_alphabetic` is the **full derived `Alphabetic` property** from
  `DerivedCoreProperties.txt` (1,220 listed ranges merged into 775
  contiguous ranges, 160,254 scalars; ASCII members exactly A-Z and a-z,
  52 characters; ASCII underscore/digits are 0). It is much wider than
  Other_Alphabetic (unchanged): includes all letters plus Other_Alphabetic
  marks and numbers — U+00AA, U+00B5, U+00BA, U+00C0..00D6, ..., U+0345
  (combining, ID_Start=0), U+05B0, U+2160 (Roman numeral), U+24B6 (circled
  A), U+1F130, U+3005, U+30000..3134A, U+31350..33479, U+3D000..3FC3F;
  U+1F1E6 is Alphabetic=0. Pure code-point property — not a general
  letter/digit classification API.
  `qwu_is_grapheme_extend` is the **full derived `Grapheme_Extend` property**
  from `DerivedCoreProperties.txt` (425 listed ranges merged into 389
  contiguous ranges, 2,269 scalars). It has **no ASCII members** (all
  U+0000..007F are 0); members include U+0300..036F, U+0483..0489,
  U+0591..05BD, ..., U+094D (virama), U+0345, U+05B0, ..., U+200C (ZWNJ;
  also Other_Grapheme_Extend=1), tag characters U+E0020..E007F and
  variation selectors U+E0100..E01EF. U+200D (ZWJ) is 0 here while
  Case_Ignorable=1; U+093B, the emoji skin-tone modifiers
  U+1F3FB..1F3FF and U+1F1E6 are 0. Pure code-point property — not
  grapheme cluster segmentation.
  `qwu_is_grapheme_base` is the **full derived `Grapheme_Base` property**
  from `DerivedCoreProperties.txt` (1,819 listed ranges merged into 910
  contiguous ranges, 170,464 scalars; ASCII members exactly U+0020..007E,
  95 printable characters; ASCII controls and U+007F are 0). Roughly the
  complement of Grapheme_Extend at code-point level: U+00AD, U+0300,
  U+200B..U+200D, U+E0020 and U+E0100 are not base; U+1F1E6
  (Regional_Indicator=1) and the skin-tone modifier U+1F3FB are base
  (Grapheme_Extend=0 for the latter). Other members include U+00A0..00AC,
  U+00AE..02FF, U+0370..0377, U+037A..037F, ..., U+2160, U+3000, ...,
  U+1FB94..1FBFA, U+20000..2A6DF, U+30000..3134A, U+31350..33479,
  U+3D000..3FC3F. Pure code-point property — not grapheme cluster
  segmentation.
  `qwu_is_grapheme_link` is the derived **`Grapheme_Link` property** from
  `DerivedCoreProperties.txt` (64 listed ranges merged into 58 contiguous
  ranges, 69 virama-like scalars; no ASCII members). Members are U+094D,
  U+09CD, U+0A4D, U+0ACD, U+0B4D, U+0BCD, U+0C4D, U+0CCD, U+0D3B..0D3C,
  U+0D4D, U+0DCA, ..., U+A806, ..., U+10A3F, U+11046, ..., U+11F41..11F42,
  U+1612F. It is a subset of Grapheme_Extend (U+094D is in both; U+0300
  and U+200C are Extend-only). This property is deprecated by Unicode for
  grapheme segmentation in favour of Indic_Conjunct_Break (see below); pure
  code-point predicate — not a conjunct or grapheme-break rule.
  `qwu_indic_conjunct_break` returns the single-valued **`Indic_Conjunct_Break`
  (InCB)** enum from `DerivedCoreProperties.txt` (`QwuIndicConjunctBreak`:
  `QWU_INCB_NONE`, `QWU_INCB_LINKER`, `QWU_INCB_CONSONANT`,
  `QWU_INCB_EXTEND`; 3,190 scalars total). Linker: 22 ranges / 23 scalars
  (viramas U+094D, U+09CD, ..., U+1CF5..1CF6, ..., U+11F42; also
  Grapheme_Link=1). Consonant: 78 ranges / 913 scalars (U+0915..0939,
  ..., U+11F12..11F33). Extend: 415 listed ranges merged into 383 /
  2,254 scalars (U+0300..036F, U+0345, U+093C, U+200D, U+1F3FB..1F3FF,
  U+E0020..E007F, U+E0100..E01EF). None for all other scalars, including
  all ASCII, U+093B, U+093E, U+1F1E6 and U+200C. InCB Extend differs from
  Grapheme_Extend: U+200D and U+1F3FB..1F3FF are InCB Extend only;
  U+200C is Grapheme_Extend only. Pure code-point values — not grapheme
  cluster or conjunct segmentation.
  `qwu_east_asian_width` returns the single-valued **`East_Asian_Width`**
  enum from `EastAsianWidth.txt` (`QwuEastAsianWidth`: `QWU_EAW_N = 0`,
  `QWU_EAW_A = 1`, `QWU_EAW_F = 2`, `QWU_EAW_H = 3`, `QWU_EAW_NA = 4`,
  `QWU_EAW_W = 5`). Totals over 1,114,112 scalars: Neutral **791,273**
  (34,387 explicitly listed + 756,886 unlisted defaults), Ambiguous
  **138,739** (179 merged ranges of 198 listed), Fullwidth **104** (3
  ranges: U+3000, U+FF01..FF60, U+FFE0..FFE6), Halfwidth **123** (7 ranges,
  e.g. U+20A9, U+FF61..FFBE), Narrow **111** (7 ranges, e.g. ASCII
  U+0020..007E, U+00A2..00A3, U+00AC, U+00AF, U+27E6..27ED), Wide
  **183,762** (125 ranges, e.g. U+1100..115F, U+4E00..9FFF, U+1F300..,
  U+20000..2FFFD, U+30000..3FFFD). ASCII: Narrow for 95 printable
  characters, Neutral for 33 controls. Unlisted scalars such as U+0378,
  U+10FFFF default to Neutral; U+E0100, U+F0000..FFFFD, U+100000..10FFFD
  are Ambiguous; U+1F1E6 and U+E0001 are Neutral; U+1F600 is Wide. Pure
  code-point values — not line breaking and not a terminal cell-width
  policy.
  `qwu_grapheme_cluster_break` returns the single-valued
  **`Grapheme_Cluster_Break` (GCB)** enum from
  `auxiliary/GraphemeBreakProperty.txt` (`QwuGraphemeClusterBreak`:
  `QWU_GCB_OTHER = 0`, `CR = 1`, `LF = 2`, `CONTROL = 3`, `EXTEND = 4`,
  `ZWJ = 5`, `REGIONAL_INDICATOR = 6`, `PREPEND = 7`, `SPACING_MARK = 8`,
  `L = 9`, `V = 10`, `T = 11`, `LV = 12`, `LVT = 13`). `@missing` default is
  Other. Listed records cover 18,138 scalars in 1,392 merged ranges; Other
  covers the remaining **1,095,974** of 1,114,112. Counts: CR 1 (000D),
  LF 1 (000A), Control 3,893 (19 ranges: 0000..0009, 000B..000C,
  000E..001F, 007F..009F, 00AD, 061C, ..., E0000..E001F, E0080..E00FF,
  E01F0..E0FFF), Extend 2,274 (390 ranges: 0300..036F, 0483..0489, ...,
  200C, 1F3FB..1F3FF, E0020..E007F, E0100..E01EF), ZWJ 1 (200D),
  Regional_Indicator 26 (1F1E6..1F1FF), Prepend 27 (15 ranges: 0600..0605,
  06DD, ..., 11F02), SpacingMark 381 (158 ranges: 0903, 093B, 093E..0940,
  ...), L 125 (1100..115F, A960..A97C), V 100 (1160..11A7, D7B0..D7C6,
  16D63, 16D67..16D6A), T 137 (11A8..11FF, D7CB..D7FB), LV 399 (AC00,
  AC1C, ...), LVT 10,773 (399 ranges: AC01..AC1B, AC1D..AC37, ...). ASCII:
  LF 1, CR 1, Control 31, Other 95. Pure code-point values — not the
  pairwise UAX #29 break rules and not cluster segmentation.
  `qwu_sentence_break` returns the single-valued **`Sentence_Break` (SB)**
  enum from `auxiliary/SentenceBreakProperty.txt` (`QwuSentenceBreak`:
  `QWU_SBP_OTHER = 0`, `ATERM = 1`, `CR = 2`, `CLOSE = 3`, `EXTEND = 4`,
  `FORMAT = 5`, `LF = 6`, `LOWER = 7`, `NUMERIC = 8`, `OLETTER = 9`,
  `SCONTINUE = 10`, `STERM = 11`, `SEP = 12`, `SP = 13`, `UPPER = 14`).
  `@missing` default is Other. Listed records cover **162,813 scalars in
  2,549 merged ranges**; Other covers the remaining **951,299** of
  1,114,112. Counts: ATERM 4 (002E, 2024, FE52, FF0E), CR 1, CLOSE 197
  (46 ranges: 0022, 0027..0029, ..., 1F676..1F678), EXTEND 2,680 (336:
  0300..036F, ..., E0020..E007F, E0100..E01EF), FORMAT 60 (15: 00AD, 061C,
  ..., E0001), LF 1, LOWER 2,693 (694: 0061..007A, 00AA, ..., 1E922..1E943),
  NUMERIC 785 (79: 0030..0039, ..., 1FBF0..1FBF9), OLETTER 154,159 (578:
  01BB, 01C0..01C3, ..., 31350..33479, 3D000..3FC3F), SCONTINUE 31 (20:
  002C..002D, 003A..003B, ..., FF64), STERM 168 (85: 0021, 003F, ...,
  1DA88), SEP 3 (0085, 2028..2029), SP 20 (9: 0009, 000B..000C, ..., 3000),
  UPPER 2,011 (679: 0041..005A, ..., 1F170..1F189). ASCII: ATERM 1, CR 1,
  CLOSE 8, LF 1, LOWER 26, NUMERIC 10, SCONTINUE 4, STERM 2, SP 4,
  UPPER 26, OTHER 45. Pure code-point values — not UAX #29 sentence
  boundary rules and not sentence segmentation.
  `qwu_hangul_syllable_type` returns the single-valued
  **`Hangul_Syllable_Type` (HST)** enum from `HangulSyllableType.txt`
  (`QwuHangulSyllableType`: `QWU_HST_NA = 0`, `L = 1`, `LV = 2`, `LVT = 3`,
  `T = 4`, `V = 5`). `@missing` default is Not_Applicable. No ASCII members.
  Listed records cover **11,529 scalars in 804 merged ranges**: L 125
  (1100..115F, A960..A97C), V 95 (1160..11A7, D7B0..D7C6), T 137
  (11A8..11FF, D7CB..D7FB), LV 399 (AC00, AC1C, ..., D788), LVT 10,773
  (399 ranges: AC01..AC1B, AC1D..AC37, ..., D789..D7A3); the remaining
  **1,102,583** scalars are NA (default, e.g. U+0041, U+10FFFF). Pure
  code-point values — not syllable composition/decomposition and not
  UAX #29 boundary rules.
  Two small algorithmic helpers cover the **Hangul syllable arithmetic**
  (Unicode Standard, Hangul Syllable Composition — the arithmetic NFC/NFD
  use for modern jamo): `qwu_hangul_compose(uint32_t first, uint32_t second)`
  returns `0xAC00 + ((L - 0x1100) * 21 + (V - 0x1161)) * 28` for L
  U+1100..U+1112 + V U+1161..U+1175 (19×21 = 399 LV syllables), or
  `LV + (T - 0x11A7)` for an LV syllable + T U+11A8..U+11C2 (399×27 =
  10,773 LVT syllables); any other pair returns 0 (e.g. U+A960 extended L,
  TBase U+11A7 as second, LVT+T, LV+V). `qwu_hangul_decompose(uint32_t
  syllable, uint32_t out[3])` writes canonical L, V (and T for LVT) for
  U+AC00..U+D7A3, returns 2 for LV (out[2] not written), 3 for LVT, 0 for
  non-syllables or NULL out. Pure arithmetic; **not** full NFC/NFD or
  normalization (no combining-mark canonical ordering or composition).
  `qwu_canonical_combining_class(uint32_t scalar)` returns the
  **`Canonical_Combining_Class` (ccc)** (UAX #44, `UnicodeData.txt` field 3)
  as a `uint8_t`: 1,002 scalars have a non-zero class in 55 distinct values
  (1..240, max 240), merged into 422 ranges in a sorted table; all other
  scalars return 0 (1,113,110 of 1,114,112 scalars in U+0000..U+10FFFF,
  including all ASCII and U+110000). Examples: U+0300/U+0301/U+20D0 → 230,
  U+0315 → 232, U+0321/U+0322 → 202, U+0334/U+1D167 → 1, U+05B0 → 10,
  U+093C → 7, U+094D → 9, U+3099/U+309A → 8, U+0F71 → 129, U+0F72 → 130.
  Pure data lookup (binary search); canonical ordering/composition is not
  implemented by this query.
  `qwu_canonical_order(uint32_t *scalars, size_t count)` applies the
  **UAX #15 Canonical Ordering Algorithm (D109)** to one scalar sequence in
  place: each maximal run of scalars with non-zero ccc is stably insertion
  sorted into ascending ccc order (e.g. `0315(232) 0300(230) 0321(202)` →
  `0321 0300 0315`); scalars with ccc = 0 are never moved or crossed
  (`0301 0300 20D0 0041 0334…` keeps 0301/0300/20D0 before 0041); equal
  ccc keeps relative order; NULL and count < 2 are no-ops. Ordering only —
  no decomposition, composition, quick check or allocation.
  `qwu_canonical_decompose(uint32_t scalar, uint32_t *out, size_t capacity)`
  writes the **full canonical decomposition** of one scalar and returns the
  number of scalars written (**1..4**), or 0 when `out` is NULL or
  `capacity` is too small (nothing is written then). It expands the **2,081
  canonical mappings** of `UnicodeData.txt` field 5 recursively (1,035
  single-scalar and 1,046 two-scalar mappings; compatibility mappings such
  as U+FB01 are not applied) and the Hangul syllables U+AC00..U+D7A3
  arithmetically: **13,253 scalars** have a multi-scalar full decomposition
  — 1,194 of length 2, 11,006 of length 3 and 36 of length 4; 1,017
  mapped scalars yield a single different scalar (e.g. U+2126 → U+03A9),
  and all other scalars (1,100,859) return themselves unchanged. Examples:
  U+00C0 → `0041 0300`; U+212B → `0041 030A` (recursive through U+00C5);
  U+1E0A → `0044 0307`; U+1F82 → `03B1 0313 0300 0345`; U+0344 →
  `0308 0301`; U+0F73 → `0F71 0F72`; U+AC00 → `1100 1161`; U+AC01 →
  `1100 1161 11A8`. Output is not reordered here (pass it to
  `qwu_canonical_order`). Canonical decomposition only — not full NFD of a
  string, no composition, quick check, normalization form or compatibility
  decomposition.
  `qwu_nfd_normalize(const uint32_t *scalars, size_t count, uint32_t *out,
  size_t capacity)` performs **string-level NFD**: each input scalar's full
  canonical decomposition (as by `qwu_canonical_decompose`) is appended and
  then `qwu_canonical_order` is applied to the whole output; the number of
  scalars written is returned. It returns 0 and writes nothing when
  `count == 0`, `scalars == NULL`, `out == NULL`, or `capacity` is smaller
  than the required length (two passes: length first; output length is at
  most `4 * count`). Examples: `00C0 0315 0321` → `0041 0321 0300 0315`;
  `1E0A 0323` → `0044 0323 0307`; `212B FB01 AC01 1F82` → `0041 030A FB01
  1100 1161 11A8 03B1 0313 0300 0345` (compatibility mapping of U+FB01 is
  not applied); starters (ccc = 0) block ordering across them. Canonical
  NFD only: no compatibility decomposition, no composition, no quick check,
  no NFC/NFKC/NFKD, no allocation; input is UTF-32 scalars only and scalar
  values are not validated.
  `qwu_nfc_normalize(const uint32_t *scalars, size_t count, uint32_t *out,
  size_t capacity)` performs **string-level NFC**: it first normalizes to
  NFD with `qwu_nfd_normalize` (same 0-without-writing behaviour for empty
  input, NULL pointers or insufficient capacity), then applies canonical
  composition in place: **961 primary composite pairs** (from the 1,046
  canonical two-scalar mappings minus the 85 pairs excluded by
  `DerivedNormalizationProps.txt` `Full_Composition_Exclusion`) plus Hangul
  L+V and LV+T arithmetic. A mark composes with the current starter only
  when the intervening class does not block it (`lastClass < chClass` or
  `lastClass == 0`); ccc = 0 scalars become new starters. Returns the NFC
  length. Examples: `0061 0315 0301` → `00E1 0315`; `1E0A 0323` →
  `1E0C 0307`; `0958` → `0915 093C` (composition exclusion);
  `0061 0301 0300` → `00E1 0300` (equal-ccc blocking); `0061 0300 0062
  0301` → `00E0 0062 0301` (new starter); `1100 1161 11A8` → `AC01`
  (Hangul composition); `212B` → `00C5` (singleton); `FB01` → `FB01`
  (compatibility not applied). Single-scalar NFC differs from the scalar
  for 1,120 scalars. Canonical NFC only: no compatibility decomposition,
  no NFKC/NFKD, no quick check, no allocation; UTF-32 scalars only.
  `qwu_nfkd_normalize(const uint32_t *scalars, size_t count, uint32_t *out,
  size_t capacity)` performs **string-level NFKD**: each input scalar is
  expanded by the full compatibility decomposition — **3,901 compatibility
  mappings** (`<tag>` entries of `UnicodeData.txt` field 5, stored as
  `k_compat_index[]` pointing into `k_compat_data[]`), the 2,081 canonical
  mappings, and Hangul arithmetic, recursively — then the whole output is
  canonically ordered. It returns the number of scalars written, or 0
  without writing for empty input, NULL pointers or capacity smaller than
  the needed length (two passes; max 18 scalars per scalar, from U+FDFA).
  Examples: U+00A0 → `0020`; U+FB01 → `0066 0069`; U+2460 → `0031`;
  U+FF21 → `0041`; U+FDFA → 18 Arabic scalars; U+00C0 → `0041 0300`;
  U+212B → `0041 030A`; U+AC01 → `1100 1161 11A8`; `0066 0315 0301` →
  `0066 0301 0315`; `00C0 0315 0321` → `0041 0321 0300 0315`.
  Single-scalar NFKD differs from the input for 17,154 scalars.
  **NFKD only**: no composition (no NFKC), no NFC, no quick check, no
  allocation; UTF-32 scalars only.
  `qwu_nfkc_normalize(const uint32_t *scalars, size_t count, uint32_t *out,
  size_t capacity)` performs **string-level NFKC**: `qwu_nfkd_normalize`
  followed by the same in-place canonical composition as NFC (961 primary
  pairs + Hangul L+V / LV+T with the `lastClass` blocking rule). Returns
  the NFKC length, or 0 without writing for empty input, NULL pointers or
  capacity below the **NFKD** length (so a capacity that fits only the
  shorter NFKC output still fails; e.g. `FDFA 212B AC01` needs capacity 23
  for its 20-scalar NFKC output). Examples: U+00A0 → `0020`; U+FB01 →
  `0066 0069`; U+2460 → `0031`; U+FF21 → `0041`; U+0958 → `0915 093C`
  (composition exclusion); U+00C0 → `00C0`; U+212B → `00C5`; U+AC01 →
  `AC01`; U+FDFA → 18 Arabic scalars; `0061 0315 0301` → `00E1 0315`;
  `0061 0301 0300` → `00E1 0300`; `1E0A 0323` → `1E0C 0307`;
  `00C0 0315 0321` → `00C0 0321 0315`; `0066 0315 0301` → `0066 0301
  0315`. Single-scalar NFKC differs from the input for **5,033** scalars.
  With this the four normalization forms NFD, NFC, NFKD and NFKC are all
  available for UTF-32 scalar sequences; no quick check, no allocation.
  The encoded UTF-8/UTF-16 normalizers (form-specific and generic
  `qwu_utf8_normalize` / `qwu_utf16_normalize` dispatchers) pass the official
  Unicode 18.0.0 `NormalizationTest.txt`: 20,171 rows, all four forms, all
  five source columns — **403,420 row/form/source cases, 0 failures**,
  checking both encodings, explicit and generic length/write functions, and
  exact output length/bytes (tests `quirewise_unicode_normalization_conformance_test`,
  `tests/data/NormalizationTest-18.txt`).
  `qwu_normalization_quick_check(uint32_t scalar, QwuNormalizationForm form)`
  returns the per-scalar **normalization quick-check** value from
  `DerivedNormalizationProps.txt` for form `QWU_NF_NFD` (0), `QWU_NF_NFC`
  (1), `QWU_NF_NFKD` (2) or `QWU_NF_NFKC` (3): `QWU_QC_YES` (0),
  `QWU_QC_NO` (1) or `QWU_QC_MAYBE` (2). MAYBE exists only for NFC/NFKC
  (49 shared ranges / 132 scalars, e.g. U+0300, U+0301, U+0323). Counts:
  NFD No 13,253 (242 ranges), NFC No 1,120 (73), NFKC No 5,033 (261), NFKD
  No 17,154 (413); everything else is YES (including scalars above
  U+10FFFF); an unknown form value conservatively returns NO.
  Examples: U+00C0 → NFD No, NFC Yes, NFKD No, NFKC Yes; U+0300 → NFC/NFKC
  Maybe, NFD/NFKD Yes; U+0958 → No for all; U+FB01 → NFC Yes but NFKC No;
  U+AC00 → NFC Yes, NFD No. This is the property of one scalar only — not
  a whole-string quick-check algorithm and it does no normalization.
  `qwu_casefold_scalar(uint32_t scalar, uint32_t out[3])` performs **full
  case folding** of one scalar using the **1,606 mappings** with status C
  or F in `CaseFolding.txt` (1,501 single-scalar, 89 two-scalar, 16
  three-scalar; `T` Turkic and `S` simple-only entries are ignored). It
  writes 1..3 scalars to `out` and returns that count, or returns 0 when
  `out` is NULL; scalars without a mapping (including above U+10FFFF) are
  written unchanged with count 1. Examples: U+0041 → `0061`; U+00DF →
  `0073 0073`; U+0130 → `0069 0307`; U+FB01 → `0066 0069`; U+1F88 →
  `1F00 03B9`; U+00B5 → `03BC`; U+212A → `006B`; U+2126 → `03C9`; U+0049
  → `0069` (T ignored); U+0040 and U+AC00 unchanged; U+110000 → itself.
  Single-scalar folding only — not string case folding, case mapping,
  normalization or caseless matching.
  `qwu_casefold(const uint32_t *scalars, size_t count, uint32_t *out,
  size_t capacity)` performs **string-level full case folding**: each
  input scalar maps through `qwu_casefold_scalar` (1..3 scalars) and the
  concatenation is written to `out`. Returns the number of scalars
  written, or 0 without writing when `count == 0`, `scalars == NULL`,
  `out == NULL` or `capacity` is smaller than the required length
  (two passes; output length is at most `3 * count`). Examples:
  `0041 00DF 0130` → `0061 0073 0073 0069 0307` (5); `FB01 1F88` →
  `0066 0069 1F00 03B9` (4); `AC00 0040` → `AC00 0040` (2). Folding is
  idempotent but the result is **not** normalized; no allocation or
  locale; UTF-32 scalars only.
  `qwu_nfkc_casefold_scalar(uint32_t scalar, uint32_t out[18])` returns the
  per-scalar **NFKC_CF** mapping from `DerivedNormalizationProps.txt`:
  writes 0..18 scalars to `out` (room for 18 required) and returns that
  length; **0 means the scalar is removed** (4,174 entries such as U+00AD,
  U+034F, U+200D). Scalars not listed map to themselves (length 1, e.g.
  U+AC00, U+0300, U+110000); `out == NULL` returns 0 without writing.
  10,671 scalars are listed: 5,188 → 1 scalar, 787 → 2, 450 → 3, 53 → 4,
  16 → 5–6, 1 → 8 and 1 → 18 (`U+FDFA`). Examples: U+0041 → `0061`;
  U+00DF → `0073 0073`; U+0130 → `0069 0307`; U+FB01 → `0066 0069`;
  U+00A0 → `0020`; U+00C0 → `00E0`; U+2460 → `0031`; U+212A → `006B`;
  U+1E9E → `0073 0073`. The mapping is applied directly per scalar (not
  recursive, does not normalize surrounding text); not whole-string
  NFKC_Casefold and not caseless matching.
  `qwu_nfkc_casefold(const uint32_t *scalars, size_t count, uint32_t *out,
  size_t capacity, size_t *out_count)` performs **string-level
  NFKC_Casefold** (default, non-Turkic): map every scalar through
  `qwu_nfkc_casefold_scalar` (0..18 scalars each; 4,174 map to nothing),
  then canonically order the mapped sequence and compose it in place with
  the same canonical composition as NFC — i.e. NFC of the mapped
  concatenation. The result can be **empty for non-empty input**, so
  success is reported separately: returns **1** on success and writes the
  final length (0..capacity) to `*out_count`; returns **0** on failure and
  sets `*out_count` to 0 without writing when `out_count == NULL`,
  `scalars == NULL` or `out == NULL` with `count > 0`, or `capacity` is
  smaller than the mapped length **before composition** (two passes; e.g.
  `0041 0300` maps to 2 scalars and composes to 1, so capacity 1 fails and
  capacity 2 succeeds with 1). `count == 0` returns 1 with `*out_count ==
  0` (scalars/out may be NULL). Examples: `0041 0300` → `00E0`;
  `0041 00DF 0130` → `0061 0073 0073 0069 0307` (5); `0061 0301 0300` →
  `00E1 0300`; `0041 030A 0323` → `1EA1 030A`; `00C5 0301` → `01FB`;
  `212B` → `00E5`; `AC00` → `AC00`; `FDFA` → 18 scalars; `00AD` →
  empty (length 0). No allocation or locale; UTF-32 scalars only; no
  caseless matching, no Turkic (T) mappings, no case mapping converters.
  `qwu_simple_casefold_scalar(uint32_t scalar)` returns the **simple case
  folding** scalar (statuses C or S of `CaseFolding.txt`): **1,533**
  one-to-one mappings, always exactly one scalar (the mapped scalar if
  listed, otherwise the input unchanged). No buffers, allocation or
  locale. Examples: U+0041 → `0061`; U+1E9E → `00DF`; U+1F88 → `1F80`;
  U+0345 → `03B9`; U+212A → `006B`; U+03C2 → `03C3`; U+0049 → `0069`;
  U+00DF → `00DF` (only a full F mapping exists); U+0130 → `0130`;
  U+FB01 → `FB01`; U+110000 → `110000`. Simple folding is not string or
  full case folding, not case mapping, not normalization and not caseless
  matching; full folding is `qwu_casefold_scalar` / `qwu_casefold`.
  `qwu_simple_casefold(const uint32_t *scalars, size_t count, uint32_t
  *out, size_t capacity)` performs **string-level simple case folding**:
  each scalar maps through `qwu_simple_casefold_scalar` (always one
  scalar), so the output length equals `count`. Returns `count` on
  success, or 0 without writing when `count == 0`, `scalars == NULL`,
  `out == NULL` or `capacity < count`. Example: `0041 00DF 1E9E 0130
  FB01 0345 212A` → `0061 00DF 00DF 0130 FB01 03B9 006B` (7). No
  allocation, no locale; simple folding only — not full/string case
  folding, not case mapping, not normalization and not caseless matching.
  `qwu_case_map_scalar(uint32_t scalar, QwuCaseMapping mapping)` returns the
  **simple single-scalar case mapping** from `UnicodeData.txt` fields
  13/12/14 with `QWU_CASE_LOWER` (0), `QWU_CASE_UPPER` (1) or
  `QWU_CASE_TITLE` (2): **3,029** scalars have at least one mode different
  from themselves (lower differs for 1,508, upper for 1,525, title for
  1,479); always exactly one scalar, the input unchanged when the mode has
  no mapping (or for an unlisted scalar / unknown mode value). **Simple
  mappings only** — full/context-dependent `SpecialCasing.txt` mappings are
  NOT applied (U+00DF → `00DF` upper, not "SS"; U+0130 lower → `0069`, not
  `0069 0307`; U+FB01 unchanged). Examples: U+0041 lower → `0061`, upper/
  title → `0041`; U+0061 upper/title → `0041`; U+01C5 lower → `01C6`,
  upper → `01C4`, title → `01C5`; U+1E9E lower → `00DF`; U+212A lower →
  `006B`; U+1F88 lower → `1F80`; U+03A3 lower → `03C3`; U+03C2 upper →
  `03A3`; U+AC00 and U+110000 unchanged.
  `qwu_case_map(const uint32_t *scalars, size_t count, uint32_t *out,
  size_t capacity, QwuCaseMapping mapping)` performs **string-level simple
  case mapping**: each scalar maps through `qwu_case_map_scalar` for the
  requested mode (always one scalar, so output length equals `count`).
  Returns `count` on success, or 0 without writing when `count == 0`,
  `scalars == NULL`, `out == NULL` or `capacity < count`. Simple mappings
  only — `SpecialCasing.txt` full/context mappings are NOT applied (U+00DF
  upper stays `00DF`; U+0130 lower becomes `0069`; U+FB01 unchanged).
  Example input `0041 0061 01C5 00DF 1E9E 212A 0130` → LOWER: `0061 0061
  01C6 00DF 00DF 006B 0069`; UPPER: `0041 0041 01C4 00DF 1E9E 212A 0130`;
  TITLE: `0041 0041 01C5 00DF 1E9E 212A 0130`. No allocation or locale;
  not normalization or caseless matching.
  `qwu_line_break_class(uint32_t scalar)` returns the **UAX #14
  Line_Break** class (`QwuLineBreakClass`, 49 values `QWU_LB_*`) from
  Unicode 18.0.0 `LineBreak.txt`: explicit ranges plus the file's defaults
  — unlisted scalars are `XX`, except unassigned CJK ranges (`3400..4DBF`,
  `4E00..9FFF`, `F900..FAFF`), unassigned Plane 2/3 scalars
  (`20000..2FFFD`, `30000..3FFFD`) and Plane 1 ranges (`1F000..1FAFF`,
  `1FC00..1FFFD`) which default to `ID`, and unassigned `20A0..20CF` which
  default to `PR`. 2,952 stored non-XX ranges (merged explicit entries and
  defaults); a miss returns `XX`; scalars above U+10FFFF return `XX`.
  Examples: `0041` AL; `0020` SP; `000A` LF; `000D` CR; `000B` BK; `0028`
  OP; `0029` CP; `002D` HY; `00A0` GL; `0300` CM; `200B` ZW; `200D` ZWJ;
  `1F1E6` RI; `1F600` ID; `1100` JL; `4DB6` ID (default); `2A6E0` ID
  (default); `3FFFD` ID (default); `20CF` PR (default); `E0080` XX; `0378`
  XX. This is the property query only; the default UAX #14 rules are exposed
  by `qwu_line_break_count` and `qwu_line_break_offsets` below.
  `qwu_line_break_count(const uint32_t *scalars, size_t count)` and
  `qwu_line_break_offsets(scalars, count, offsets, capacity)` implement the
  **default UAX #14 line breaking algorithm (Unicode 18.0.0, LB1–LB31)** for
  UTF-32 input. The offsets are scalar positions after which a break is
  allowed (mandatory or optional), in ascending order; they exclude the
  start-of-text position (LB2) and always include the end-of-text position
  (LB3) for non-empty input. Query mode (`offsets == NULL` or too-small
  `capacity`) returns the needed count without writing. LB1 maps
  AI/SG/XX to AL, SA to CM or AL by General_Category, and CJ to NS; LB9/LB10
  attach combining marks and map remaining CM/ZWJ to U+0041 properties.
  LB11–LB31 cover word joiners, spaces, quotation marks (LB15a/b, LB19a),
  numeric prefixes and LB25 numbers, Hangul, Brahmic LB28a, parentheses
  with East_Asian_Width exclusions, RI pairing and emoji modifiers.
  Unassigned Extended_Pictographic scalars in `1F000..1FAFF` follow the
  official LineBreakTest `XX_ExtPictUnassigned` class (XX→AL); those in
  `1FC00..1FFFD` keep the ID default. Official conformance:
  `tests/data/LineBreakTest-18.txt` (Unicode 18.0.0, 19,346 rows) is checked
  by `quirewise_unicode_linebreak_test`, 47 checks/0 failures. No
  allocation, locale, dictionary/locale tailoring, hyphenation or width
  measurement; UTF-8/UTF-16 line-break offsets are not provided yet. The
  splitter keeps combining-mark attachment and RI parity incrementally (no
  heap scratch arrays), so long combining-mark and regional-indicator runs
  are linear rather than rescanning the whole run at every boundary; the
  suite includes 80,000-scalar long-run checks (47 checks total).
  `qwu_is_extended_pictographic(uint32_t scalar)` returns 1 for the **2,830**
  `Extended_Pictographic` scalars in Unicode 18.0.0 `emoji-data.txt` (455
  listed ranges, merged to 156 stored ranges), 0 otherwise (e.g. U+0041,
  U+0300, U+1F3FB and scalars above U+10FFFF).
  `qwu_grapheme_cluster_count(const uint32_t *scalars, size_t count)`
  implements **UAX #29 extended grapheme cluster segmentation** and returns
  the cluster count (1..count for non-empty input; 0 for NULL or count 0):
  GB3 CR×LF; GB4/GB5 controls; GB6/7/8 Hangul; GB9 Extend/ZWJ; GB9a
  SpacingMark; GB9b Prepend; GB9c Indic conjuncts via InCB
  (`Linker Extend* × Consonant`, i.e. `\p{InCB=Linker} \p{InCB=Extend}* ×
  \p{InCB=Consonant}` — the Unicode 18.0.0 form of the rule);
  GB11 `Extended_Pictographic Extend* ZWJ × Extended_Pictographic`;
  GB12/13 Regional_Indicator parity; GB999 break otherwise. Uses
  `qwu_grapheme_cluster_break`, `qwu_indic_conjunct_break` and
  `qwu_is_extended_pictographic`. Examples: `0061 0301` → 1; `000D 000A`
  → 1; `0061 000A 0062` → 3; `1F468 200D 1F469 200D 1F467 200D 1F466` → 1;
  two RI → 1, three RI → 2, four RI → 2; `0915 094D 0937` → 1 (GB9c);
  `1100 1161 11A8` → 1. No allocation or locale; only the cluster count is
  returned (no break-position iterator); not word/sentence segmentation.
  `qwu_word_boundary_count(const uint32_t *scalars, size_t count)`
  implements the default **UAX #29 word boundary rules WB1–WB16** and
  returns the number of word segments (1..count for non-empty input; 0 for
  NULL or count 0). Rules: WB3 CR×LF; WB3a/b Newline/CR/LF boundaries;
  WB3c ZWJ × ExtPict; WB3d WSegSpace × WSegSpace; WB4 ignores
  Extend/Format/ZWJ (except after sot/CR/LF/Newline) through
  previous/next-significant helpers; WB5 AHLetter×AHLetter; WB6/7
  AHLetter × MidLetter|MidNumLetQ AHLetter with context; WB7a/b/c
  Hebrew_Letter quote rules; WB8–10 Numeric and AHLetter joins; WB11/12
  Numeric with MidNum|MidNumLetQ context; WB13 Katakana; WB13a/b
  ExtendNumLet; WB15/16 Regional_Indicator parity; otherwise break (WB999).
  Examples: `0061 0062` → 1; `0061 0020 0062` → 3 (space is its own
  segment); `0061 0027 0062` → 1; `0033 002E 0032` → 1; `05D0 0027` → 1;
  RI RI → 1, RI RI RI → 2; `0061 200D 1F468` → 1. **Word segments only** —
  no boundary-position iterator, no dictionary-based breaking, and not
  grapheme/sentence segmentation. No allocation or locale.
  RI pairing (WB15/WB16) uses incremental parity state: consecutive
  significant Regional_Indicator counts are extended once as the scan
  advances, so long RI runs are processed in linear time overall instead of
  rescanning the run at every boundary.
  `qwu_sentence_boundary_count(const uint32_t *scalars, size_t count)`
  implements the default **UAX #29 sentence boundary rules SB1–SB11** and
  returns the number of sentence segments (1..count for non-empty input; 0
  for NULL or count 0). SB3 CR×LF; SB4 ParaSep boundaries; SB5 ignores
  Extend/Format (except after sot/ParaSep); SB6 ATerm×Numeric; SB7
  (Upper|Lower) ATerm×Upper; SB8 ATerm Close* Sp* × (not in
  OLetter|Upper|Lower|ParaSep|SATerm)* Lower; SB8a SATerm Close* Sp* ×
  (SContinue|SATerm); SB9 SATerm Close* × (Close|Sp|ParaSep); SB10 SATerm
  Close* Sp* × (Sp|ParaSep); SB11 SATerm Close* Sp* ParaSep? breaks;
  otherwise no break (SB998). Uses `qwu_sentence_break`. Examples:
  `0041 002E 0020 0042` → 2 (`A. B`); `0041 002E 0042` → 1 (SB7);
  `0041 002E 0031` → 1 (SB6); `a.b` → 1; `Hello. World` → 2;
  `hello world` → 1; `0041 000D 000A 0042` → 2. **Sentence segments only**
  — no boundary-position iterator, not grapheme/word segmentation, no
  statistical splitter, no allocation or locale. The left-context patterns
  (`SATerm Close*`, `SATerm Close* Sp*`, `ATerm Close* Sp*`) are maintained
  incrementally as the previous-significant index advances (one update per
  significant scalar), and the SB8 right lookahead is cached through its
  stop index, so long Close/Sp runs and long SB8 lookahead runs are
  scanned linearly overall rather than rescanned at every boundary.
  `qwu_script(uint32_t scalar)` returns the **UAX #24 Script** property
  (`QwuScript`, **178** values: 177 scripts plus `QWU_SC_UNKNOWN = 0`) from
  Unicode 18.0.0 `Scripts.txt`: 2,321 explicit ranges / 172,873 assigned
  scalars, unlisted scalars (941,239, including above U+10FFFF) return
  `QWU_SC_UNKNOWN`; 999 stored merged non-Unknown ranges sorted by `lo`,
  binary search. Examples: `0041` Latin; `0030` Common; `0300` Inherited;
  `0400` Cyrillic; `05D0` Hebrew; `4E00` Han; `3042` Hiragana; `1F600` and
  `1F468` Common; `0378`, `110000`, `10FFFF` Unknown. **Script only** — no
  `Script_Extensions`, no script-run splitting, no itemization or shaping.
  `qwu_script_extensions_contains(uint32_t scalar, QwuScript script)`
  tests **Script_Extensions (scx)** membership: 1 when the scalar's scx set
  contains the script, else 0 (also 0 for an out-of-range script value).
  Data from Unicode 18.0.0 `ScriptExtensions.txt`: 210 explicit ranges /
  741 scalars, merged to **179** ranges with identical bitsets (3 × 64-bit
  words over the 178 `QwuScript` values; short aliases mapped through
  `PropertyValueAliases.txt`). Scalars not listed use `{Script}`, i.e. the
  answer is `script == qwu_script(scalar)`; for listed scalars the `Script`
  value is **not necessarily** a member of scx (e.g. U+0964 DEVANAGARI DANDA
  has Script=Common, scx={Bengali, Devanagari, Dogra, ...} without Common:
  `contains(0964, QWU_SC_DEVANAGARI) == 1`, `contains(0964, QWU_SC_COMMON)
  == 0`; U+0041 Latin: only `QWU_SC_LATIN` is 1). Pure property query; no
  script-run APIs, no allocation, no locale.
  `qwu_general_category(uint32_t scalar)` returns the **General_Category**
  property (`QwuGeneralCategory`, 30 short values `QWU_GC_*`, e.g.
  `QWU_GC_LU`, `QWU_GC_LL`, `QWU_GC_MN`, `QWU_GC_ND`, `QWU_GC_ZS`,
  `QWU_GC_CC`, `QWU_GC_CS`, `QWU_GC_CO`) from Unicode 18.0.0
  `UnicodeData.txt` field 2: **312,389** non-`Cn` scalars stored as **3,467**
  merged ranges (First/Last ranges filled); the remaining **801,723**
  scalars, including above U+10FFFF, return `QWU_GC_CN` (Unassigned).
  Examples: `0041` Lu; `0061` Ll; `01C5` Lt; `0300` Mn; `0030` Nd; `0028`
  Ps; `0029` Pe; `0024` Sc; `0020` Zs; `000A` Cc; `D800` Cs; `E000` Co;
  `0378` Cn; `4E00` Lo; `1F600` So. Pure property query; not case mapping
  or identifier classification, no allocation/locale.
  `qwu_utf8_encode_scalar(uint32_t scalar, uint8_t out[4])` encodes one
  scalar to UTF-8 and returns 1..4 bytes written, or 0 without writing for
  `out == NULL`, a surrogate (`D800..DFFF`) or a value above `U+10FFFF`.
  `size_t qwu_utf8_scalar_length(uint32_t scalar)` returns that same
  encoded length (1..4 for a valid scalar value; 0 for surrogates or values
  above U+10FFFF) without needing an output buffer: `0000`/`007F` → 1;
  `0080`/`07FF` → 2; `0800`/`FFFF` → 3; `10000`/`10FFFF` → 4; `D800`/`110000`
  → 0.
  `int qwu_is_scalar_value(uint32_t scalar)` returns 1 for exactly the
  Unicode scalar values (0x0000..0xD7FF, 0xE000..0x10FFFF; 1,112,064
  values) and 0 for surrogates or values above U+10FFFF — the same validity
  accepted by the encoders; it does not say whether the scalar is assigned
  (see `qwu_is_unassigned`).
  `qwu_utf8_decode_scalar(const uint8_t *bytes, size_t length, uint32_t
  *scalar)` decodes one scalar and returns bytes consumed (1..4), or 0
  without writing for NULL/empty input, invalid lead byte, truncated
  sequence, non-continuation byte, overlong encoding, surrogate or value
  above `U+10FFFF`; extra trailing bytes are allowed (only the first scalar
  is consumed). Examples: `U+0041` → `41`; `U+00A9` → `C2 A9`; `U+20AC` →
  `E2 82 AC`; `U+1F600` → `F0 9F 98 80`; `U+10FFFF` → `F4 8F BF BF`;
  `D800`/`110000` → 0; rejected decode inputs include `80`, `C0 AF`,
  `E0 80 AF`, `ED A0 80`, `F4 90 80 80`, `F5 80 80 80`, `C2`, `E2 82`.
  Scalar codec only: no UTF-16 surrogate pairing, no text validation, no
  allocation or locale.
  `qwu_utf8_to_utf32(const uint8_t *bytes, size_t length, uint32_t *out,
  size_t capacity, size_t *out_count)` decodes a **whole UTF-8 byte
  sequence** to UTF-32 without allocation: returns 1 on success and writes
  the scalar count to `*out_count`; returns 0 on failure (`*out_count = 0`,
  `out` untouched) for `out_count == NULL`, NULL bytes with length > 0,
  invalid UTF-8 (same rules as the scalar decoder), or capacity/NULL out
  too small. `qwu_utf32_to_utf8(const uint32_t *scalars, size_t count,
  uint8_t *out, size_t capacity, size_t *out_count)` encodes a **whole
  UTF-32 sequence** to UTF-8: returns 1 on success and writes the byte count
  to `*out_count`; returns 0 on failure (`*out_count = 0`, nothing written)
  for `out_count == NULL`, NULL scalars with count > 0, an invalid scalar
  (surrogate or above U+10FFFF), or capacity too small. Empty input
  succeeds with count 0 (buffers may be NULL). Both are two passes:
  validation/length first, then writing. Example: `0041 00A9 20AC 1F600` ↔
  bytes `41 C2 A9 E2 82 AC F0 9F 98 80` (10 bytes). No allocation/locale.
  `qwu_utf16_encode_scalar(uint32_t scalar, uint16_t out[2])` encodes one
  scalar as UTF-16 and returns 1 or 2 units written, or 0 without writing
  for `out == NULL`, a surrogate (`D800..DFFF`) or a value above `U+10FFFF`.
  `size_t qwu_utf16_scalar_length(uint32_t scalar)` returns that same
  encoded unit length without needing an output buffer: 1 for BMP scalar
  values (excluding surrogates), 2 for supplementary scalar values
  (`10000..10FFFF`), 0 for surrogates or values above `U+10FFFF`.
  BMP scalars are one unit; `U+10000..U+10FFFF` become a high (`D800..DBFF`)
  + low (`DC00..DFFF`) pair. `qwu_utf16_decode_scalar(const uint16_t
  *units, size_t length, uint32_t *scalar)` decodes one scalar and returns
  units consumed (1 or 2), or 0 without writing for NULL/empty input, a lone
  low surrogate (`DC00..DFFF`), a high surrogate not followed by a low
  surrogate, or a truncated high surrogate; extra trailing units are
  allowed. Examples: `U+0041` → `0041` (1); `U+00A9` → `00A9` (1); `U+D7FF`
  → `D7FF` (1); `U+10000` → `D800 DC00` (2); `U+10FFFF` → `DBFF DFFF` (2);
  `D800`/`110000` → 0; decode rejects `DC00`, `D800 0041`, `D800` with
  length 1, `DC00 DC00`. Scalar codec only: no whole-string UTF-16
  conversion, no BOM handling, no allocation or locale.
  `qwu_utf16_to_utf32(const uint16_t *units, size_t length, uint32_t *out,
  size_t capacity, size_t *out_count)` decodes a **whole UTF-16 unit
  sequence** to UTF-32: returns 1 on success and writes the scalar count to
  `*out_count`; returns 0 on failure (`*out_count = 0`, `out` untouched) for
  `out_count == NULL`, NULL units with length > 0, invalid UTF-16
  (lone low surrogate, high not followed by low, truncated high), or
  capacity/NULL out too small. `qwu_utf32_to_utf16(const uint32_t *scalars,
  size_t count, uint16_t *out, size_t capacity, size_t *out_count)` encodes
  a **whole UTF-32 sequence** to UTF-16: returns 1 on success and writes the
  unit count to `*out_count`; returns 0 on failure (`*out_count = 0`, nothing
  written) for `out_count == NULL`, NULL scalars with count > 0, an invalid
  scalar, or capacity too small. Empty input succeeds with count 0 (buffers
  may be NULL); both are two passes (validate/length, then write). Example:
  `0041 00A9 20AC 1F600` ↔ units `0041 00A9 20AC D83D DE00` (5 units).
  No allocation/locale; no BOM handling.
  `qwu_utf8_to_utf16(const uint8_t *bytes, size_t length, uint16_t *out,
  size_t capacity, size_t *out_count)` and `qwu_utf16_to_utf8(const uint16_t
  *units, size_t length, uint8_t *out, size_t capacity, size_t *out_count)`
  convert **UTF-8 ↔ UTF-16 directly** without an intermediate UTF-32 buffer
  (one scalar at a time in temporaries). Both return 1 on success and write
  the output count (units / bytes, 0..capacity) to `*out_count`; return 0 on
  failure (`*out_count = 0`, `out` untouched) for `out_count == NULL`, NULL
  input with length > 0, invalid input (same rules as the scalar decoders),
  or capacity/NULL out too small. Empty input succeeds with count 0
  (buffers may be NULL). Two passes: validate/total length first, then
  write. Example: UTF-8 `41 C2 A9 E2 82 AC F0 9F 98 80` (10 bytes) ↔ UTF-16
  `0041 00A9 20AC D83D DE00` (5 units); truncated UTF-8 or `0041 D800`
  fails without writing. No allocation/locale.
  `qwu_age(uint32_t scalar)` returns the **Age** property (`QwuAge`, **30**
  values: `QWU_AGE_UNASSIGNED = 0` plus 29 Unicode versions from
  `QWU_AGE_V1_1` to `QWU_AGE_V18_0`) from Unicode 18.0.0 `DerivedAge.txt`:
  **312,455** explicit scalars merged to **1,839** non-Unassigned ranges;
  the remaining **801,657** scalars, including above U+10FFFF, return
  `QWU_AGE_UNASSIGNED`. Examples: `0041`, `00A9` V1_1; `20AC` V2_1; `1F600`
  V6_1; `1E4D0` V15_0; `10FFFF` V2_0; `0378`, `110000` Unassigned. Pure
  property query; not a supported-version gate, no allocation/locale.
  `qwu_normalization_quick_check_string(const uint32_t *scalars, size_t
  count, QwuNormalizationForm form)` aggregates the per-scalar
  Quick_Check property over a whole string: returns `QWU_QC_NO` if any
  scalar is NO; otherwise `QWU_QC_MAYBE` if any scalar is MAYBE (only
  possible for NFC/NFKC); otherwise `QWU_QC_YES`. YES guarantees the string
  is already normalized; NO guarantees it is not; MAYBE means a
  normalize-and-compare is still needed (conservative standard string
  quick check — no normalization is performed). `count == 0` returns YES
  for a valid form (scalars may be NULL); `scalars == NULL` with count > 0
  returns NO conservatively; an unknown form returns NO conservatively
  (even for empty input). Examples: "A B" YES for all forms; U+00C0 NFD/NFKD
  NO, NFC/NFKC YES; U+0300 NFC/NFKC MAYBE, NFD/NFKD YES; U+00C0 U+0300 NFC
  MAYBE, NFD NO; U+0300 U+0958 NFC NO (NO wins over MAYBE); "A" U+00A0 NFC
  YES, NFKC NO.
  `qwu_is_xid_identifier(const uint32_t *scalars, size_t count)` and
  `qwu_is_id_identifier(const uint32_t *scalars, size_t count)` check the
  UAX #31 identifier-shaped form **XID_Start XID_Continue*** / **ID_Start
  ID_Continue*** using the existing binary properties (no new tables): 1
  when the first scalar is a Start scalar and all remaining scalars are
  Continue scalars, else 0; NULL scalars or count 0 return 0 (no empty
  identifier). Examples: `0041` ("A") → 1; `0041 0030 005F` ("A0_") → 1;
  `005F` ("_") → 0 (underscore is not a Start); `0030` ("0") → 0;
  `0041 0020 0042` → 0. **Property-conjunction checks only** — not a full
  UAX #31 profile: no normalization/confusable restriction, no
  leading-underscore extension, no bidi/context rules, no allocation or
  locale.
  Five **Emoji binary properties** from Unicode 18.0.0 `emoji-data.txt`:
  `qwu_is_emoji(uint32_t)` (1,447 scalars / 150 ranges),
  `qwu_is_emoji_presentation` (1,228 / 80), `qwu_is_emoji_modifier` (5 / 1:
  U+1F3FB..1F3FF), `qwu_is_emoji_modifier_base` (136 / 40) and
  `qwu_is_emoji_component` (146 / 10). Each returns 1 when the scalar has
  the property, else 0 (including above U+10FFFF); ranges sorted by lo,
  non-overlapping, binary searched. Examples: U+0023 `#`: Emoji +
  Emoji_Component only; U+00A9: Emoji only; U+1F600: Emoji +
  Emoji_Presentation; U+1F3FB: Emoji, Emoji_Presentation, Emoji_Modifier,
  Emoji_Component; U+1F44D: Emoji, Emoji_Presentation,
  Emoji_Modifier_Base; U+200D/U+FE0F: only Emoji_Component; U+1F1FA: Emoji,
  Emoji_Presentation, Emoji_Component; U+0041 and U+110000: none.
  **Single-scalar binary properties only** — no Extended_Pictographic
  (separate API `qwu_is_extended_pictographic`), no emoji sequence/ZWJ
  validation, no presentation selection or text rendering; no allocation or
  locale.
  `qwu_normalization_quick_check_utf8(const uint8_t *bytes, size_t length,
  QwuNormalizationForm form)` and `qwu_normalization_quick_check_utf16(const
  uint16_t *units, size_t length, QwuNormalizationForm form)` run the same
  conservative normalization quick check directly on **UTF-8 bytes / UTF-16
  units** without an intermediate UTF-32 buffer: decode one scalar at a time
  and aggregate `qwu_normalization_quick_check` (any NO → NO; else any
  MAYBE → MAYBE, NFC/NFKC only; else YES). Invalid form → NO; length 0 →
  YES for a valid form (pointer may be NULL); NULL pointer with positive
  length → NO; malformed UTF-8/UTF-16 (truncated, bad continuation, overlong,
  lone surrogate, above U+10FFFF) → NO conservatively. Examples: UTF-8 "AB"
  YES all forms; `C3 80` (U+00C0) NFD/NFKD NO, NFC/NFKC YES; `CC 80`
  (U+0300) NFC/NFKC MAYBE, NFD/NFKD YES; `41 CC 80` NFD YES, NFC MAYBE;
  `41 C2 A0` NFC YES, NFKC NO; `EF AC 81` (U+FB01) NFC YES, NFKC NO; `EA B0
  80` (U+AC00) NFC YES, NFD NO; UTF-16 `D83D DE00` U+1F600 YES all forms;
  lone `D800` or `D83D 0041` → NO. No normalization is performed, no
  allocation/locale.
  `qwu_grapheme_cluster_count_utf8(const uint8_t *bytes, size_t length)` and
  `qwu_grapheme_cluster_count_utf16(const uint16_t *units, size_t length)`
  count **extended grapheme clusters directly on encoded input** without an
  intermediate UTF-32 buffer: decode one scalar at a time and feed the same
  streaming state machine (`wu_gc_init` / `wu_gc_step`) now shared with
  `qwu_grapheme_cluster_count` (UAX #29 GB1–GB13, GB9c, GB11, GB12/13). For
  well-formed input the result equals the UTF-32 count over the decoded
  scalars. Return 0 for NULL or empty input and, by convention, for malformed
  UTF-8/UTF-16 (0 is also the empty result, not an error code). Examples:
  UTF-8 `61 CC 81 62` (a + U+0301 + b) → 2; CRLF + `a` → 2; three RI scalars
  → 2; U+1F468 ZWJ U+1F469 → 1; Hangul L V T → 1; lone `C2` / `D800` with
  following non-low → 0. No allocation, no locale.
  `qwu_grapheme_boundaries_utf8(const uint8_t *bytes, size_t length, size_t
  *offsets, size_t capacity)` and `qwu_grapheme_boundaries_utf16(const
  uint16_t *units, size_t length, size_t *offsets, size_t capacity)` report
  **cluster boundary offsets** directly on encoded input: for valid non-empty
  input they return the number of boundaries = clusters + 1 (including
  offset 0 and the end offset; byte offsets for UTF-8, code-unit offsets for
  UTF-16). If `offsets != NULL` and `capacity >= count`, the strictly
  increasing offsets are written (`offsets[0] == 0`, `offsets[count-1] ==
  length`); with `offsets == NULL` or too small a capacity nothing is written
  and the needed count is still returned (query mode). NULL input, zero
  length or malformed UTF-8/UTF-16 returns 0 and writes nothing. Example:
  UTF-8 `61 CC 81 62` (a + U+0301 + b) → 3 boundaries `{0, 3, 4}` (2
  clusters); UTF-16 `0061 0301 0062` → `{0, 2, 3}`; U+1F468 ZWJ U+1F469 → 2
  boundaries `{0, 11}` / `{0, 5}`. No allocation/locale.
  `qwu_grapheme_boundaries(const uint32_t *scalars, size_t count, size_t
  *offsets, size_t capacity)` is the UTF-32 counterpart: same semantics
  with **scalar-index** offsets. For valid non-empty input returns
  boundaries = clusters + 1 (including 0 and count); if `offsets != NULL`
  and `capacity >= count` writes the strictly increasing offsets, otherwise
  writes nothing and returns the needed count. NULL scalars or count 0 → 0.
  Scalars are not validated (same as `qwu_grapheme_cluster_count`).
  Examples: `0061 0301 0062` → 3 boundaries `{0, 2, 3}`; `RI RI RI` → 3
  boundaries `{0, 2, 3}` (pair + lone RI, 2 clusters); `1F468 200D 1F469` →
  2 boundaries `{0, 3}`. No allocation or locale.
  `qwu_word_boundaries(const uint32_t *scalars, size_t count, size_t
  *offsets, size_t capacity)` reports **word-segment boundary offsets** on
  a UTF-32 sequence (same default UAX #29 WB1–WB16 rules as
  `qwu_word_boundary_count`; both now share the internal `wu_word_scan`
  including the linear-time RI parity state). For valid non-empty input it
  returns boundaries = word segments + 1 (including 0 and count); writes
  strictly increasing scalar offsets when `offsets != NULL` and capacity is
  enough, otherwise writes nothing and returns the needed count (query
  mode). NULL scalars or count 0 → 0. Examples: `0061 0020 0062` ("a b") →
  4 boundaries `{0, 1, 2, 3}` (3 segments: "a", space, "b"); `0061 0027
  0062` ("a'b") → 2 boundaries `{0, 3}`; `0033 002E 0032` ("3.2") → 2
  boundaries `{0, 3}`; three RI scalars → 3 boundaries `{0, 2, 3}`. No
  allocation or locale.
  `qwu_sentence_boundaries(const uint32_t *scalars, size_t count, size_t
  *offsets, size_t capacity)` reports **sentence-segment boundary offsets**
  on a UTF-32 sequence (same default UAX #29 SB1–SB11 rules as
  `qwu_sentence_boundary_count`; both share the internal
  `wu_sentence_scan`). For valid non-empty input it returns boundaries =
  sentence segments + 1 (including 0 and count); writes strictly increasing
  scalar offsets when `offsets != NULL` and capacity is enough, otherwise
  writes nothing and returns the needed count (query mode). NULL scalars or
  count 0 → 0. Examples: `0041 002E 0020 0042` ("A. B") → 3 boundaries
  `{0, 3, 4}` (2 segments, break before B); `0041 002E 0031` ("A.1") → 2
  boundaries `{0, 3}`; `"Hello. World"` → 3 boundaries `{0, 7, 12}`; `0041
  000D 000A 0042` ("A\r\nB") → 3 boundaries `{0, 3, 4}` (CRLF stays
  together). No allocation or locale.
  `qwu_grapheme_cluster_index(const uint32_t *scalars, size_t count, size_t
  scalar_index, int *valid)` maps a **scalar position to its cluster index**
  (0-based; `scalar_index == count` maps to the cluster count; NULL with
  positive count or `scalar_index > count` returns 0 with `*valid = 0`;
  empty index 0 → 0 valid 1). Example: `0061 0301 0062` indices 0..3 →
  0,0,1,2; `RI RI RI` → 0,0,1,2; `1F468 200D 1F469` index 2 → 0, index 3 →
  1. `qwu_utf8_grapheme_cluster_index(bytes, length, byte_offset, &valid)`
  and `qwu_utf16_grapheme_cluster_index(units, length, unit_offset, &valid)`
  are the encoded-input versions: offsets inside a multibyte sequence /
  surrogate pair map to that scalar's cluster, offset == length maps to the
  cluster count, malformed input or a larger offset (or NULL with positive
  length) returns 0 with `*valid = 0`. Examples: UTF-8 "Café. A" offsets
  0..8 → 0,1,2,3,3,4,5,6,7 (7 clusters); UTF-16 `0041 D83D DE00 0042`
  offsets 0..4 → 0,1,1,2,3. Linear scan, no allocation/locale.
  `qwu_word_segment_index(scalars, count, scalar_index, &valid)` and
  `qwu_sentence_segment_index(scalars, count, scalar_index, &valid)` return
  the 0-based word/sentence segment containing the scalar (same default UAX
  #29 rules as the boundary functions; `scalar_index == count` → segment
  count; NULL with positive count or index > count → 0 with `*valid = 0`;
  empty index 0 → 0 valid 1). Examples: "a b" word indices 0..3 →
  0,1,2,3; "a'b" → 0,0,0,1; `RI RI RI` → 0,0,1,2; "A. B" sentence indices
  0..4 → 0,0,0,1,2; "A.1" → 0,0,0,1. Linear scan, no allocation/locale.
  `qwu_is_valid_utf8(const uint8_t *bytes, size_t length)` and
  `qwu_is_valid_utf16(const uint16_t *units, size_t length)` return 1 when
  the whole input is well-formed UTF-8 / UTF-16, else 0. Zero length is valid
  (pointer may be NULL); NULL pointer with positive length is invalid.
  UTF-8 rules match `qwu_utf8_decode_scalar` (reject invalid lead /
  continuation bytes, truncated or overlong sequences, surrogates, values
  above U+10FFFF); UTF-16 rules match `qwu_utf16_decode_scalar` (reject lone
  low surrogates, high surrogates not followed by a low surrogate, truncated
  high surrogates). Examples: UTF-8 `AB`, `C3 80`, `F0 9F 98 80` valid;
  `C0 AF`, `80`, `C2`, `41 E2 82`, `ED A0 80`, `F4 90 80 80` invalid. UTF-16
  `0041`, `00A9`, `D83D DE00` valid; `D800`, `DC00`, `D800 0041`,
  `D83D 0042` invalid. No allocation or locale.
  `qwu_utf8_scalar_count(const uint8_t *bytes, size_t length, int *valid)`
  and `qwu_utf16_scalar_count(const uint16_t *units, size_t length, int
  *valid)` count decoded scalar values without producing them: return the
  scalar count and set `*valid = 1` on success; on malformed input return 0
  and set `*valid = 0` (if `valid != NULL`); empty input (length 0, pointer
  may be NULL) is valid and returns 0; NULL pointer with length > 0 is
  invalid. `valid` may be NULL when only the count is needed. Useful for
  sizing buffers for `qwu_utf8_to_utf32` / `qwu_utf16_to_utf32` before
  converting without allocation. Examples: UTF-8 `"AB"` → 2; `C3 80` → 1;
  `F0 9F 98 80` → 1; the 10-byte mixed sample → 4; invalid `C0 AF` / `80` /
  trailing partial → 0 with valid 0. UTF-16 `0041` → 1; `D83D DE00` → 1;
  `0041 D83D DE00` → 2; lone `D800` or `D800 0041` → 0 with valid 0. No
  allocation or locale.
  `qwu_utf32_to_utf8_length(const uint32_t *scalars, size_t count, int
  *valid)` and `qwu_utf32_to_utf16_length(const uint32_t *scalars, size_t
  count, int *valid)` are the output-size counterparts for the UTF-32 →
  UTF-8 / UTF-16 converters: they return how many UTF-8 bytes / UTF-16 code
  units `qwu_utf32_to_utf8` / `qwu_utf32_to_utf16` would emit and set
  `*valid = 1`. A surrogate (`D800..DFFF`) or a value above `10FFFF` is
  invalid → return 0 and set `*valid = 0`; empty input (count 0, pointer may
  be NULL) is valid and returns 0; a NULL scalars pointer with count > 0 is
  invalid; `valid` may be NULL when only the size is needed. Examples:
  `0041 0042` → 2 bytes / 2 units; `00C0` → 2 / 1; `20AC` → 3 / 1; `1F600`
  → 4 / 2; `0041 00C0 20AC 1F600` → 10 / 5; `D800` or `110000` → 0 with
  valid 0. Pass the returned size as capacity to the converters to avoid
  guessing or allocating. No allocation or locale.
  `qwu_utf8_to_utf16_length(const uint8_t *bytes, size_t length, int *valid)`
  and `qwu_utf16_to_utf8_length(const uint16_t *units, size_t length, int
  *valid)` are the output-size helpers for the direct UTF-8 ↔ UTF-16
  converters: the first returns how many UTF-16 code units
  `qwu_utf8_to_utf16` would emit, the second how many UTF-8 bytes
  `qwu_utf16_to_utf8` would emit. Valid input returns the count and sets
  `*valid = 1`; malformed input (same rules as the scalar decoders) returns
  0 and sets `*valid = 0`; zero length is valid and returns 0 (pointer may
  be NULL); NULL pointer with positive length is invalid; `valid` may be
  NULL. Examples: UTF-8 `"AB"` → 2 UTF-16 units; `C3 80` → 1; `F0 9F 98 80`
  → 2; invalid `C0 AF` / `80` / `41 E2 82` → 0 valid 0. UTF-16 `0041` → 1
  UTF-8 byte; `00C0` → 2; `20AC` → 3; `D83D DE00` → 4; `D800` / `D83D 0041`
  → 0 valid 0. Pass the returned size as capacity for the converter. No
  allocation or locale.
  `qwu_utf8_scalar_offset(const uint8_t *bytes, size_t length, size_t
  scalar_index, int *valid)` and `qwu_utf16_scalar_offset(const uint16_t
  *units, size_t length, size_t scalar_index, int *valid)` map a 0-based
  scalar index to its byte offset (UTF-8) or code-unit offset (UTF-16);
  `scalar_index == scalar count` returns `length`. The whole input is
  validated: malformed input or `scalar_index > scalar count` returns 0
  with `*valid = 0`, otherwise `*valid = 1`. Empty input: index 0 → 0 with
  valid 1, any other index is out of range. NULL pointer with positive
  length is invalid; `valid` may be NULL. Examples: UTF-8 `"Café. A"` (8
  bytes, 7 scalars) offsets for indices 0..7 are `0,1,2,3,5,6,7,8`; UTF-16
  `0041 D83D DE00 0042` (4 units, 3 scalars) offsets for indices 0..3 are
  `0,1,3,4`. Useful for mapping a UTF-32 caret/boundary index back to an
  encoded offset for slicing or editing. No allocation or locale.
  `qwu_utf8_scalar_index_at_offset(const uint8_t *bytes, size_t length,
  size_t byte_offset, int *valid)` and
  `qwu_utf16_scalar_index_at_offset(const uint16_t *units, size_t length,
  size_t unit_offset, int *valid)` are the reverse-direction lookup: return
  the 0-based index of the scalar whose encoded range contains the given
  offset (an offset in the middle of a multibyte UTF-8 sequence or of a
  surrogate pair maps to that scalar); an offset equal to `length` maps to
  the scalar count, larger offsets are invalid. The whole input is validated:
  malformed input or out-of-range offset → 0 with `*valid = 0`, otherwise
  `*valid = 1`. Empty input: offset 0 → 0 valid 1. NULL pointer with
  positive length is invalid; `valid` may be NULL. Examples: UTF-8
  `"Café. A"` (8 bytes, 7 scalars) offsets 0..8 map to
  `0,1,2,3,3,4,5,6,7`; UTF-16 `0041 D83D DE00 0042` (4 units, 3 scalars)
  offsets 0..4 map to `0,1,1,2,3`. No allocation or locale.
  `qwu_utf8_scalar_at(const uint8_t *bytes, size_t length, size_t
  scalar_index, uint32_t *scalar)` and `qwu_utf16_scalar_at(const uint16_t
  *units, size_t length, size_t scalar_index, uint32_t *scalar)` provide
  random access by scalar index: decode and return the scalar at 0-based
  `scalar_index` (UTF-16 surrogate pairs yield one scalar), returning 1 on
  success and writing `*scalar` when non-NULL. Return 0 when the index is out
  of range, the input is malformed anywhere, or a NULL pointer is paired
  with positive length; on failure `*scalar` is left untouched. Empty input
  always returns 0. Examples: UTF-8 `"Café. A"` indices 0..6 are
  `0043,0061,0066,00E9,002E,0020,0041`; index 7 → 0. UTF-16 `0041 D83D DE00
  0042` indices 0..2 are `0041,1F600,0042`; index 3 → 0. No allocation or
  locale.
  `qwu_decimal_digit_value(uint32_t scalar)` and `qwu_digit_value(uint32_t
  scalar)` expose Unicode digit values (UnicodeData.txt fields 6 and 7,
  Unicode 18.0.0): the first returns the decimal digit value 0..9 for
  scalars with one (general category Nd, 770 scalars in 77 ranges), the
  second the digit value 0..9 for all scalars that have one (898 scalars in
  98 ranges: Nd plus e.g. superscript/subscript digits and circled digits);
  characters without the property (and surrogates or values above 10FFFF)
  return −1. Examples: `'0'..'9'` → 0..9 for both; Arabic-Indic `0660..0669`,
  Devanagari `0966..096F`, fullwidth `FF10..FF19` → 0..9; `00B2` SUPERSCRIPT
  TWO → decimal −1, digit 2; `2460` CIRCLED DIGIT ONE → −1 / 1; `2469`
  CIRCLED NUMBER TEN → −1 / −1; `2070` SUPERSCRIPT ZERO → −1 / 0; `2167`
  ROMAN NUMERAL EIGHT → −1 / −1; `'A'` → −1 / −1. Numeric values other than
  digits (fractions, large CJK numbers, Roman numerals) are not exposed by
  these functions. No allocation or locale.
  `qwu_hex_digit_value(uint32_t scalar)` returns the value 0..15 of a scalar
  with the Hex_Digit property (the same 44 scalars / 6 ranges as
  `qwu_is_hex_digit`, per Unicode 18.0.0 PropList: ASCII `0-9`, `A-F`, `a-f`
  and fullwidth `FF10..FF19`, `FF21..FF26`, `FF41..FF46`), and −1 for any
  other scalar. Examples: `'0'..'9'` → 0..9; `'A'..'F'` / `'a'..'f'` →
  10..15; `FF10..FF19` → 0..9; `FF21..FF26` / `FF41..FF46` → 10..15; `'G'`,
  `'g'`, `'@'`, Arabic-Indic `0660`, mathematical bold digit `1D7CE` → −1.
  `qwu_ascii_hex_digit_value(uint32_t scalar)` returns 0..15 only for the 22
  `ASCII_Hex_Digit` scalars (ASCII `0-9`, `A-F`, `a-f`) and −1 for everything
  else — including fullwidth hex digits, for which `qwu_hex_digit_value`
  returns 0..15. `qwu_is_numeric(uint32_t scalar)` returns 1 when the scalar
  has a Numeric_Value (equivalent to `qwu_numeric_value(scalar, NULL)`
  succeeding; 2,263 scalars), else 0 — the predicate counterpart of the
  numeric value APIs. No allocation or locale.
  `QwuNumericValue { int64_t numerator; uint32_t denominator; }` and
  `int qwu_numeric_value(uint32_t scalar, QwuNumericValue *out)` expose the
  **exact** Unicode numeric value (UnicodeData.txt field 8, Unicode 18.0.0)
  as a canonical rational: return 1 and fill `*out` when the scalar has
  Numeric_Value, else return 0 and leave `*out` untouched (`out` may be NULL
  to query presence only). Integers have denominator 1 (e.g. `'0'..'9'` → 0..9,
  `2167` ROMAN NUMERAL EIGHT → 8, `2469` CIRCLED NUMBER TEN → 10, `3252` → 22,
  `1085E` → 1000, `16B61` → 1000000000000); fractions are exact and reduced
  (`00BC` → 1/4, `00BD` → 1/2, `00BE` → 3/4, `2153` → 1/3, `2154` → 2/3,
  `09F4` → 1/16, `09F5` → 1/8, `0F33` → −1/2). 2,263 scalars have a numeric
  value: 2,131 integers in 688 slope-1 ranges plus 132 fractional entries.
  Characters without Numeric_Value (`'A'`, `4E00`, `2F800`, surrogates,
  above 10FFFF) return 0. No allocation, no locale, no floating point.
  `int qwu_numeric_value_double(uint32_t scalar, double *out)` is a
  convenience wrapper returning `(double)numerator / (double)denominator`
  from the exact rational (IEEE-754 round-to-nearest; values like 1/3 are
  approximate on purpose). Returns 1 and writes `*out` when `out != NULL`
  for scalars with Numeric_Value; returns 0 and leaves `*out` untouched
  otherwise. Examples: `'9'` → 9.0; `00BD` → 0.5; `00BC` → 0.25; `2153` →
  1.0/3.0; `0F33` → −0.5; `16B61` → 1000000000000.0. Use
  `qwu_numeric_value` for exact rationals. No allocation or locale.
  `size_t qwu_casefold_length(const uint32_t *scalars, size_t count)` is the
  output-size helper for `qwu_casefold`: returns the number of scalars the
  full case folding would write (sum of the 1..3 scalars from
  `qwu_casefold_scalar` per input scalar), or 0 for NULL scalars or count 0
  (the same cases where `qwu_casefold` returns 0). Example: `0041 00DF 0130`
  → 5 (1+2+2); `FB01 1F88` → 4; `AC00 0040` → 2. Pass the returned count as
  capacity to `qwu_casefold`. No allocation or locale.
  `size_t qwu_nfkc_casefold_length(const uint32_t *scalars, size_t count)`
  is the capacity helper for `qwu_nfkc_casefold`: it returns the mapped
  length **before composition** (sum of the 0..18 scalars from
  `qwu_nfkc_casefold_scalar` per input scalar) — exactly the capacity that
  function checks — or 0 when `scalars == NULL` or `count == 0`. 0 is also
  returned for non-empty input whose scalars all map to nothing (e.g.
  `00AD`); pass 0 as capacity with a non-NULL `out` in that case. Examples:
  `0041 0300` → 2 (mapping `0061 0300`, composed output 1); `0041 00DF 0130`
  → 5; `FDFA` → 18; `AC00` → 1; `00AD` → 0. No allocation or locale.
  `size_t qwu_nfd_normalize_length(const uint32_t *scalars, size_t count)`
  and `size_t qwu_nfkd_normalize_length(const uint32_t *scalars, size_t
  count)` are **output-size helpers for the full decompositions**: they
  return the number of scalars `qwu_nfd_normalize` / `qwu_nfkd_normalize`
  would write (sum over input scalars of each scalar's canonical /
  compatibility decomposition length; reordering does not change the
  length; per-scalar maximum 4 for NFD and 18 for NFKD). Return 0 for NULL
  scalars or count 0; scalar values are not validated. Examples (scalar
  counts): U+00C0 → NFD 2 / NFKD 2; U+FB01 → NFD 1 / NFKD 2; U+FDFA → NFD 1
  / NFKD 18; U+AC01 → NFD 3 / NFKD 3. Pass the returned count as capacity to
  the normalizer. No length helper for NFC/NFKC (composition can shorten
  the output). No allocation or locale.
  `size_t qwu_utf8_nfd_normalize_length(const uint8_t *bytes, size_t length,
  int *valid)` and `size_t qwu_utf8_nfkd_normalize_length(...)` return the
  **UTF-8 byte count** that NFD / NFKD decomposition of valid UTF-8 input
  needs (sum over decoded scalars of the UTF-8 encoded lengths of each
  scalar's full canonical / compatibility decomposition; reordering does
  not change the encoded length). `*valid` is 1 on success (empty input → 0
  bytes valid 1) and 0 with return value 0 for malformed UTF-8 or NULL
  bytes with positive length. No allocation or locale. Examples:
  C3 80 (À) → NFD 3 bytes (41 CC 80), NFKD 3; EF AC 81 (ﬁ) → NFD 3, NFKD 2
  (fi); EF B7 BA (FDFA) → NFD 3, NFKD 33 (18 scalars: 15 Arabic letters × 2
  bytes + 3 spaces × 1 byte); EA B0 81 (AC01) → NFD 9 (three 3-byte jamo),
  NFKD 9. Decomposition output sizes only; NFC/NFKC encoded sizes are not
  provided.
  `size_t qwu_utf16_nfd_normalize_length(const uint16_t *units, size_t
  length, int *valid)` and `qwu_utf16_nfkd_normalize_length(...)` are the
  **UTF-16 code-unit counterparts**: return the number of UTF-16 units that
  NFD / NFKD decomposition of the valid UTF-16 input needs (sum over decoded
  scalars of the UTF-16 encoded lengths of each scalar's full canonical /
  compatibility decomposition); `*valid` is 1 on success (empty input → 0
  units valid 1) and 0 with return value 0 for malformed UTF-16 (lone
  surrogates/truncated pairs) or NULL units with positive length. No
  allocation or locale. Examples (units): 00C0 → NFD 2 (0041 0300) / NFKD 2;
  FB01 → NFD 1 / NFKD 2 (0066 0069); FDFA → NFD 1 / NFKD 18; AC01 → NFD 3 /
  NFKD 3. Decomposition output sizes only; not an encoded normalizer.
  `int qwu_utf8_nfd_normalize(const uint8_t *bytes, size_t length, uint8_t
  *out, size_t capacity, size_t *out_count)` is an actual **UTF-8 → UTF-8
  NFD** normalizer (canonical decomposition + canonical ordering of
  combining marks) with no allocation and no UTF-32 intermediate: returns 1
  on success with output bytes in `*out_count`; returns 0 (`*out_count = 0`,
  nothing written) for malformed UTF-8, NULL `out` with non-empty output,
  or capacity too small (size first with `qwu_utf8_nfd_normalize_length`);
  empty input succeeds with 0; `out` must not overlap `bytes`. Examples:
  C3 80 → 41 CC 80; EA B0 81 → E1 84 80 E1 85 A1 E1 86 A8; 61 CC 87 CC A3
  → 61 CC A3 CC 87 (CCC 220 before 230); 61 CC 80 CC A3 → 61 CC A3 CC 80;
  leading marks CC 87 CC A3 → CC A3 CC 87.
  `int qwu_utf8_nfkd_normalize(const uint8_t *bytes, size_t length, uint8_t
  *out, size_t capacity, size_t *out_count)` is the **UTF-8 → UTF-8 NFKD**
  counterpart (per-scalar compatibility decomposition + canonical ordering
  of combining marks): same allocation-free two-pass contract and failure
  semantics as NFD; `*out_count` receives output bytes on success (1) and
  zero on failure. Examples: C3 80 → 41 CC 80; EF AC 81 (ﬁ) → 66 69;
  EF B7 BA (FDFA) → 33 bytes; EA B0 81 → E1 84 80 E1 85 A1 E1 86 A8;
  C2 A0 (NBSP) → 20; EF BC A1 (fullwidth A) → 41; C2 B2 (²) → 32.
  `int qwu_utf16_nfd_normalize(const uint16_t *units, size_t length,
  uint16_t *out, size_t capacity, size_t *out_count)` and
  `qwu_utf16_nfkd_normalize(...)` are the **UTF-16 → UTF-16 NFD / NFKD**
  counterparts with the same allocation-free two-pass contract and failure
  semantics (lone surrogates/truncated pairs → 0, `*out_count = 0`, `out`
  untouched; empty input succeeds with 0; `out` must not overlap `units`).
  Units examples: NFD 00C0 → 0041 0300; AC01 → 1100 1161 11A8; 0061 0307
  0323 → 0061 0323 0307; 0061 0300 0323 → 0061 0323 0300; leading 0307 0323
  → 0323 0307. NFKD 00C0 → 0041 0300; FB01 → 0066 0069; FDFA → 18 units;
  AC01 → 1100 1161 11A8; 00A0 → 0020; 00B2 → 0032; FF21 → 0041.
  `int qwu_utf8_nfc_normalize(const uint8_t *bytes, size_t length, uint8_t
  *out, size_t capacity, size_t *out_count)` and `qwu_utf8_nfkc_normalize`
  are the actual **UTF-8 → UTF-8 NFC / NFKC** normalizers, allocation-free:
  input is decomposed, canonically ordered and composed with the same pair
  composition/blocking rules as `qwu_nfc_normalize` / `qwu_nfkc_normalize`
  (including Hangul L+V and LV+T arithmetic). Ordered decomposed scalars
  are emitted **directly** into `out`: the starter is written at its
  position, combining marks either compose with it in place (already-written
  tail marks are shifted right if the composite starter is longer) or are
  appended; the full decomposition is never staged. Return 1 on success
  with the actual output bytes in `*out_count`; return 0 (`*out_count = 0`,
  `out` untouched) for `out_count == NULL`, malformed UTF-8, NULL `bytes`
  with positive length, NULL `out` with non-empty output, or capacity
  smaller than the **FINAL NFC/NFKC output byte count** (exact count from
  `qwu_utf8_nfc_normalize_length` / `qwu_utf8_nfkc_normalize_length`; now
  `capacity == final length` suffices and these helpers are the exact
  capacity queries). Empty input succeeds with 0; `out` must not
  overlap `bytes`. Examples: NFC 0041 030A → C3 85; 0041 0301 → C3 81;
  E1 84 80 E1 85 A1 → EA B0 80; 0061 0323 0307 → E1 BA A1 0307; 0061 0323
  0300 → E1 BA A1 0300. NFKC EF AC 81 → 66 69; C2 A0 → 20; EF BC A1 → 41;
  E2 91 A0 → 31; 0065 0301 → C3 A9 (é); C3 80 → C3 80.
  `int qwu_utf16_nfc_normalize(const uint16_t *units, size_t length,
  uint16_t *out, size_t capacity, size_t *out_count)` and
  `qwu_utf16_nfkc_normalize(...)` are the **UTF-16 → UTF-16 NFC / NFKC**
  counterparts: allocation-free; ordered decomposed scalars are emitted
  **directly** into `out` and composed with the same pair composition/
  blocking rules (including Hangul L+V and LV+T arithmetic and 1↔2 unit
  starter shifts); the full decomposition is never staged. Same
  success/failure contract: returns 1 with actual output units in
  `*out_count`; returns 0 (`*out_count = 0`, `out` untouched) for
  `out_count == NULL`, malformed UTF-16 (lone surrogates/truncated pairs),
  NULL `units` with positive length, NULL `out` with non-empty output, or
  capacity smaller than the **FINAL NFC/NFKC output unit count** (exact
  count from `qwu_utf16_nfc_normalize_length` /
  `qwu_utf16_nfkc_normalize_length`; `capacity == final length` suffices).
  Empty input succeeds with 0; `out` must not
  overlap `units`. Units examples: NFC 0041 030A → 00C5 (Å); 1100 1161 →
  AC00 (가); 0061 0323 0307 → 1EA1 0307; 0061 0323 0300 → 1EA1 0300.
  NFKC FB01 → 0066 0069; 00A0 → 0020; FF21 → 0041; 2460 → 0031;
  0065 0301 → 00E9 (é); 00C0 → 00C0.
  `int qwu_utf8_normalize(const uint8_t *bytes, size_t length,
  QwuNormalizationForm form, uint8_t *out, size_t capacity, size_t
  *out_count)` and `qwu_utf16_normalize(...)` dispatch to the matching
  encoded normalizer by the same `QwuNormalizationForm` enum used by the
  quick-check functions (`QWU_NF_NFD`, `QWU_NF_NFC`, `QWU_NF_NFKD`,
  `QWU_NF_NFKC`), with identical semantics/failure contract to that
  normalizer (for NFC/NFKC the capacity bound is the final NFC/NFKC output
  length; for NFD/NFKD it is the encoded decomposition length). An enum
  value outside the four named forms returns 0 with
  `*out_count = 0` and `out` untouched (when `out_count != NULL`). Example:
  UTF-8 41 CC 8A with `QWU_NF_NFC` → C3 85; `QWU_NF_NFD` → 41 CC 8A; UTF-16
  {0065, 0301} with `QWU_NF_NFKC` → 00E9; `QWU_NF_NFKD` → 0065 0301.
  `int qwu_utf8_nfkc_casefold(const uint8_t *bytes, size_t length, uint8_t
  *out, size_t capacity, size_t *out_count)` is an allocation-free
  **UTF-8 → UTF-8 NFKC_Casefold** normalizer with the same result as
  `qwu_nfkc_casefold` (per-scalar `qwu_nfkc_casefold_scalar` mapping 0..18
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
  `int qwu_utf16_nfkc_casefold(const uint16_t *units, size_t length,
  uint16_t *out, size_t capacity, size_t *out_count)` is the **UTF-16 →
  UTF-16 NFKC_Casefold** counterpart: same per-scalar mapping, canonical
  ordering and composition (same result as `qwu_nfkc_casefold`), allocation-
  free. Returns 1 with actual output units in `*out_count`; non-empty input
  may produce 0 units. Returns 0 (`*out_count = 0`, `out` untouched) for
  `out_count == NULL`, malformed UTF-16 (lone surrogates/truncated pairs),
  NULL `units` with positive length, NULL `out` with non-empty output, or
  capacity smaller than the **final** output units (the exact count is
  returned by `qwu_utf16_nfkc_casefold_length`; emission composes directly
  in `out`, so `capacity == final length` is sufficient).
  Empty input succeeds with 0; `out` must not overlap `units`. Units
  examples: 00DF → 0073 0073; 1E9E → 0073 0073; 0130 → 0069 0307; FB01 →
  0066 0069; FF21 → 0061; 00AD → 0 units; 00C5 → 00E5; 212B → 00E5; 2460 →
  0031; 03A9 → 03C9; 0065 0301 with capacity 1 → 00E9 (1 unit), with
  capacity 0 → failure untouched.
  `size_t qwu_utf8_nfkc_casefold_length(const uint8_t *bytes, size_t
  length, int *valid)` and `size_t qwu_utf16_nfkc_casefold_length(const
  uint16_t *units, size_t length, int *valid)` return the exact byte/unit
  count that the corresponding NFKC_Casefold function would produce for the
  same valid input (after mapping, canonical ordering and composition)
  without a buffer or allocation — the precise capacity bound for those
  functions. `valid` (optional) is set to 1 for valid input (empty or
  valid-but-empty mapping returns 0 with `*valid = 1`) and to 0 for
  malformed UTF-8/UTF-16 or NULL input with positive length (returns 0).
  Examples: UTF-8 C3 9F → 2; C2 AD → 0 valid; 65 CC 81 → 2; UTF-16 {0130} →
  2; {0065, 0301} → 1.
  `size_t qwu_utf8_nfc_normalize_length(const uint8_t *bytes, size_t
  length, int *valid)`, `qwu_utf8_nfkc_normalize_length(...)`, `size_t
  qwu_utf16_nfc_normalize_length(const uint16_t *units, size_t length, int
  *valid)` and `qwu_utf16_nfkc_normalize_length(...)` return the exact
  **final** byte/unit count the corresponding NFC/NFKC normalizer would
  write (after canonical ordering and composition), computed by counting
  only (no buffer, no allocation; `valid` optional: 1 valid including
  empty, 0 malformed or NULL input with positive length, returns 0 then).
  This final length is exactly the capacity the NFC/NFKC normalizers
  require — they compose directly into `out`, so these helpers are the
  exact capacity queries (`capacity == final length` succeeds; one less
  fails untouched). Examples: UTF-8 65 CC 81 → NFC 2 (C3 A9), NFKC
  2; C3 85 → 2; E2 84 AB → 2; EF AC 81 → NFC 3, NFKC 2; E1 84 80 E1 85 A1
  → NFC 3, NFKC 3. UTF-16 {0065, 0301} → NFC 1, NFKC 1; {FB01} → NFC 1,
  NFKC 2; {1100, 1161} → NFC 1, NFKC 1; {212B} → NFC 1, NFKC 1.
  `size_t qwu_utf8_normalize_length(const uint8_t *bytes, size_t length,
  QwuNormalizationForm form, int *valid)` and `size_t
  qwu_utf16_normalize_length(const uint16_t *units, size_t length,
  QwuNormalizationForm form, int *valid)` dispatch to the four
  output-length helpers by `QwuNormalizationForm`: `QWU_NF_NFD` → encoded
  NFD decomposition length, `QWU_NF_NFKD` → encoded NFKD decomposition
  length, `QWU_NF_NFC` → exact **final** NFC byte/unit count,
  `QWU_NF_NFKC` → exact **final** NFKC count. For NFC/NFKC the value is the
  final length, which is exactly the capacity the NFC/NFKC normalizers
  require; NFD/NFKD values are the decomposition lengths that bound those
  forms. `valid` behaves as in the selected helper;
  an enum value outside the four named forms returns 0 and sets
  `*valid = 0` (when `valid != NULL`). Examples (UTF-8 65 CC 81): NFD 3,
  NFKD 3, NFC 2, NFKC 2; UTF-16 {0065, 0301}: NFD 2, NFKD 2, NFC 1, NFKC 1.
  `size_t qwu_normalize(const uint32_t *scalars, size_t count,
  QwuNormalizationForm form, uint32_t *out, size_t capacity)` is the
  UTF-32 form dispatcher: selects `qwu_nfd_normalize` / `qwu_nfc_normalize`
  / `qwu_nfkd_normalize` / `qwu_nfkc_normalize` by `QwuNormalizationForm`
  and returns that function's scalar count (0 on failure: NULL input/out
  with non-empty work, capacity too small, or invalid form; count == 0
  succeeds with 0). Example: {0041, 030A} with `QWU_NF_NFC` → {00C5};
  `QWU_NF_NFD` → {0041, 030A}; {FB01} with `QWU_NF_NFKC` → {0066, 0069}.
  No UTF-32 encoded normalizer yet.
  `size_t qwu_utf8_casefold_length(const uint8_t *bytes, size_t length, int
  *valid)` and `int qwu_utf8_casefold(const uint8_t *bytes, size_t length,
  uint8_t *out, size_t capacity, size_t *out_count)` perform **full case
  folding directly on UTF-8** (same mappings as `qwu_casefold_scalar` /
  `qwu_casefold`; result is folded but NOT normalized; no UTF-32 buffer or
  allocation). The length helper returns the folded byte count and sets
  `*valid` to 1, or returns 0 with `*valid = 0` for malformed UTF-8 or NULL
  bytes with positive length (0 is also the empty result). The converter
  returns 1 and sets `*out_count` to the bytes written; it returns 0 and sets
  `*out_count = 0` without writing on NULL `out_count`, malformed input, or
  capacity/NULL out too small; length 0 returns 1 with `*out_count = 0`.
  Examples: `"ABC"` → `"abc"`; `"Straße"` (C3 9F) → `"strasse"`; C4 B0 (İ) →
  `69 CC 87`; EF AC 83 (ﬃ) → `"ffi"`.
  `size_t qwu_utf8_case_map_length(const uint8_t *bytes, size_t length,
  QwuCaseMapping mapping, int *valid)` and `int qwu_utf8_case_map(const
  uint8_t *bytes, size_t length, QwuCaseMapping mapping, uint8_t *out, size_t
  capacity, size_t *out_count)` apply **simple case mapping** (`QWU_CASE_LOWER`
  / `UPPER` / `TITLE` via `qwu_case_map_scalar`) directly to UTF-8, with the
  same two-pass conventions as the UTF-8 casefold pair (invalid mapping value,
  malformed UTF-8 or NULL bytes with positive length → 0 / `*valid = 0` or
  failed converter; no special casing, no normalization, no allocation).
  Example: `"café"` UPPER → `"CAFÉ"` (C3 89); lower leaves it unchanged;
  U+01C6 (ǆ) TITLE → U+01C5 (ǅ, C7 85).
  `size_t qwu_utf16_case_map_length(const uint16_t *units, size_t length,
  QwuCaseMapping mapping, int *valid)` and `int qwu_utf16_case_map(const
  uint16_t *units, size_t length, QwuCaseMapping mapping, uint16_t *out,
  size_t capacity, size_t *out_count)` are the **UTF-16 counterparts** of the
  UTF-8 case-map pair (simple single-scalar `qwu_case_map_scalar` mappings
  LOWER/UPPER/TITLE directly on valid UTF-16 units; same two-pass semantics:
  invalid mapping, malformed input — lone surrogates/truncated pairs — or
  NULL units with positive length fail; output counts are UTF-16 units; no
  special casing, no normalization, no allocation). Example: "café" UPPER →
  0043 0041 0046 00C9; U+10400 (D801 DC00) LOWER → U+10428 (D801 DC28).
  `size_t qwu_utf8_simple_casefold_length(const uint8_t *bytes, size_t
  length, int *valid)` and `int qwu_utf8_simple_casefold(const uint8_t *bytes,
  size_t length, uint8_t *out, size_t capacity, size_t *out_count)` perform
  **simple (single-scalar) case folding directly on UTF-8** via
  `qwu_simple_casefold_scalar` (one scalar to one scalar, so the UTF-8 byte
  length may change: ẞ U+1E9E → ß U+00DF shrinks 3 bytes to 2; ß itself
  stays ß; ς → σ; this is not full folding and not normalized). Same
  validation/failure/two-pass conventions as the other encoded converters
  (malformed UTF-8 or NULL bytes with positive length → 0 with `valid = 0` /
  failed converter; insufficient capacity or NULL out → 0, `out_count = 0`,
  nothing written). Example: "ABC" → "abc"; U+10400 → U+10428 (F0 90 90 80 →
  F0 90 90 A8).
  `size_t qwu_utf16_simple_casefold_length(const uint16_t *units, size_t
  length, int *valid)` and `int qwu_utf16_simple_casefold(const uint16_t
  *units, size_t length, uint16_t *out, size_t capacity, size_t *out_count)`
  are the **UTF-16 counterparts** of the simple (single-scalar) casefold
  pair: same `qwu_simple_casefold_scalar` mapping (ẞ U+1E9E → ß U+00DF,
  ß stays ß, Σ/ς → σ, U+10400 → U+10428; not full folding, not normalized),
  same validation/failure/two-pass conventions (lone surrogates/truncated
  pairs are malformed). Simple folding maps one scalar to one scalar, so the
  UTF-16 unit count never changes. Example: "ABC" → "abc"; 1E9E → 00DF;
  D801 DC00 → D801 DC28.
  `size_t qwu_utf16_casefold_length(const uint16_t *units, size_t length,
  int *valid)` and `int qwu_utf16_casefold(const uint16_t *units, size_t
  length, uint16_t *out, size_t capacity, size_t *out_count)` are the
  **UTF-16 counterparts** (full case folding directly on UTF-16 units; same
  two-pass semantics: length helper returns the folded unit count and
  `*valid = 1`, or 0 with `*valid = 0` for malformed input — lone surrogates
  or truncated pairs — or NULL units with positive length; converter returns
  1 and sets `*out_count` to units written, 0 with `*out_count = 0` and no
  writes on failure; result is folded, NOT normalized). Examples: "ABC" →
  "abc"; "Straße" (0053 0074 0072 0061 00DF 0065) → "strasse" (7 units); 0130
  → 0069 0307; FB03 → 0066 0066 0069; D801 DC00 (U+10400) → D801 DC28
  (U+10428). `qwu_vertical_orientation` returns the single-valued
  **`Vertical_Orientation` (vo)** enum from `VerticalOrientation.txt`
  (`QwuVerticalOrientation`: `QWU_VO_R = 0`, `TR = 1`, `TU = 2`, `U = 3`).
  `@missing` default is R (Rotated); all ASCII scalars are R. Explicit
  records cover 358,195 scalars in 896 merged ranges; the **755,917**
  unlisted scalars default to R. Totals: R **781,387** (25,470 explicitly
  listed + 755,917 unlisted), TR **51** (16 merged ranges: 2018..2019,
  201C..201D, 2329..232A, 3008..3011, ...), TU **163** (40 ranges:
  3001..3002, 3041, 3043, ...), U **332,511** (136 ranges: 00A7, 00A9,
  00AE, 00B1, 00BC..00BE, 00D7, ..., 20000..2FFFD, 30000..3FFFD,
  F0000..FFFFD, 100000..10FFFD). Samples: 00A7, 3000, 1F600, 20000 are U;
  0378, 10FFFF, E0100, FF61 are R. Pure code-point values — not vertical
  text layout or glyph rotation.
  `qwu_word_break` returns the single-valued **`Word_Break` (WB)** enum from
  `auxiliary/WordBreakProperty.txt` (`QwuWordBreak`: `QWU_WB_OTHER = 0`,
  `ALETTER = 1`, `CR = 2`, `DOUBLE_QUOTE = 3`, `EXTEND = 4`,
  `EXTENDNUMLET = 5`, `FORMAT = 6`, `HEBREW_LETTER = 7`, `KATAKANA = 8`,
  `LF = 9`, `MIDLETTER = 10`, `MIDNUM = 11`, `MIDNUMLET = 12`, `NEWLINE = 13`,
  `NUMERIC = 14`, `REGIONAL_INDICATOR = 15`, `SINGLE_QUOTE = 16`,
  `WSEGSPACE = 17`, `ZWJ = 18`). `@missing` default is Other. Listed records
  cover **38,516 scalars in 1,114 merged ranges**; the remaining
  **1,075,596** scalars are OTHER (default). Counts: ALetter 34,488
  (610 ranges), CR 1, Double_Quote 1, Extend 2,684 (337), ExtendNumLet 11
  (7), Format 58 (13), Hebrew_Letter 75 (10), Katakana 337 (16), LF 1,
  MidLetter 9, MidNum 13 (12), MidNumLet 7 (6), Newline 5 (3: 000B..000C,
  0085, 2028, 2029), Numeric 784 (79), Regional_Indicator 26, Single_Quote 1,
  WSegSpace 14 (6), ZWJ 1. ASCII: ALetter 52, CR 1, Double_Quote 1,
  ExtendNumLet 1, LF 1, MidLetter 1, MidNum 2, MidNumLet 1, Newline 2,
  Numeric 10, Single_Quote 1, WSegSpace 1, Other 54. Pure code-point
  values — not UAX #29 word boundary rules and not word segmentation.
  The tables are
  shipped in
  `src/unicode.c`.
- This release does not claim full Unicode normalization, case folding,
  grapheme segmentation, or complete UAX #9 bidi processing. Those capabilities
  require separately reviewed data and algorithms.
- Functions are reentrant and thread-safe. Ligature expansion returns pointers
  to immutable static arrays valid for process lifetime.

## Quick start

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
ctest --test-dir build --output-on-failure
cmake --install build --prefix /some/empty/prefix
```

`-DQUIREWISE_UNICODE_BUILD_SHARED=ON` selects a shared library. Consumers use:

```cmake
find_package(QuirewiseUnicode CONFIG REQUIRED)
target_link_libraries(app PRIVATE Quirewise::Unicode)
```

```c
#include "quirewise/unicode/unicode.h"

QwuBidiClass cls = qwu_bidi_class(0x05D0u); /* QWU_BIDI_R */
int ligature = qwu_is_latin_ligature_sequence((const uint32_t[]){'f', 'i'}, 2);
```

See [docs/API.md](docs/API.md) for the public surface grouped by area (the
header carries exact signatures and range semantics), and
[CHANGELOG.md](CHANGELOG.md) for the release history and limits.

## Tests

The C suite (1,445 checks) covers property table endpoints and out-of-range
scalars, bidi/Indic rules, normalization and quick checks, case folding and
case mapping, UAX #29 grapheme/word/sentence counts and boundary offsets,
UTF-8/UTF-16 validation, conversion, input/output sizing, scalar
offset/index mapping, random access, numeric properties, deterministic
randomized consistency checks and official file-driven conformance suites:
UAX #29 `GraphemeBreakTest.txt` (853 rows), `WordBreakTest.txt` (1,944 rows)
and `SentenceBreakTest.txt` (512 rows) through the scalar count and
boundary-offset APIs, plus `qwu_grapheme_boundaries_utf8`/`_utf16` for the
grapheme rows
(`quirewise_unicode_uax29_conformance_test`, all **3,309** rows/0 failures);
`CaseFolding.txt` C/F rows (1,606 mappings; 34 S/T rows outside the full
case-fold contract) through `qwu_casefold`
(`quirewise_unicode_casefold_conformance_test`, 0 failures);
`DerivedNormalizationProps.txt` NFKC_CF rows (6,271 rows covering 10,671
scalars, including scalar ranges and empty removals) through
`qwu_nfkc_casefold` (`quirewise_unicode_nfkc_cf_conformance_test`, 0
failures);
UAX #14 `LineBreakTest-18.txt` (`quirewise_unicode_linebreak_test`); and
`NormalizationTest-18.txt` for encoded UTF-8/UTF-16 normalization
(`quirewise_unicode_normalization_conformance_test`).
The C++ smoke test exercises the newer encoded/boundary/
length APIs from C++11; the quickstart example is registered as a CTest when
`QUIREWISE_UNICODE_BUILD_EXAMPLES=ON`; the fresh-prefix install-consumer test
verifies CMake package consumption without unrelated Quirewise libraries.

## Attribution

Quirewise Unicode is licensed under [Apache-2.0](LICENSE). Earlier Quirewise code retains the following notice.

```text
MIT License

Copyright (c) 2026 Quirewise contributors

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
```
