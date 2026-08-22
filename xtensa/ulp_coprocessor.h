#pragma once
#include <cstddef>

#include "types.h"

namespace runesp::xtensa {

class UlpCoprocessor {
public:
    size_t c_cycles; // consumed cycles
    size_t uncommited_cycles;
    uint32_t u_cop_pc;

    void reset();
    void run(size_t cycles);

    XtensaInstruction fetch();

};
}
