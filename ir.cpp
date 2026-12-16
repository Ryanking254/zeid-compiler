#include "ir.h"
#include <iostream>

namespace zeid {

void IRBuilder::emit(Opcode op, const std::string& a1, const std::string& a2,
                     const std::string& res) {
    instrs_.push_back(Instr{op, a1, a2, res});
}

std::string IRBuilder::new_temp() {
    return "t" + std::to_string(temp_count_++);
}

// Emit code for an expression and return the result temp. Leaves all
// emitted instructions in place so the optimizer can track defs/uses.
std::string IRBuilder::expr(Node* node) {
    if (auto l = dynamic_cast<Literal*>(node)) {
        std::string res = new_temp();
        std::string val;
        if (node == nullptr) val = "0";
        else if (l->type == Literal::Type::Int) val = std::to_string(l->int_val);
        else if (l->type == Literal::Type::String) val = "\"" + l->str_val + "\"";
        else val = l->bool_val ? "1" : "0";
        emit(Opcode::LOAD, val, "", res);
        return res;
    }
    if (auto v = dynamic_cast<Var*>(node)) {
        std::string res = new_temp();
        emit(Opcode::LOAD, v->name, "", res);
        return res;
    }
    if (auto b = dynamic_cast<BinOp*>(node)) {
        std::string left = expr(b->left.get());
        std::string right = expr(b->right.get());
        std::string res = new_temp();
        Opcode op;
        if (b->op == "+") op = Opcode::ADD;
        else if (b->op == "-") op = Opcode::SUB;
        else if (b->op == "*") op = Opcode::MUL;
        else if (b->op == "/") op = Opcode::DIV;
        else if (b->op == "%") op = Opcode::MOD;
        else if (b->op == "==") op = Opcode::EQ;
        else if (b->op == "!=") op = Opcode::NE;
        else if (b->op == "<") op = Opcode::LT;
        else if (b->op == ">") op = Opcode::GT;
        else if (b->op == "<=") op = Opcode::LE;
        else if (b->op == ">=") op = Opcode::GE;
        else if (b->op == "&&") op = Opcode::AND;
        else if (b->op == "||") op = Opcode::OR;
        else op = Opcode::ADD;
        emit(op, left, right, res);
        return res;
    }
    if (auto u = dynamic_cast<UnaryOp*>(node)) {
        std::string operand = expr(u->operand.get());
        std::string res = new_temp();
        Opcode op = (u->op == "!") ? Opcode::NOT : Opcode::NEG;
        emit(op, operand, "", res);
        return res;
    }
    // Fallback: load zero
    std::string res = new_temp();
    emit(Opcode::LOAD, "0", "", res);
    return res;
}

void IRBuilder::build(Program* program) { visit_program(program); }

void IRBuilder::visit_stmt(Node* node) {
    if (auto d = dynamic_cast<VarDecl*>(node)) visit_var_decl(d);
    else if (auto a = dynamic_cast<Assign*>(node)) visit_assign(a);
    else if (auto i = dynamic_cast<IfStmt*>(node)) visit_if_stmt(i);
    else if (auto w = dynamic_cast<WhileStmt*>(node)) visit_while_stmt(w);
    else if (auto p = dynamic_cast<PrintStmt*>(node)) visit_print_stmt(p);
    else if (auto b = dynamic_cast<Block*>(node)) visit_block(b);
}

void IRBuilder::visit_program(Program* node) {
    for (auto& s : node->statements) visit_stmt(s.get());
    emit(Opcode::HALT);
}

void IRBuilder::visit_block(Block* node) {
    for (auto& s : node->statements) visit_stmt(s.get());
}

void IRBuilder::visit_var_decl(VarDecl* node) {
    if (node->init) {
        std::string src = expr(node->init.get());
        emit(Opcode::STORE, src, "", node->name);
    } else {
        emit(Opcode::STORE, "0", "", node->name);
    }
}

void IRBuilder::visit_assign(Assign* node) {
    std::string src = expr(node->value.get());
    emit(Opcode::STORE, src, "", node->name);
}

void IRBuilder::visit_print_stmt(PrintStmt* node) {
    auto lit = dynamic_cast<Literal*>(node->expr.get());
    if (lit && lit->type == Literal::Type::String) {
        emit(Opcode::PRINT, "\"" + lit->str_val + "\"", "", "");
    } else {
        std::string src = expr(node->expr.get());
        emit(Opcode::PRINT, src, "", "");
    }
}

void IRBuilder::visit_if_stmt(IfStmt* node) {
    std::string cond = expr(node->condition.get());
    std::string else_label = "L" + std::to_string(temp_count_++);
    std::string end_label = "L" + std::to_string(temp_count_++);
    emit(Opcode::JMPF, cond, else_label, "");

    if (auto blk = dynamic_cast<Block*>(node->then_branch.get())) visit_block(blk);
    emit(Opcode::JMP, end_label, "", "");
    emit(Opcode::LABEL, else_label, "", "");

    if (node->else_branch) {
        visit_stmt(node->else_branch.get());
    }
    emit(Opcode::LABEL, end_label, "", "");
}

void IRBuilder::visit_while_stmt(WhileStmt* node) {
    std::string start_label = "L" + std::to_string(temp_count_++);
    std::string end_label = "L" + std::to_string(temp_count_++);
    emit(Opcode::LABEL, start_label, "", "");

    std::string cond = expr(node->condition.get());
    emit(Opcode::JMPF, cond, end_label, "");

    if (auto blk = dynamic_cast<Block*>(node->body.get())) visit_block(blk);
    emit(Opcode::JMP, start_label, "", "");
    emit(Opcode::LABEL, end_label, "", "");
}

} // namespace zeid
