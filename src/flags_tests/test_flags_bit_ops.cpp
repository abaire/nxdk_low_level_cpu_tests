#include "flags_tests/test_flags_bit_ops.h"

#include <cstdint>
#include <cstring>

#include "flags_tests/flags_test_common.h"

#define DEFINE_REG_FN(NAME, INSN)                 \
  template <typename T>                           \
  static T NAME(T dst, T src, uint32_t& eflags) { \
    __asm__ __volatile__(                         \
        "push %[f]\n\t"                           \
        "popfd\n\t" INSN                          \
        " %[d], %[s]\n\t"                         \
        "pushfd\n\t"                              \
        "pop %[f]\n\t"                            \
        : [d] "+r"(dst), [f] "+r"(eflags)         \
        : [s] "r"(src)                            \
        : "cc");                                  \
    return dst;                                   \
  }

DEFINE_REG_FN(Bsf, "bsf")
DEFINE_REG_FN(Bsr, "bsr")
DEFINE_REG_FN(Bt, "bt")
DEFINE_REG_FN(Bts, "bts")
DEFINE_REG_FN(Btr, "btr")
DEFINE_REG_FN(Btc, "btc")

#undef DEFINE_REG_FN

// Memory forms: `buffer` points at 8 bytes, which an offset up to 63 stays in.
#define DEFINE_MEM_FN(NAME, INSN)                           \
  template <typename T>                                     \
  static void NAME(T* buffer, T offset, uint32_t& eflags) { \
    __asm__ __volatile__(                                   \
        "push %[f]\n\t"                                     \
        "popfd\n\t" INSN                                    \
        " %[m], %[o]\n\t"                                   \
        "pushfd\n\t"                                        \
        "pop %[f]\n\t"                                      \
        : [m] "+m"(*buffer), [f] "+r"(eflags)               \
        : [o] "r"(offset)                                   \
        : "cc", "memory");                                  \
  }

DEFINE_MEM_FN(BtMem, "bt")
DEFINE_MEM_FN(BtsMem, "bts")
DEFINE_MEM_FN(BtrMem, "btr")
DEFINE_MEM_FN(BtcMem, "btc")

#undef DEFINE_MEM_FN

template <typename T>
static void RecordBitScanOp(const char* op, T (*fn)(T, T, uint32_t&),
                            FlagsPrng& prng) {
  constexpr int kWidth = sizeof(T) * 8;
  const auto edges = EdgeOperands<T>(prng);
  const T sources[] = {edges[0], edges[1], edges[2], edges[3],
                       edges[4], edges[5], edges[6], static_cast<T>(0x10)};
  const T prior_dests[] = {static_cast<T>(0x5A5A5A5A),
                           static_cast<T>(0xC3C3C3C3)};
  FlagsOutcome out[2];
  for (T s : sources) {
    for (T d : prior_dests) {
      RunFromBothFlagStates([&](uint32_t& f) { return fn(d, s, f); }, out);
      LOG_FLAGS_CASE(op, kWidth, out, Hex32, "b", Hex32(s), "dest_in",
                     Hex32(d));
    }
  }
}

bool TestFlagsBitScan::Test() {
  LOG_FLAGS_INPUT_STATES();
  FlagsPrng prng(0x42534631);
  RecordBitScanOp<uint16_t>("bsf", Bsf<uint16_t>, prng);
  RecordBitScanOp<uint16_t>("bsr", Bsr<uint16_t>, prng);
  RecordBitScanOp<uint32_t>("bsf", Bsf<uint32_t>, prng);
  RecordBitScanOp<uint32_t>("bsr", Bsr<uint32_t>, prng);
  return true;
}

static constexpr uint8_t kBitOffsets[] = {0, 1, 7, 8, 15, 16, 31, 32, 33, 63};

template <typename T>
static void RecordBitTestRegOp(const char* op, T (*fn)(T, T, uint32_t&),
                               const T (&values)[2]) {
  constexpr int kWidth = sizeof(T) * 8;
  FlagsOutcome out[2];
  for (T v : values) {
    for (uint8_t o : kBitOffsets) {
      RunFromBothFlagStates(
          [&](uint32_t& f) { return fn(v, static_cast<T>(o), f); }, out);
      LOG_FLAGS_CASE(op, kWidth, out, Hex32, "a", Hex32(v), "offset", o);
    }
  }
}

template <typename T>
static void RecordBitTestMemOp(const char* op, void (*fn)(T*, T, uint32_t&),
                               const T (&values)[2]) {
  constexpr int kWidth = sizeof(T) * 8;
  FlagsOutcome out[2];
  for (T v : values) {
    const uint32_t fill = kWidth == 16 ? (uint32_t{v} << 16 | v) : v;
    for (uint8_t o : kBitOffsets) {
      RunFromBothFlagStates(
          [&](uint32_t& f) {
            uint32_t buffer[2] = {fill, fill};
            fn(reinterpret_cast<T*>(buffer), static_cast<T>(o), f);
            uint64_t result;
            memcpy(&result, buffer, sizeof(result));
            return result;
          },
          out);
      LOG_FLAGS_CASE(op, kWidth, out, Hex64, "a", Hex32(v), "offset", o);
    }
  }
}

template <typename T>
static void RecordAllBitTestOps(FlagsPrng& prng) {
  const T values[2] = {T(0), static_cast<T>(prng.Next())};
  RecordBitTestRegOp<T>("bt", Bt<T>, values);
  RecordBitTestRegOp<T>("bts", Bts<T>, values);
  RecordBitTestRegOp<T>("btr", Btr<T>, values);
  RecordBitTestRegOp<T>("btc", Btc<T>, values);
  RecordBitTestMemOp<T>("bt_mem", BtMem<T>, values);
  RecordBitTestMemOp<T>("bts_mem", BtsMem<T>, values);
  RecordBitTestMemOp<T>("btr_mem", BtrMem<T>, values);
  RecordBitTestMemOp<T>("btc_mem", BtcMem<T>, values);
}

bool TestFlagsBitTest::Test() {
  LOG_FLAGS_INPUT_STATES();
  FlagsPrng prng(0x42544631);
  RecordAllBitTestOps<uint16_t>(prng);
  RecordAllBitTestOps<uint32_t>(prng);
  return true;
}

static uint32_t Bswap16(uint32_t eax, uint32_t& eflags) {
  // 0x66 0x0F 0xC8: bswap with an operand-size prefix, i.e. `bswap ax`.
  __asm__ __volatile__(
      "push %[f]\n\t"
      "popfd\n\t"
      ".byte 0x66, 0x0F, 0xC8\n\t"
      "pushfd\n\t"
      "pop %[f]\n\t"
      : "+a"(eax), [f] "+r"(eflags)
      :
      : "cc");
  return eax;
}

bool TestFlagsBswap16::Test() {
  LOG_FLAGS_INPUT_STATES();
  static constexpr uint32_t kValues[] = {0x11223344, 0xAABBCCDD, 0x00000080,
                                         0x12340000};
  FlagsOutcome out[2];
  for (uint32_t v : kValues) {
    RunFromBothFlagStates([&](uint32_t& f) { return Bswap16(v, f); }, out);
    LOG_FLAGS_CASE("bswap", 16, out, Hex32, "a", Hex32(v));
  }
  return true;
}
