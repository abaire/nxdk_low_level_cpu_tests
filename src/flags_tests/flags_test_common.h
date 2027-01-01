#ifndef NXDK_LOW_LEVEL_CPU_TESTS_FLAGS_TEST_COMMON_H
#define NXDK_LOW_LEVEL_CPU_TESTS_FLAGS_TEST_COMMON_H

#include <array>
#include <cstdint>

#include "test_log.h"

//! The six EFLAGS status flags: CF (0x001), PF (0x004), AF (0x010),
//! ZF (0x040), SF (0x080) and OF (0x800).
constexpr uint32_t kStatusFlags = 0x8D5;

//! Every case runs once from each of these status flag states: all clear and
//! all set. The other EFLAGS bits keep their current values.
constexpr uint32_t kInputFlags[2] = {0, kStatusFlags};

//! The result and masked status flags of one run of an instruction.
struct FlagsOutcome {
  uint64_t result;
  uint32_t flags;
};

inline uint32_t ReadEflags() {
  uint32_t eflags;
  __asm__ __volatile__(
      "pushfd\n\t"
      "pop %0\n\t"
      : "=r"(eflags));
  return eflags;
}

//! Runs `op` once from each of kInputFlags into `out`.
//!
//! `op(eflags)` loads `eflags` with `popfd`, runs the instruction under test,
//! stores EFLAGS back into `eflags` with `pushfd` in the same asm statement and
//! returns the instruction's result.
template <typename Op>
void RunFromBothFlagStates(Op&& op, FlagsOutcome out[2]) {
  const uint32_t base = ReadEflags() & ~kStatusFlags;
  for (int i = 0; i < 2; ++i) {
    uint32_t eflags = base | kInputFlags[i];
    out[i].result = op(eflags);
    out[i].flags = eflags & kStatusFlags;
  }
}

//! xorshift32 generator with a fixed seed, so every run uses the same
//! operands.
class FlagsPrng {
 public:
  explicit FlagsPrng(uint32_t seed) : state_(seed) {}

  uint32_t Next() {
    state_ ^= state_ << 13;
    state_ ^= state_ >> 17;
    state_ ^= state_ << 5;
    return state_;
  }

 private:
  uint32_t state_;
};

//! Returns 0, 1, the sign-bit edges (0x7F.., 0x80..), all ones and two
//! pseudo-random values for the operand width of `T`.
template <typename T>
std::array<T, 7> EdgeOperands(FlagsPrng& prng) {
  constexpr T kSignBit = static_cast<T>(T(1) << (sizeof(T) * 8 - 1));
  return {T(0),
          T(1),
          static_cast<T>(kSignBit - 1),
          kSignBit,
          static_cast<T>(~T(0)),
          static_cast<T>(prng.Next()),
          static_cast<T>(prng.Next())};
}

//! Shift and rotate counts: every count 0-31 plus counts above 31, which the
//! CPU masks to 5 bits.
constexpr uint8_t kShiftCounts[] = {
    0,  1,  2,  3,  4,  5,  6,  7,  8,  9,  10, 11, 12, 13, 14, 15, 16, 17,
    18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 63, 255};

//! Logs one case as an info event. `...` holds the case's operand fields as
//! key/value pairs. `r_clr`/`f_clr` are the result and output status flags
//! from the all-clear input state, `r_set`/`f_set` from the all-set state.
#define LOG_FLAGS_CASE(op, width, out, result_hex, ...)                   \
  TEST_INFO_EX(                                                           \
      TestFields("op", op, "width", width, __VA_ARGS__, "r_clr",          \
                 result_hex(out[0].result), "f_clr", Hex32(out[0].flags), \
                 "r_set", result_hex(out[1].result), "f_set",             \
                 Hex32(out[1].flags)),                                    \
      "%s %d", op, width)

//! Logs the input status flag states once per test.
#define LOG_FLAGS_INPUT_STATES()                                        \
  TEST_INFO_EX(                                                         \
      TestFields("flags_in_clr", Hex32(kInputFlags[0]), "flags_in_set", \
                 Hex32(kInputFlags[1]), "mask", Hex32(kStatusFlags)),   \
      "Input status flags")

#endif  // NXDK_LOW_LEVEL_CPU_TESTS_FLAGS_TEST_COMMON_H
