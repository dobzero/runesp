#include "ulp_coprocessor.h"

#include <utility>

namespace runesp::xtensa {
static void ulp_nop(UlpCoprocessor &ulp_cop) {
    ulp_cop.uncommited_cycles+=2;
}

void UlpCoprocessor::reset() {
    c_cycles=0;
    u_cop_pc=0;
}

XtensaInstruction UlpCoprocessor::fetch() {

    auto bytes = read_next_instruction(16, u_cop_pc);
    const auto result= XtensaInstruction::decode(bytes);
    if (xtensa_is_alu_branch(result))
        uncommited_cycles+=4;
    else uncommited_cycles+=2;

    return result;
}

void UlpCoprocessor::run(const size_t cycles) {
    for (size_t i=0; i < cycles; ) {
        const auto fetched=fetch();
        switch ( X_I::get_type(fetched)) {
            case Xtensa_Opcode_Type::Nop:
                ulp_nop(*this);
                break;
            default: {}
        }
        u_cop_pc+=X_I::get_size(fetched);

        c_cycles+=uncommited_cycles;
        i += std::exchange(uncommited_cycles, 0);
    }
}
}
