#include "flags_tests/test_flags_bcd.h"

#include <cstdint>
#include <iterator>

#include "flags_tests/flags_test_common.h"

// Each runs its instruction on AX (AL for daa/das) and returns AX.
#define DEFINE_AX_FN(NAME, INSN)                        \
  static uint32_t NAME(uint16_t ax, uint32_t& eflags) { \
    __asm__ __volatile__(                               \
        "push %[f]\n\t"                                 \
        "popfd\n\t" INSN                                \
        "\n\t"                                          \
        "pushfd\n\t"                                    \
        "pop %[f]\n\t"                                  \
        : "+a"(ax), [f] "+r"(eflags)                    \
        :                                               \
        : "cc");                                        \
    return ax;                                          \
  }

DEFINE_AX_FN(Aaa, "aaa")
DEFINE_AX_FN(Aas, "aas")
DEFINE_AX_FN(Daa, "daa")
DEFINE_AX_FN(Das, "das")
// AAM/AAD with an explicit immediate byte (opcodes 0xD4 ib / 0xD5 ib).
DEFINE_AX_FN(Aam10, ".byte 0xD4, 10")
DEFINE_AX_FN(Aam16, ".byte 0xD4, 16")
DEFINE_AX_FN(Aam255, ".byte 0xD4, 255")
DEFINE_AX_FN(Aad10, ".byte 0xD5, 10")
DEFINE_AX_FN(Aad16, ".byte 0xD5, 16")
DEFINE_AX_FN(Aad255, ".byte 0xD5, 255")

#undef DEFINE_AX_FN

static void RecordAxOp(const char* op, uint32_t (*fn)(uint16_t, uint32_t&),
                       const uint16_t* inputs, size_t count, int imm) {
  FlagsOutcome out[2];
  for (size_t i = 0; i < count; ++i) {
    const uint16_t ax = inputs[i];
    RunFromBothFlagStates([&](uint32_t& f) { return fn(ax, f); }, out);
    if (imm < 0) {
      LOG_FLAGS_CASE(op, 8, out, Hex32, "a", Hex32(ax));
    } else {
      LOG_FLAGS_CASE(op, 8, out, Hex32, "a", Hex32(ax), "imm", imm);
    }
  }
}

bool TestFlagsBcd::Test() {
  LOG_FLAGS_INPUT_STATES();
  static constexpr uint8_t kLowNibbles[] = {0x0, 0x9, 0xA, 0xF};
  static constexpr uint8_t kHighNibbles[] = {0x0, 0x7, 0x8, 0x9, 0xA, 0xF};
  static constexpr size_t kCount =
      std::size(kLowNibbles) * std::size(kHighNibbles);

  uint16_t al_inputs[kCount];
  uint16_t ax_inputs[kCount];
  size_t n = 0;
  for (uint8_t hi : kHighNibbles) {
    for (uint8_t lo : kLowNibbles) {
      al_inputs[n] = static_cast<uint16_t>(hi << 4 | lo);
      ax_inputs[n] = static_cast<uint16_t>(0x1200 | hi << 4 | lo);
      ++n;
    }
  }

  static constexpr uint8_t kAadHigh[] = {0x00, 0x01, 0x09, 0x0F, 0x19, 0xFF};
  static constexpr uint8_t kAadLow[] = {0x00, 0x09, 0x7F, 0xFF};
  uint16_t aad_inputs[std::size(kAadHigh) * std::size(kAadLow)];
  n = 0;
  for (uint8_t hi : kAadHigh) {
    for (uint8_t lo : kAadLow) {
      aad_inputs[n++] = static_cast<uint16_t>(hi << 8 | lo);
    }
  }

  RecordAxOp("aaa", Aaa, ax_inputs, kCount, -1);
  RecordAxOp("aas", Aas, ax_inputs, kCount, -1);
  RecordAxOp("daa", Daa, al_inputs, kCount, -1);
  RecordAxOp("das", Das, al_inputs, kCount, -1);
  RecordAxOp("aam", Aam10, al_inputs, kCount, 10);
  RecordAxOp("aam", Aam16, al_inputs, kCount, 16);
  RecordAxOp("aam", Aam255, al_inputs, kCount, 255);
  RecordAxOp("aad", Aad10, aad_inputs, std::size(aad_inputs), 10);
  RecordAxOp("aad", Aad16, aad_inputs, std::size(aad_inputs), 16);
  RecordAxOp("aad", Aad255, aad_inputs, std::size(aad_inputs), 255);
  return true;
}
