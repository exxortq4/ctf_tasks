#include <cstring>
#include <iostream>
#include <string>
#include "h.h"

using namespace std;

const uint8_t code[] = {
    // R_CNT = 6, R_ACC = маска, R_TMP = шаг
    OP_LOAD, R_CNT, 0x06, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, // offset 0
    OP_LOAD, R_ACC, 0x39, 0x6F, 0x1A, 0x8D, 0xB5, 0x27, 0x4E, 0x9C, // offset 10: 0x9C4E27B58D1A6F39
    OP_LOAD, R_TMP, 0xF1, 0xBD, 0xE0, 0xAC, 0x68, 0x24, 0x57, 0x13, // offset 20: 0x13572468ACE0BDF1

    // Цикл (offset 30)
    OP_XOR,  R_KEY, R_ACC,                                          // R_KEY ^= R_ACC
    OP_ADD,  R_KEY, R_TMP,                                          // R_KEY += R_TMP
    OP_ADD,  R_ACC, R_TMP,                                          // R_ACC += R_TMP
    OP_SUB,  R_CNT, 1,                                              // R_CNT -= 1
    OP_JNZ,  R_CNT, 30,                                             // если R_CNT != 0 -> на offset 30

    // Сравнение с результатом для 0xFADED (0x52B2368ABD6993E4)
    OP_LOAD, R_TMP, 0xE4, 0x93, 0x69, 0xBD, 0x8A, 0x36, 0xB2, 0x52,
    OP_CMP,  R_KEY, R_TMP,

    OP_HALT
};

static bool read_u8(size_t& pc, uint8_t& out)
{
    if (pc + 1 > sizeof(code)) {
        return false;
    }
    out = code[pc++];
    return true;
}

static bool read_u64(size_t& pc, uint64_t& out)
{
    if (pc + sizeof(out) > sizeof(code)) {
        return false;
    }
    memcpy(&out, &code[pc], sizeof(out));
    pc += sizeof(out);
    return true;
}

bool vm_run(uint64_t key)
{
    uint64_t regs[NUM_REGS] = {0};
    regs[R_KEY] = key;

    bool verified = false;
    size_t pc = 0;
    uint8_t op = 0;

    while (read_u8(pc, op)) {
        switch (op) {
        case OP_HALT:
            return verified;

        case OP_LOAD: {
            uint8_t reg = 0;
            uint64_t imm = 0;
            if (!read_u8(pc, reg) || !read_u64(pc, imm) || reg >= NUM_REGS) {
                return false;
            }
            regs[reg] = imm;
            break;
        }

        case OP_XOR: {
            uint8_t dst = 0;
            uint8_t src = 0;
            if (!read_u8(pc, dst) || !read_u8(pc, src) || dst >= NUM_REGS || src >= NUM_REGS) {
                return false;
            }
            regs[dst] ^= regs[src];
            break;
        }

        case OP_ADD: {
            uint8_t dst = 0;
            uint8_t src = 0;
            if (!read_u8(pc, dst) || !read_u8(pc, src) || dst >= NUM_REGS || src >= NUM_REGS) {
                return false;
            }
            regs[dst] += regs[src];
            break;
        }

        case OP_SUB: {
            uint8_t dst = 0;
            uint8_t imm = 0;
            if (!read_u8(pc, dst) || !read_u8(pc, imm) || dst >= NUM_REGS) {
                return false;
            }
            regs[dst] -= imm;
            break;
        }

        case OP_JNZ: {
            uint8_t reg = 0;
            uint8_t target = 0;
            if (!read_u8(pc, reg) || !read_u8(pc, target) || reg >= NUM_REGS || target >= sizeof(code)) {
                return false;
            }
            if (regs[reg] != 0) {
                pc = target;
            }
            break;
        }

        case OP_CMP: {
            uint8_t a = 0;
            uint8_t b = 0;
            if (!read_u8(pc, a) || !read_u8(pc, b) || a >= NUM_REGS || b >= NUM_REGS) {
                return false;
            }
            verified = (regs[a] == regs[b]);
            break;
        }

        default:
            return false;
        }
    }

    return verified;
}

static void print_dec(const uint8_t* enc, size_t len, uint8_t key)
{
    char buf[32] = {};
    for (size_t i = 0; i < len && i < sizeof(buf) - 1; ++i) {
        buf[i] = static_cast<char>(enc[i] ^ ((key + i * 7) & 0xFF));
    }
    cout << buf;
}

int main()
{
    static const uint8_t s_prompt[]     = { 0x6C, 0x5E, 0x43, 0x5B, 0x37, 0x6C, 0x38, 0x69, 0x18, 0x52, 0x65 };
    static const uint8_t s_correct[]    = { 0x19, 0x0E, 0x1A, 0x1D, 0x13, 0x1E, 0xF0, 0xAA, 0x98 };
    static const uint8_t s_wrong[]      = { 0x64, 0x48, 0x2E, 0x26, 0x28, 0x77, 0x57 };
    static const uint8_t s_flag_start[] = { 0x17, 0x14, 0x1E, 0xE1, 0xF6 };
    static const uint8_t s_flag_end[]   = { 0x39, 0x41 };

    string input;
    print_dec(s_prompt, sizeof(s_prompt), 0x29);

    if (!(cin >> input)) {
        print_dec(s_wrong, sizeof(s_wrong), 0x33);
        return 1;
    }

    uint64_t key = 0;
    try {
        size_t pos = 0;
        key = stoull(input, &pos, 16);
        if (pos != input.size()) {
            print_dec(s_wrong, sizeof(s_wrong), 0x33);
            return 1;
        }
    } catch (...) {
        print_dec(s_wrong, sizeof(s_wrong), 0x33);
        return 1;
    }

    if (vm_run(key)) {
        print_dec(s_correct, sizeof(s_correct), 0x5A);
        print_dec(s_flag_start, sizeof(s_flag_start), 0x71);
        cout << input;
        print_dec(s_flag_end, sizeof(s_flag_end), 0x44);
    } else {
        print_dec(s_wrong, sizeof(s_wrong), 0x33);
    }
    return 0;
}
