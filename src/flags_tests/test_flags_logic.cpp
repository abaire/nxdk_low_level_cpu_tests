#include "flags_tests/test_flags_logic.h"

#include <cstdint>

#include "flags_tests/flags_test_common.h"

#define DEFINE_LOGIC_FN(NAME, INSN)               \
  template <typename T>                           \
  static T NAME(T dst, T src, uint32_t& eflags) { \
    __asm__ __volatile__(                         \
        "push %[f]\n\t"                           \
        "popfd\n\t" INSN                          \
        " %[d], %[s]\n\t"                         \
        "pushfd\n\t"                              \
        "pop %[f]\n\t"                            \
        : [d] "+q"(dst), [f] "+r"(eflags)         \
        : [s] "q"(src)                            \
        : "cc");                                  \
    return dst;                                   \
  }

DEFINE_LOGIC_FN(And, "and")
DEFINE_LOGIC_FN(Or, "or")
DEFINE_LOGIC_FN(Xor, "xor")
DEFINE_LOGIC_FN(Test, "test")

#undef DEFINE_LOGIC_FN

template <typename T>
static void RecordLogicOp(const char* op, T (*fn)(T, T, uint32_t&),
                          const std::array<T, 7>& operands) {
  constexpr int kWidth = sizeof(T) * 8;
  constexpr size_t kCount = 7;
  FlagsOutcome out[2];
  for (size_t i = 0; i < kCount; ++i) {
    for (size_t step : {0, 1, 3}) {
      const T a = operands[i];
      const T b = operands[(i + step) % kCount];
      RunFromBothFlagStates([&](uint32_t& f) { return fn(a, b, f); }, out);
      LOG_FLAGS_CASE(op, kWidth, out, Hex32, "a", Hex32(a), "b", Hex32(b));
    }
  }
}

template <typename T>
static void RecordAllLogicOps(FlagsPrng& prng) {
  const auto operands = EdgeOperands<T>(prng);
  RecordLogicOp<T>("and", And<T>, operands);
  RecordLogicOp<T>("or", Or<T>, operands);
  RecordLogicOp<T>("xor", Xor<T>, operands);
  RecordLogicOp<T>("test", Test<T>, operands);
}

bool TestFlagsLogic::Test() {
  LOG_FLAGS_INPUT_STATES();
  FlagsPrng prng(0x4C4F4731);
  RecordAllLogicOps<uint8_t>(prng);
  RecordAllLogicOps<uint16_t>(prng);
  RecordAllLogicOps<uint32_t>(prng);
  return true;
}
