#ifndef NXDK_LOW_LEVEL_CPU_TESTS_TEST_FLAGS_SHIFT_ROTATE_H
#define NXDK_LOW_LEVEL_CPU_TESTS_TEST_FLAGS_SHIFT_ROTATE_H

//! Records the status flags the Pentium III leaves after the shift and rotate
//! instructions. The Intel manuals list AF (for a non-zero count) and OF (for a
//! count above 1) as undefined for the shifts, and OF (for a count above 1) as
//! undefined for the rotates.
//!
//! Each case runs from all status flags clear and all set and logs the value,
//! count, result and output flags; there are no expected values yet.
//!
//! Records, for 8-, 16- and 32-bit register operands shifted by CL with every
//! count 0-31 plus 32, 33, 63 and 255 (masked to 5 bits by the CPU; for the
//! 8- and 16-bit rotates through carry this also shows the modulo 9 / modulo
//! 17 behavior), over a sign-bit edge value and a pseudo-random value:
//! 1. `shl` (the same opcode as `sal`).
//! 2. `shr`.
//! 3. `sar`.
//! 4. `rol`.
//! 5. `ror`.
//! 6. `rcl`.
//! 7. `rcr`.
struct TestFlagsShiftRotate {
  static constexpr const char* Name() { return "Flags: shifts/rotates"; }
  static constexpr const char* Source() { return __FILE__; }
  static bool Test();
};

//! Records the status flags the Pentium III leaves after the double-precision
//! shifts. The Intel manuals list AF (for a non-zero count) and OF (for a count
//! above 1) as undefined, and all status flags and the destination as
//! undefined when the count exceeds the operand size.
//!
//! Each case runs from all status flags clear and all set and logs the
//! destination, source, count, result and output flags; there are no expected
//! values yet.
//!
//! Records, for 16- and 32-bit register operands shifted by CL with every count
//! 0-31 plus 32, 33, 63 and 255, over two destination/source pairs:
//! 1. `shld`.
//! 2. `shrd`.
struct TestFlagsDoubleShift {
  static constexpr const char* Name() { return "Flags: SHLD/SHRD"; }
  static constexpr const char* Source() { return __FILE__; }
  static bool Test();
};

#endif  // NXDK_LOW_LEVEL_CPU_TESTS_TEST_FLAGS_SHIFT_ROTATE_H
