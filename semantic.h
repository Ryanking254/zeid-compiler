#ifndef ZEID_SEMANTIC_H
#define ZEID_SEMANTIC_H

#include "ast.h"
#include <map>
#include <set>
#include <string>
#include <vector>

namespace zeid {

struct Symbol {
    std::string name;
    bool initialized = false;
};

class SemanticAnalyzer {
public:
    explicit SemanticAnalyzer(std::ostream& out) : out_(out) {}

    void analyze(Node* node);

private:
    std::ostream& out_;
    std::vector<std::map<std::string, Symbol>> scopes_;

    void enter_scope();
    void exit_scope();
    void declare(const std::string& name);
    void mark_initialized(const std::string& name);
    bool is_declared(const std::string& name);
    bool is_initialized(const std::string& name);

    void visit_program(Program* node);
    void visit_block(Block* node);
    void visit_var_decl(VarDecl* node);
    void visit_assign(Assign* node);
    void visit_if_stmt(IfStmt* node);
    void visit_while_stmt(WhileStmt* node);
    void visit_print_stmt(PrintStmt* node);
    void visit_bin_op(BinOp* node);
    void visit_unary_op(UnaryOp* node);
    void visit_var(Var* node);
};

} // namespace zeid

#endif
