#ifndef ZEID_IR_H
#define ZEID_IR_H

#include "ast.h"
#include <map>
#include <memory>
#include <ostream>
#include <string>
#include <vector>

namespace zeid {

enum class Opcode {
    LOAD, STORE, ADD, SUB, MUL, DIV, MOD,
    EQ, NE, LT, GT, LE, GE, AND, OR, NOT, NEG,
    PRINT, JMP, JMPF, LABEL, HALT
};

struct Instr {
    Opcode op;
    std::string arg1;
    std::string arg2;
    std::string result;
};

struct FunctionIR {
    std::string name;
    std::vector<Instr> instrs;
};

class IRBuilder {
public:
    explicit IRBuilder(std::ostream& out) : out_(out) {}

    void build(Program* program);
    void emit(Opcode op, const std::string& a1 = "", const std::string& a2 = "",
              const std::string& res = "");
    std::string new_temp();

    const std::vector<Instr>& instrs() const { return instrs_; }

private:
    std::ostream& out_;
    std::vector<Instr> instrs_;
    int temp_count_ = 0;

    void visit_program(Program* node);
    void visit_block(Block* node);
    void visit_var_decl(VarDecl* node);
    void visit_assign(Assign* node);
    void visit_if_stmt(IfStmt* node);
    void visit_while_stmt(WhileStmt* node);
    void visit_print_stmt(PrintStmt* node);
    void visit_stmt(Node* node);

    // Emit code for an expression; return result temp.
    std::string expr(Node* node);
};

} // namespace zeid

#endif
