#include <cstring>
#include <iostream>
#include "h.h"

using namespace std;

const uint8_t code[] = {
    // 1. R_KEY ^= 0x9C4E27B58D1A6F39
    OP_LOAD, R_TMP, 0x39, 0x6F, 0x1A, 0x8D, 0xB5, 0x27, 0x4E, 0x9C,
    OP_XOR,  R_KEY, R_TMP,

    // 2. R_KEY += 0x13572468ACE0BDF1
    OP_LOAD, R_TMP, 0xF1, 0xBD, 0xE0, 0xAC, 0x68, 0x24, 0x57, 0x13,
    OP_ADD,  R_KEY, R_TMP,

    // 3. Сравнение результатом для 0xFADED (0xAFA54C1E39F680C5)
    OP_LOAD, R_TMP, 0xC5, 0x80, 0xF6, 0x39, 0x1E, 0x4C, 0xA5, 0xAF,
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

int main()
{
    uint64_t key = 0;
    cout << "Enter k3y:\n";

    if (!(cin >> hex >> key)) {
        cout << "Wrong!\n";
        return 1;
    }

    cout << (vm_run(key) ? "Correct!\n" : "Wrong!\n");
    return 0;
}
