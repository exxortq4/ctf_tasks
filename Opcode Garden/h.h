#pragma once
#include <cstddef>
#include <cstdint>

enum Opcode : uint8_t {
    OP_HALT = 0xFA,
    OP_LOAD = 0xDE,
    OP_XOR  = 0xD0,
    OP_ADD  = 0x0D,
    OP_SUB  = 0x3A,
    OP_JNZ  = 0x4C,
    OP_CMP  = 0x6F,
};

enum Reg : uint8_t {
    R_ACC = 0,
    R_KEY = 1,
    R_TMP = 2,
    R_CNT = 3,
    NUM_REGS = 4
};
