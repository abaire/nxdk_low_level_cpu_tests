#ifndef NXDK_LOW_LEVEL_CPU_TESTS_TEST_FLAGS_LOGIC_H
#define NXDK_LOW_LEVEL_CPU_TESTS_TEST_FLAGS_LOGIC_H

//! Records the status flags the Pentium III leaves after the logical
//! instructions, whose AF output the Intel manuals list as undefined.
//!
//! Each case runs from all status flags clear and all set and logs the
//! operands, result and output flags; there are no expected values yet.
//!
//! Records, for 8-, 16- and 32-bit register operands over pairs of edge and
//! pseudo-random values:
//! 1. `and`.
//! 2. `or`.
//! 3. `xor`.
//! 4. `test` (result: the unchanged first operand).
struct TestFlagsLogic {
  static constexpr const char* Name() { return "Flags: AND/OR/XOR/TEST"; }
  static constexpr const char* Source() { return __FILE__; }
  static bool Test();
};

#endif  // NXDK_LOW_LEVEL_CPU_TESTS_TEST_FLAGS_LOGIC_H
