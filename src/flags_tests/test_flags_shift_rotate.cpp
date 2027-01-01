#include "flags_tests/test_flags_shift_rotate.h"

#include <cstdint>

#include "flags_tests/flags_test_common.h"

#define DEFINE_SHIFT_FN(NAME, INSN)                         \
  template <typename T>                                     \
  static T NAME(T value, uint8_t count, uint32_t& eflags) { \
    __asm__ __volatile__(                                   \
        "push %[f]\n\t"                                     \
        "popfd\n\t" INSN                                    \
        " %[v], %[c]\n\t"                                   \
        "pushfd\n\t"                                        \
        "pop %[f]\n\t"                                      \
        : [v] "+q"(value), [f] "+r"(eflags)                 \
        : [c] "c"(count)                                    \
        : "cc");                                            \
    return value;                                           \
  }

DEFINE_SHIFT_FN(Shl, "shl")
DEFINE_SHIFT_FN(Shr, "shr")
DEFINE_SHIFT_FN(Sar, "sar")
DEFINE_SHIFT_FN(Rol, "rol")
DEFINE_SHIFT_FN(Ror, "ror")
DEFINE_SHIFT_FN(Rcl, "rcl")
DEFINE_SHIFT_FN(Rcr, "rcr")

#undef DEFINE_SHIFT_FN

#define DEFINE_DOUBLE_SHIFT_FN(NAME, INSN)                       \
  template <typename T>                                          \
  static T NAME(T dst, T src, uint8_t count, uint32_t& eflags) { \
    __asm__ __volatile__(                                        \
        "push %[f]\n\t"                                          \
        "popfd\n\t" INSN                                         \
        " %[d], %[s], %[c]\n\t"                                  \
        "pushfd\n\t"                                             \
        "pop %[f]\n\t"                                           \
        : [d] "+r"(dst), [f] "+r"(eflags)                        \
        : [s] "r"(src), [c] "c"(count)                           \
        : "cc");                                                 \
    return dst;                                                  \
  }

DEFINE_DOUBLE_SHIFT_FN(Shld, "shld")
DEFINE_DOUBLE_SHIFT_FN(Shrd, "shrd")

#undef DEFINE_DOUBLE_SHIFT_FN

template <typename T>
static void RecordShiftOp(const char* op, T (*fn)(T, uint8_t, uint32_t&),
                          const T (&values)[2]) {
  constexpr int kWidth = sizeof(T) * 8;
  FlagsOutcome out[2];
  for (T v : values) {
    for (uint8_t c : kShiftCounts) {
      RunFromBothFlagStates([&](uint32_t& f) { return fn(v, c, f); }, out);
      LOG_FLAGS_CASE(op, kWidth, out, Hex32, "a", Hex32(v), "count", c);
    }
  }
}

template <typename T>
static void RecordAllShiftOps(FlagsPrng& prng) {
  constexpr T kSignBit = static_cast<T>(T(1) << (sizeof(T) * 8 - 1));
  const T values[2] = {static_cast<T>(kSignBit | 1),
                       static_cast<T>(prng.Next())};
  RecordShiftOp<T>("shl", Shl<T>, values);
  RecordShiftOp<T>("shr", Shr<T>, values);
  RecordShiftOp<T>("sar", Sar<T>, values);
  RecordShiftOp<T>("rol", Rol<T>, values);
  RecordShiftOp<T>("ror", Ror<T>, values);
  RecordShiftOp<T>("rcl", Rcl<T>, values);
  RecordShiftOp<T>("rcr", Rcr<T>, values);
}

bool TestFlagsShiftRotate::Test() {
  LOG_FLAGS_INPUT_STATES();
  FlagsPrng prng(0x53484631);
  RecordAllShiftOps<uint8_t>(prng);
  RecordAllShiftOps<uint16_t>(prng);
  RecordAllShiftOps<uint32_t>(prng);
  return true;
}

template <typename T>
static void RecordDoubleShiftOp(const char* op,
                                T (*fn)(T, T, uint8_t, uint32_t&),
                                const T (&pairs)[2][2]) {
  constexpr int kWidth = sizeof(T) * 8;
  FlagsOutcome out[2];
  for (const auto& pair : pairs) {
    for (uint8_t c : kShiftCounts) {
      RunFromBothFlagStates(
          [&](uint32_t& f) { return fn(pair[0], pair[1], c, f); }, out);
      LOG_FLAGS_CASE(op, kWidth, out, Hex32, "a", Hex32(pair[0]), "b",
                     Hex32(pair[1]), "count", c);
    }
  }
}

template <typename T>
static void RecordAllDoubleShiftOps(FlagsPrng& prng) {
  constexpr T kSignBit = static_cast<T>(T(1) << (sizeof(T) * 8 - 1));
  const T pairs[2][2] = {
      {static_cast<T>(kSignBit | 1), static_cast<T>(0x5A5A5A5A)},
      {static_cast<T>(prng.Next()), static_cast<T>(prng.Next())}};
  RecordDoubleShiftOp<T>("shld", Shld<T>, pairs);
  RecordDoubleShiftOp<T>("shrd", Shrd<T>, pairs);
}

bool TestFlagsDoubleShift::Test() {
  LOG_FLAGS_INPUT_STATES();
  FlagsPrng prng(0x53484431);
  RecordAllDoubleShiftOps<uint16_t>(prng);
  RecordAllDoubleShiftOps<uint32_t>(prng);
  return true;
}
