#ifndef NXDK_LOW_LEVEL_CPU_TESTS_TEST_FLAGS_BCD_H
#define NXDK_LOW_LEVEL_CPU_TESTS_TEST_FLAGS_BCD_H

//! Records the status flags the Pentium III leaves after the decimal adjust
//! instructions. The Intel manuals list OF, SF, ZF and PF as undefined for
//! `aaa`/`aas`, OF for `daa`/`das`, and OF, AF and CF for `aam`/`aad`.
//!
//! Each case runs from all status flags clear and all set (so AF and CF, which
//! `aaa`, `aas`, `daa` and `das` read, are both 0 or both 1) and logs the input
//! AX, result and output flags; there are no expected values yet.
//!
//! Records, over AL values combining low nibbles 0, 9, A, F with high nibbles
//! 0, 7, 8, 9, A, F:
//! 1. `aaa` and `aas` with AH = 0x12 (result: AX).
//! 2. `daa` and `das` (result: AL).
//! 3. `aam` with immediates 10, 16 and 255 (result: AX).
//! 4. `aad` with immediates 10, 16 and 255 over AX values combining AH 0x00,
//!    0x01, 0x09, 0x0F, 0x19, 0xFF with AL 0x00, 0x09, 0x7F, 0xFF (result: AX).
struct TestFlagsBcd {
  static constexpr const char* Name() {
    return "Flags: AAA/AAS/DAA/DAS/AAM/AAD";
  }
  static constexpr const char* Source() { return __FILE__; }
  static bool Test();
};

#endif  // NXDK_LOW_LEVEL_CPU_TESTS_TEST_FLAGS_BCD_H
