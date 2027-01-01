#ifndef XBOX
#error Must be built with nxdk
#endif

#include "flags_tests/flags_test_common.h"
#include "flags_tests/test_flags_bcd.h"
#include "flags_tests/test_flags_bit_ops.h"
#include "flags_tests/test_flags_logic.h"
#include "flags_tests/test_flags_mul_div.h"
#include "flags_tests/test_flags_shift_rotate.h"
#include "test_runner.h"
#include "test_suite.h"

static const char* kDefaultLogPath =
    R"(e:\devkit\nxdk_low_level_cpu_tests\log_flags.json)";

static constexpr TestCase kTests[] = {
    TestCase::From<TestFlagsMultiply>(),
    TestCase::From<TestFlagsDivide>(),
    TestCase::From<TestFlagsLogic>(),
    TestCase::From<TestFlagsShiftRotate>(),
    TestCase::From<TestFlagsDoubleShift>(),
    TestCase::From<TestFlagsBitScan>(),
    TestCase::From<TestFlagsBitTest>(),
    TestCase::From<TestFlagsBswap16>(),
    TestCase::From<TestFlagsBcd>(),
};

int main() {
  TestRunner runner("Flags", kDefaultLogPath, kTests, std::size(kTests));
  return runner.Run();
}
