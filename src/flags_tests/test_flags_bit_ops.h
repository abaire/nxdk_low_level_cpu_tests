#ifndef NXDK_LOW_LEVEL_CPU_TESTS_TEST_FLAGS_BIT_OPS_H
#define NXDK_LOW_LEVEL_CPU_TESTS_TEST_FLAGS_BIT_OPS_H

//! Records the status flags and results the Pentium III leaves after the bit
//! scan instructions. The Intel manuals list CF, OF, SF, AF and PF as
//! undefined, and the destination as undefined when the source is 0.
//!
//! Each case runs from all status flags clear and all set and logs the source,
//! prior destination, result and output flags; there are no expected values
//! yet.
//!
//! Records, for 16- and 32-bit register operands over zero, one, edge,
//! single-bit and pseudo-random sources, each from two different prior
//! destination values:
//! 1. `bsf`.
//! 2. `bsr`.
struct TestFlagsBitScan {
  static constexpr const char* Name() { return "Flags: BSF/BSR"; }
  static constexpr const char* Source() { return __FILE__; }
  static bool Test();
};

//! Records the status flags the Pentium III leaves after the bit test
//! instructions, whose OF, SF, AF and PF outputs the Intel manuals list as
//! undefined.
//!
//! Each case runs from all status flags clear and all set and logs the value,
//! bit offset, result and output flags; there are no expected values yet.
//!
//! Records, for 16- and 32-bit operands, bit offsets 0, 1, 7, 8, 15, 16, 31,
//! 32, 33 and 63 in a register, and values 0 and a pseudo-random value:
//! 1. `bt`, `bts`, `btr`, `btc` with a register destination (offset masked to
//!    the operand size by the CPU; result: the register).
//! 2. `bt`, `bts`, `btr`, `btc` with a memory destination (offset addresses
//!    beyond the operand; the value fills both halves of an 8-byte buffer;
//!    result: the buffer).
struct TestFlagsBitTest {
  static constexpr const char* Name() { return "Flags: BT/BTS/BTR/BTC"; }
  static constexpr const char* Source() { return __FILE__; }
  static bool Test();
};

//! Records the result of `bswap` with a 16-bit operand (0x66 prefix), which the
//! Intel manuals list as undefined, and the status flags around it.
//!
//! Records:
//! 1. `bswap ax` over four 32-bit EAX values (result: EAX).
struct TestFlagsBswap16 {
  static constexpr const char* Name() { return "Flags: BSWAP r16"; }
  static constexpr const char* Source() { return __FILE__; }
  static bool Test();
};

#endif  // NXDK_LOW_LEVEL_CPU_TESTS_TEST_FLAGS_BIT_OPS_H
