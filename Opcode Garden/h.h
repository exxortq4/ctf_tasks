#pragma once
#include <cstddef>
#include <cstdint>

enum Opcode : uint8_t {
    OP_HALT = 0x0F,
    OP_LOAD = 0xAD,
    OP_XOR  = 0x0E,
    OP_ADD  = 0x2B,
    OP_CMP  = 0x6F,
};

enum Reg : uint8_t {
    R_ACC = 0,
    R_KEY = 1,
    R_TMP = 2,
    R_CNT = 3,
    NUM_REGS = 4
};
