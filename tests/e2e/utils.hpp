#pragma once
#include "bldd/types.h"

namespace bldd {

static inline Architecture get_system_architecture()
{
#if defined(__x86_64__) || defined(_M_X64)
    return Architecture::X86_64;
#elif defined(__i386__) || defined(_M_IX86)
    return Architecture::X86;
#elif defined(__aarch64__) || defined(_M_ARM64)
    return Architecture::AARCH64;
#elif defined(__arm__) || defined(_M_ARM)
    return Architecture::ARM;
#elif defined(__riscv) && (__riscv_xlen == 64)
    return Architecture::RISCV64;
#elif defined(__riscv) && (__riscv_xlen == 32)
    return Architecture::RISCV32;
#else
    return Architecture::UNKNOWN;
#endif
}

}
