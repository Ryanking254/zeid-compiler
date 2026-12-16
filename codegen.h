#ifndef ZEID_CODEGEN_H
#define ZEID_CODEGEN_H

#include "ir.h"
#include <string>

namespace zeid {

class CodeGen {
public:
    explicit CodeGen(const std::vector<Instr>& instrs) : instrs_(instrs) {}

    std::string generate_cpp();

private:
    const std::vector<Instr>& instrs_;
};

} // namespace zeid

#endif
