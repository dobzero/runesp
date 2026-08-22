#pragma once
#include <cstdint>

namespace runesp::xtensa {
enum class Xtensa_Opcode_Type {
    Nop, Nop_INV
};

struct XtensaInstruction {
    uint8_t width;
        // 0 means 16 bits,
        // 1 -> 24
        // 2 -> 32
        // 3 -> more bits, packed FLIX
    uint8_t list_bits[16];

    static XtensaInstruction decode(const uint8_t list_bits[16]);
    static Xtensa_Opcode_Type get_type(const XtensaInstruction &xte_i);

    static size_t get_size(const XtensaInstruction &xte_i);
};
using X_I = XtensaInstruction;
}
