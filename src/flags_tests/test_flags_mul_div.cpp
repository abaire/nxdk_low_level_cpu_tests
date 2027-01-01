#include "flags_tests/test_flags_mul_div.h"

#include <cstdint>

#include "flags_tests/flags_test_common.h"

// One-operand forms taking AL/AX/EAX (and AH/DX/EDX for DIV/IDIV) and the
// source in CL/CX/ECX. Each returns the register pair after the instruction,
// high half above low half.
#define DEFINE_ACC_FNS(NAME, INSN)                                 \
  static uint64_t NAME##8(uint8_t hi, uint8_t lo, uint8_t src,     \
                          uint32_t & eflags) {                     \
    uint16_t ax = static_cast<uint16_t>(hi << 8 | lo);             \
    __asm__ __volatile__(                                          \
        "push %[f]\n\t"                                            \
        "popfd\n\t" INSN                                           \
        " %[s]\n\t"                                                \
        "pushfd\n\t"                                               \
        "pop %[f]\n\t"                                             \
        : "+a"(ax), [f] "+r"(eflags)                               \
        : [s] "c"(src)                                             \
        : "cc");                                                   \
    return ax;                                                     \
  }                                                                \
  static uint64_t NAME##16(uint16_t hi, uint16_t lo, uint16_t src, \
                           uint32_t & eflags) {                    \
    __asm__ __volatile__(                                          \
        "push %[f]\n\t"                                            \
        "popfd\n\t" INSN                                           \
        " %[s]\n\t"                                                \
        "pushfd\n\t"                                               \
        "pop %[f]\n\t"                                             \
        : "+a"(lo), "+d"(hi), [f] "+r"(eflags)                     \
        : [s] "c"(src)                                             \
        : "cc");                                                   \
    return static_cast<uint32_t>(hi) << 16 | lo;                   \
  }                                                                \
  static uint64_t NAME##32(uint32_t hi, uint32_t lo, uint32_t src, \
                           uint32_t & eflags) {                    \
    __asm__ __volatile__(                                          \
        "push %[f]\n\t"                                            \
        "popfd\n\t" INSN                                           \
        " %[s]\n\t"                                                \
        "pushfd\n\t"                                               \
        "pop %[f]\n\t"                                             \
        : "+a"(lo), "+d"(hi), [f] "+r"(eflags)                     \
        : [s] "c"(src)                                             \
        : "cc");                                                   \
    return static_cast<uint64_t>(hi) << 32 | lo;                   \
  }

DEFINE_ACC_FNS(Mul, "mul")
DEFINE_ACC_FNS(Imul, "imul")
DEFINE_ACC_FNS(Div, "div")
DEFINE_ACC_FNS(Idiv, "idiv")

#undef DEFINE_ACC_FNS

template <typename T>
static T Imul2(T dst, T src, uint32_t& eflags) {
  __asm__ __volatile__(
      "push %[f]\n\t"
      "popfd\n\t"
      "imul %[d], %[s]\n\t"
      "pushfd\n\t"
      "pop %[f]\n\t"
      : [d] "+r"(dst), [f] "+r"(eflags)
      : [s] "r"(src)
      : "cc");
  return dst;
}

template <int kImm, typename T>
static T Imul3(T src, uint32_t& eflags) {
  T dst;
  __asm__ __volatile__(
      "push %[f]\n\t"
      "popfd\n\t"
      "imul %[d], %[s], %[i]\n\t"
      "pushfd\n\t"
      "pop %[f]\n\t"
      : [d] "=&r"(dst), [f] "+r"(eflags)
      : [s] "r"(src), [i] "i"(kImm)
      : "cc");
  return dst;
}

template <typename T>
static LogValue HexOperand(T v) {
  return Hex32(v);
}

template <typename T>
static LogValue HexPair(uint64_t v) {
  return sizeof(T) == 4 ? Hex64(v) : Hex32(static_cast<uint32_t>(v));
}

template <typename T>
static void RecordAccOp(const char* op, uint64_t (*fn)(T, T, T, uint32_t&),
                        const std::array<T, 7>& operands) {
  constexpr int kWidth = sizeof(T) * 8;
  FlagsOutcome out[2];
  for (T a : operands) {
    for (T b : operands) {
      RunFromBothFlagStates([&](uint32_t& f) { return fn(0, a, b, f); }, out);
      LOG_FLAGS_CASE(op, kWidth, out, HexPair<T>, "a", HexOperand(a), "b",
                     HexOperand(b));
    }
  }
}

template <typename T>
static void RecordImul2(const std::array<T, 7>& operands) {
  constexpr int kWidth = sizeof(T) * 8;
  FlagsOutcome out[2];
  for (T a : operands) {
    for (T b : operands) {
      RunFromBothFlagStates([&](uint32_t& f) { return Imul2<T>(a, b, f); },
                            out);
      LOG_FLAGS_CASE("imul2", kWidth, out, Hex32, "a", HexOperand(a), "b",
                     HexOperand(b));
    }
  }
}

template <int kImm, typename T>
static void RecordImul3(const std::array<T, 7>& operands) {
  constexpr int kWidth = sizeof(T) * 8;
  FlagsOutcome out[2];
  for (T a : operands) {
    RunFromBothFlagStates([&](uint32_t& f) { return Imul3<kImm, T>(a, f); },
                          out);
    LOG_FLAGS_CASE("imul3", kWidth, out, Hex32, "a", HexOperand(a), "imm",
                   Hex32(static_cast<uint32_t>(kImm)));
  }
}

template <int kWideImm, typename T>
static void RecordImul3All(const std::array<T, 7>& operands) {
  RecordImul3<-1>(operands);
  RecordImul3<3>(operands);
  RecordImul3<0x7F>(operands);
  RecordImul3<-128>(operands);
  RecordImul3<kWideImm>(operands);
}

bool TestFlagsMultiply::Test() {
  LOG_FLAGS_INPUT_STATES();
  FlagsPrng prng(0x4D554C31);
  const auto ops8 = EdgeOperands<uint8_t>(prng);
  const auto ops16 = EdgeOperands<uint16_t>(prng);
  const auto ops32 = EdgeOperands<uint32_t>(prng);

  RecordAccOp<uint8_t>("mul", Mul8, ops8);
  RecordAccOp<uint16_t>("mul", Mul16, ops16);
  RecordAccOp<uint32_t>("mul", Mul32, ops32);
  RecordAccOp<uint8_t>("imul", Imul8, ops8);
  RecordAccOp<uint16_t>("imul", Imul16, ops16);
  RecordAccOp<uint32_t>("imul", Imul32, ops32);
  RecordImul2(ops16);
  RecordImul2(ops32);
  RecordImul3All<0x1234>(ops16);
  RecordImul3All<0x12345>(ops32);
  return true;
}

//! Returns true if `hi:lo / divisor` does not raise #DE. Signed quotients of
//! exactly the most negative value are treated as faulting too.
template <typename T>
static bool DivisionFits(bool is_signed, T hi, T lo, T divisor) {
  constexpr int kWidth = sizeof(T) * 8;
  if (divisor == 0) {
    return false;
  }
  if (!is_signed) {
    return hi < divisor;
  }
  const uint64_t raw = static_cast<uint64_t>(hi) << kWidth | lo;
  const int64_t dividend =
      static_cast<int64_t>(raw << (64 - 2 * kWidth)) >> (64 - 2 * kWidth);
  const int64_t d =
      static_cast<int64_t>(static_cast<uint64_t>(divisor) << (64 - kWidth)) >>
      (64 - kWidth);
  const int64_t q = dividend / d;
  const int64_t limit = int64_t(1) << (kWidth - 1);
  return q > -limit && q < limit;
}

template <typename T>
static void RecordDivOp(const char* op, bool is_signed,
                        uint64_t (*fn)(T, T, T, uint32_t&), FlagsPrng& prng) {
  constexpr int kWidth = sizeof(T) * 8;
  constexpr T kSignBit = static_cast<T>(T(1) << (kWidth - 1));
  constexpr T kOnes = static_cast<T>(~T(0));
  const T divisors[] = {T(1),
                        T(2),
                        T(3),
                        static_cast<T>(kSignBit - 1),
                        kSignBit,
                        kOnes,
                        static_cast<T>(prng.Next()),
                        static_cast<T>(prng.Next() >> (kWidth / 2))};
  const T dividends[][2] = {
      {0, 0},
      {0, 1},
      {0, kOnes},
      {0, kSignBit},
      {1, 0},
      {kOnes, kOnes},
      {kOnes, kSignBit},
      {static_cast<T>(prng.Next() & 0x7), static_cast<T>(prng.Next())}};
  FlagsOutcome out[2];
  for (const auto& dividend : dividends) {
    for (T d : divisors) {
      const T hi = dividend[0];
      const T lo = dividend[1];
      if (!DivisionFits(is_signed, hi, lo, d)) {
        continue;
      }
      RunFromBothFlagStates([&](uint32_t& f) { return fn(hi, lo, d, f); }, out);
      LOG_FLAGS_CASE(op, kWidth, out, HexPair<T>, "hi", HexOperand(hi), "lo",
                     HexOperand(lo), "b", HexOperand(d));
    }
  }
}

bool TestFlagsDivide::Test() {
  LOG_FLAGS_INPUT_STATES();
  FlagsPrng prng(0x44495631);
  RecordDivOp<uint8_t>("div", false, Div8, prng);
  RecordDivOp<uint16_t>("div", false, Div16, prng);
  RecordDivOp<uint32_t>("div", false, Div32, prng);
  RecordDivOp<uint8_t>("idiv", true, Idiv8, prng);
  RecordDivOp<uint16_t>("idiv", true, Idiv16, prng);
  RecordDivOp<uint32_t>("idiv", true, Idiv32, prng);
  return true;
}
