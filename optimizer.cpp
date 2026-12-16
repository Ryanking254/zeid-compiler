#include "optimizer.h"
#include <sstream>

namespace zeid {

std::vector<Instr> Optimizer::optimize() {
    constant_folding();
    dead_code_elimination();
    remove_redundant_loads();
    return instrs_;
}

bool is_number(const std::string& s, long long& out) {
    try {
        size_t idx;
        out = std::stoll(s, &idx);
        return idx == s.size();
    } catch (...) { return false; }
}

void Optimizer::constant_folding() {
    for (size_t i = 0; i < instrs_.size(); ++i) {
        auto& ins = instrs_[i];
        long long a, b;
        switch (ins.op) {
            case Opcode::ADD:
                if (is_number(ins.arg1, a) && is_number(ins.arg2, b)) {
                    ins.op = Opcode::LOAD;
                    ins.arg1 = std::to_string(a + b);
                    ins.arg2 = "";
                }
                break;
            case Opcode::SUB:
                if (is_number(ins.arg1, a) && is_number(ins.arg2, b)) {
                    ins.op = Opcode::LOAD;
                    ins.arg1 = std::to_string(a - b);
                    ins.arg2 = "";
                }
                break;
            case Opcode::MUL:
                if (is_number(ins.arg1, a) && is_number(ins.arg2, b)) {
                    ins.op = Opcode::LOAD;
                    ins.arg1 = std::to_string(a * b);
                    ins.arg2 = "";
                }
                break;
            case Opcode::DIV:
                if (is_number(ins.arg1, a) && is_number(ins.arg2, b) && b != 0) {
                    ins.op = Opcode::LOAD;
                    ins.arg1 = std::to_string(a / b);
                    ins.arg2 = "";
                }
                break;
            default: break;
        }
    }
}

void Optimizer::dead_code_elimination() {
    // Remove instructions whose result temp is never used
    std::vector<bool> used(instrs_.size(), false);
    for (size_t i = 0; i < instrs_.size(); ++i) {
        for (size_t j = 0; j < instrs_.size(); ++j) {
            if (i == j) continue;
            if (instrs_[j].arg1 == instrs_[i].result || instrs_[j].arg2 == instrs_[i].result)
                used[i] = true;
        }
        // PRINT uses arg1
        if (instrs_[i].op == Opcode::PRINT) used[i] = true;
        // STORE to a named var (not temp) is used
        if (instrs_[i].op == Opcode::STORE && !instrs_[i].result.empty() &&
            instrs_[i].result[0] != 't') used[i] = true;
    }
    std::vector<Instr> kept;
    for (size_t i = 0; i < instrs_.size(); ++i) {
        if (used[i] || instrs_[i].op == Opcode::LABEL ||
            instrs_[i].op == Opcode::JMP || instrs_[i].op == Opcode::JMPF ||
            instrs_[i].op == Opcode::HALT) {
            kept.push_back(instrs_[i]);
        }
    }
    instrs_ = kept;
}

void Optimizer::remove_redundant_loads() {
    // If LOAD x immediately followed by STORE x, it's a no-op init; keep simple.
}

} // namespace zeid
