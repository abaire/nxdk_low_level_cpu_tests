#ifndef NXDK_LOW_LEVEL_CPU_TESTS_TEST_FLAGS_MUL_DIV_H
#define NXDK_LOW_LEVEL_CPU_TESTS_TEST_FLAGS_MUL_DIV_H

//! Records the status flags the Pentium III leaves after the multiply
//! instructions, whose SF, ZF, AF and PF outputs the Intel manuals list as
//! undefined.
//!
//! Each case runs from all status flags clear and all set and logs the
//! operands, result and output flags; there are no expected values yet.
//!
//! Records:
//! 1. `mul r/m8`, `r/m16`, `r/m32` over every pair of edge and pseudo-random
//!    operands (result: AX, DX:AX or EDX:EAX).
//! 2. One-operand `imul` over the same pairs and widths.
//! 3. Two-operand `imul r16, r/m16` and `imul r32, r/m32` over the same pairs.
//! 4. Three-operand `imul r, r/m, imm` (16- and 32-bit) with 8-bit immediates
//!    -1, 3, 0x7F, -128 and one full-width immediate.
struct TestFlagsMultiply {
  static constexpr const char* Name() { return "Flags: MUL/IMUL"; }
  static constexpr const char* Source() { return __FILE__; }
  static bool Test();
};

//! Records the status flags the Pentium III leaves after the divide
//! instructions, all of whose status flag outputs (CF, OF, SF, ZF, AF, PF) the
//! Intel manuals list as undefined.
//!
//! Only dividend/divisor pairs whose quotient fits the destination are run, so
//! no case raises #DE.
//!
//! Records:
//! 1. `div r/m8`, `r/m16`, `r/m32` (result: AH:AL, DX:AX or EDX:EAX, i.e.
//!    remainder above quotient).
//! 2. `idiv r/m8`, `r/m16`, `r/m32`, skipping quotients of exactly the most
//!    negative value.
struct TestFlagsDivide {
  static constexpr const char* Name() { return "Flags: DIV/IDIV"; }
  static constexpr const char* Source() { return __FILE__; }
  static bool Test();
};

#endif  // NXDK_LOW_LEVEL_CPU_TESTS_TEST_FLAGS_MUL_DIV_H
