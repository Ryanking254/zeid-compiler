#include "semantic.h"
#include <iostream>

namespace zeid {

void SemanticAnalyzer::enter_scope() { scopes_.emplace_back(); }
void SemanticAnalyzer::exit_scope() { scopes_.pop_back(); }

void SemanticAnalyzer::declare(const std::string& name) {
    auto& scope = scopes_.back();
    if (scope.count(name)) {
        out_ << "Error: variable '" << name << "' already declared\n";
        throw std::runtime_error("semantic error");
    }
    scope[name] = Symbol{name};
}

void SemanticAnalyzer::mark_initialized(const std::string& name) {
    for (auto it = scopes_.rbegin(); it != scopes_.rend(); ++it) {
        auto found = it->find(name);
        if (found != it->end()) {
            found->second.initialized = true;
            return;
        }
    }
}

bool SemanticAnalyzer::is_declared(const std::string& name) {
    for (auto it = scopes_.rbegin(); it != scopes_.rend(); ++it) {
        if (it->count(name)) return true;
    }
    return false;
}

bool SemanticAnalyzer::is_initialized(const std::string& name) {
    for (auto it = scopes_.rbegin(); it != scopes_.rend(); ++it) {
        auto found = it->find(name);
        if (found != it->end()) return found->second.initialized;
    }
    return false;
}

void SemanticAnalyzer::analyze(Node* node) {
    if (!node) return;
    if (auto p = dynamic_cast<Program*>(node)) visit_program(p);
    else if (auto b = dynamic_cast<Block*>(node)) visit_block(b);
    else if (auto v = dynamic_cast<VarDecl*>(node)) visit_var_decl(v);
    else if (auto a = dynamic_cast<Assign*>(node)) visit_assign(a);
    else if (auto i = dynamic_cast<IfStmt*>(node)) visit_if_stmt(i);
    else if (auto w = dynamic_cast<WhileStmt*>(node)) visit_while_stmt(w);
    else if (auto p = dynamic_cast<PrintStmt*>(node)) visit_print_stmt(p);
    else if (auto b = dynamic_cast<BinOp*>(node)) visit_bin_op(b);
    else if (auto u = dynamic_cast<UnaryOp*>(node)) visit_unary_op(u);
    else if (auto v = dynamic_cast<Var*>(node)) visit_var(v);
}

void SemanticAnalyzer::visit_program(Program* node) {
    enter_scope();
    for (auto& s : node->statements) analyze(s.get());
    exit_scope();
}

void SemanticAnalyzer::visit_block(Block* node) {
    enter_scope();
    for (auto& s : node->statements) analyze(s.get());
    exit_scope();
}

void SemanticAnalyzer::visit_var_decl(VarDecl* node) {
    declare(node->name);
    if (node->init) {
        analyze(node->init.get());
        mark_initialized(node->name);
    }
}

void SemanticAnalyzer::visit_assign(Assign* node) {
    if (!is_declared(node->name)) {
        out_ << "Error: variable '" << node->name << "' not declared\n";
        throw std::runtime_error("semantic error");
    }
    analyze(node->value.get());
    mark_initialized(node->name);
}

void SemanticAnalyzer::visit_if_stmt(IfStmt* node) {
    analyze(node->condition.get());
    analyze(node->then_branch.get());
    if (node->else_branch) analyze(node->else_branch.get());
}

void SemanticAnalyzer::visit_while_stmt(WhileStmt* node) {
    analyze(node->condition.get());
    analyze(node->body.get());
}

void SemanticAnalyzer::visit_print_stmt(PrintStmt* node) {
    analyze(node->expr.get());
}

void SemanticAnalyzer::visit_bin_op(BinOp* node) {
    analyze(node->left.get());
    analyze(node->right.get());
}

void SemanticAnalyzer::visit_unary_op(UnaryOp* node) {
    analyze(node->operand.get());
}

void SemanticAnalyzer::visit_var(Var* node) {
    if (!is_declared(node->name)) {
        out_ << "Error: variable '" << node->name << "' not declared\n";
        throw std::runtime_error("semantic error");
    }
    if (!is_initialized(node->name)) {
        out_ << "Warning: variable '" << node->name << "' used before initialization\n";
    }
}

} // namespace zeid
