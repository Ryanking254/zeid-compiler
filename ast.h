#ifndef ZEID_AST_H
#define ZEID_AST_H

#include <memory>
#include <string>
#include <vector>

namespace zeid {

struct Node {
    virtual ~Node() = default;
};

struct Program : Node {
    std::vector<std::unique_ptr<Node>> statements;
    explicit Program(std::vector<std::unique_ptr<Node>> s = {})
        : statements(std::move(s)) {}
};

struct Block : Node {
    std::vector<std::unique_ptr<Node>> statements;
    explicit Block(std::vector<std::unique_ptr<Node>> s = {})
        : statements(std::move(s)) {}
};

struct VarDecl : Node {
    std::string name;
    std::unique_ptr<Node> init;
    VarDecl(std::string n, std::unique_ptr<Node> i = nullptr)
        : name(std::move(n)), init(std::move(i)) {}
};

struct Assign : Node {
    std::string name;
    std::unique_ptr<Node> value;
    Assign(std::string n, std::unique_ptr<Node> v)
        : name(std::move(n)), value(std::move(v)) {}
};

struct IfStmt : Node {
    std::unique_ptr<Node> condition;
    std::unique_ptr<Node> then_branch;
    std::unique_ptr<Node> else_branch;
    IfStmt(std::unique_ptr<Node> c, std::unique_ptr<Node> t, std::unique_ptr<Node> e = nullptr)
        : condition(std::move(c)), then_branch(std::move(t)), else_branch(std::move(e)) {}
};

struct WhileStmt : Node {
    std::unique_ptr<Node> condition;
    std::unique_ptr<Node> body;
    WhileStmt(std::unique_ptr<Node> c, std::unique_ptr<Node> b)
        : condition(std::move(c)), body(std::move(b)) {}
};

struct PrintStmt : Node {
    std::unique_ptr<Node> expr;
    explicit PrintStmt(std::unique_ptr<Node> e) : expr(std::move(e)) {}
};

struct BinOp : Node {
    std::unique_ptr<Node> left;
    std::string op;
    std::unique_ptr<Node> right;
    BinOp(std::unique_ptr<Node> l, std::string o, std::unique_ptr<Node> r)
        : left(std::move(l)), op(std::move(o)), right(std::move(r)) {}
};

struct UnaryOp : Node {
    std::string op;
    std::unique_ptr<Node> operand;
    UnaryOp(std::string o, std::unique_ptr<Node> operand)
        : op(std::move(o)), operand(std::move(operand)) {}
};

struct Literal : Node {
    enum class Type { Int, String, Bool };
    Type type;
    long long int_val = 0;
    std::string str_val;
    bool bool_val = false;
    Literal(Type t, long long iv = 0, const std::string& sv = "", bool bv = false)
        : type(t), int_val(iv), str_val(sv), bool_val(bv) {}
};

struct Var : Node {
    std::string name;
    explicit Var(std::string n) : name(std::move(n)) {}
};

} // namespace zeid

#endif
