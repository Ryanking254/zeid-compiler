#ifndef ZEID_OPTIMIZER_H
#define ZEID_OPTIMIZER_H

#include "ir.h"
#include <vector>

namespace zeid {

class Optimizer {
public:
    explicit Optimizer(std::vector<Instr> instrs) : instrs_(std::move(instrs)) {}

    std::vector<Instr> optimize();

private:
    std::vector<Instr> instrs_;

    void constant_folding();
    void dead_code_elimination();
    void remove_redundant_loads();
};

} // namespace zeid

#endif
