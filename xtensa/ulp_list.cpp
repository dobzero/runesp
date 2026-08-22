#include "ulp_coprocessor.h"
#include <utility>


namespace runesp::xtensa {
X_I X_I::decode(const uint8_t list_bits[16]) {
    constexpr X_I x_i_decoded={};
    return x_i_decoded;
}

Xtensa_Opcode_Type X_I::get_type(const XtensaInstruction &xte_i) {
    return xte_i.list_bits[0]==0?Xtensa_Opcode_Type::Nop:Xtensa_Opcode_Type::Nop_INV;
}

size_t X_I::get_size(const X_I &xte_i) {
    switch (xte_i.width) {
        case 0:
            return 2; // 16 bits
        case 1:
            return 3; // 24 bits
        case 2:
        default:
            return 4; // or more need test
    }
    std::unreachable();
}
}
