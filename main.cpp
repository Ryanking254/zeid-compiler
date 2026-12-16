#include "lexer.h"
#include "parser.h"
#include "semantic.h"
#include "ir.h"
#include "optimizer.h"
#include "codegen.h"

#include <algorithm>
#include <fstream>
#include <iostream>
#include <sstream>

using namespace zeid;

static std::string read_file(const std::string& path) {
    std::ifstream f(path);
    if (!f.is_open()) {
        std::cerr << "Error: cannot open file " << path << "\n";
        std::exit(1);
    }
    return std::string((std::istreambuf_iterator<char>(f)),
                       std::istreambuf_iterator<char>());
}

static std::string token_type_name(TokenType t) {
    switch (t) {
        case TokenType::INT: return "INT";
        case TokenType::ID: return "ID";
        case TokenType::STRING: return "STRING";
        case TokenType::TRUE_: return "TRUE";
        case TokenType::FALSE_: return "FALSE";
        case TokenType::PLUS: return "PLUS";
        case TokenType::MINUS: return "MINUS";
        case TokenType::STAR: return "STAR";
        case TokenType::SLASH: return "SLASH";
        case TokenType::MOD: return "MOD";
        case TokenType::EQ: return "EQ";
        case TokenType::EQEQ: return "EQEQ";
        case TokenType::NE: return "NE";
        case TokenType::LT: return "LT";
        case TokenType::GT: return "GT";
        case TokenType::LE: return "LE";
        case TokenType::GE: return "GE";
        case TokenType::BANG: return "BANG";
        case TokenType::AND: return "AND";
        case TokenType::OR: return "OR";
        case TokenType::NOT: return "NOT";
        case TokenType::LPAREN: return "LPAREN";
        case TokenType::RPAREN: return "RPAREN";
        case TokenType::LBRACE: return "LBRACE";
        case TokenType::RBRACE: return "RBRACE";
        case TokenType::SEMI: return "SEMI";
        case TokenType::COMMA: return "COMMA";
        case TokenType::VAR: return "VAR";
        case TokenType::IF: return "IF";
        case TokenType::ELSE: return "ELSE";
        case TokenType::WHILE: return "WHILE";
        case TokenType::PRINT: return "PRINT";
        case TokenType::EOF_: return "EOF";
        default: return "UNKNOWN";
    }
}

static std::string ast_node_kind(const Node* n) {
    if (dynamic_cast<const Program*>(n)) return "Program";
    if (dynamic_cast<const Block*>(n)) return "Block";
    if (dynamic_cast<const VarDecl*>(n)) return "VarDecl";
    if (dynamic_cast<const Assign*>(n)) return "Assign";
    if (dynamic_cast<const IfStmt*>(n)) return "IfStmt";
    if (dynamic_cast<const WhileStmt*>(n)) return "WhileStmt";
    if (dynamic_cast<const PrintStmt*>(n)) return "PrintStmt";
    if (dynamic_cast<const BinOp*>(n)) return "BinOp";
    if (dynamic_cast<const UnaryOp*>(n)) return "UnaryOp";
    if (dynamic_cast<const Literal*>(n)) return "Literal";
    if (dynamic_cast<const Var*>(n)) return "Var";
    return "Unknown";
}

static void dump_ast(const Node* node, int indent = 0) {
    std::string pad(indent, ' ');
    std::cerr << pad << ast_node_kind(node);
    if (const auto* vd = dynamic_cast<const VarDecl*>(node)) {
        std::cerr << " name=" << vd->name
                  << " init=" << (vd->init ? ast_node_kind(vd->init.get()) : "none");
    }
    if (const auto* a = dynamic_cast<const Assign*>(node)) {
        std::cerr << " name=" << a->name;
    }
    if (const auto* lit = dynamic_cast<const Literal*>(node)) {
        std::cerr << " type=";
        switch (lit->type) {
            case Literal::Type::Int: std::cerr << "Int(" << lit->int_val << ")"; break;
            case Literal::Type::String: std::cerr << "String(\"" << lit->str_val << "\")"; break;
            case Literal::Type::Bool: std::cerr << "Bool(" << (lit->bool_val ? "true" : "false") << ")"; break;
        }
    }
    if (const auto* v = dynamic_cast<const Var*>(node)) {
        std::cerr << " name=" << v->name;
    }
    if (const auto* b = dynamic_cast<const BinOp*>(node)) {
        std::cerr << " op=" << b->op;
    }
    if (const auto* u = dynamic_cast<const UnaryOp*>(node)) {
        std::cerr << " op=" << u->op;
    }
    std::cerr << "\n";

    if (const auto* prog = dynamic_cast<const Program*>(node)) {
        for (const auto& s : prog->statements) dump_ast(s.get(), indent + 2);
    } else if (const auto* blk = dynamic_cast<const Block*>(node)) {
        for (const auto& s : blk->statements) dump_ast(s.get(), indent + 2);
    } else if (const auto* vd = dynamic_cast<const VarDecl*>(node)) {
        if (vd->init) dump_ast(vd->init.get(), indent + 2);
    } else if (const auto* a = dynamic_cast<const Assign*>(node)) {
        dump_ast(a->value.get(), indent + 2);
    } else if (const auto* iff = dynamic_cast<const IfStmt*>(node)) {
        dump_ast(iff->condition.get(), indent + 2);
        dump_ast(iff->then_branch.get(), indent + 2);
        if (iff->else_branch) dump_ast(iff->else_branch.get(), indent + 2);
    } else if (const auto* w = dynamic_cast<const WhileStmt*>(node)) {
        dump_ast(w->condition.get(), indent + 2);
        dump_ast(w->body.get(), indent + 2);
    } else if (const auto* p = dynamic_cast<const PrintStmt*>(node)) {
        dump_ast(p->expr.get(), indent + 2);
    } else if (const auto* b = dynamic_cast<const BinOp*>(node)) {
        dump_ast(b->left.get(), indent + 2);
        dump_ast(b->right.get(), indent + 2);
    } else if (const auto* u = dynamic_cast<const UnaryOp*>(node)) {
        dump_ast(u->operand.get(), indent + 2);
    }
}

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cerr << "Usage: zeid <source.zeid> [output.cpp]\n";
        return 1;
    }
    std::string source = read_file(argv[1]);

    // =====================
    // Stage 1: Lexer
    // =====================
    std::cerr << "\n=== STAGE 1: LEXICAL ANALYSIS ===\n";
    Lexer lexer(source);
    auto tokens = lexer.tokenize();
    std::cerr << "Tokens produced: " << tokens.size() << "\n";
    for (const auto& tok : tokens) {
        std::cerr << "  [" << tok.line << ":" << tok.col << "] "
                  << token_type_name(tok.type) << " \"" << tok.lexeme << "\"\n";
    }

    // =====================
    // Stage 2: Parser
    // =====================
    std::cerr << "\n=== STAGE 2: SYNTAX ANALYSIS (PARSER) ===\n";
    Parser parser(std::move(tokens));
    auto program = parser.parse();
    std::cerr << "Statements in program: " << program->statements.size() << "\n";
    std::cerr << "AST:\n";
    dump_ast(program.get());

    // =====================
    // Stage 3: Semantic Analysis
    // =====================
    std::cerr << "\n=== STAGE 3: SEMANTIC ANALYSIS ===\n";
    SemanticAnalyzer sema(std::cerr);
    try {
        sema.analyze(program.get());
        std::cerr << "Semantic analysis: PASSED\n";
    } catch (const std::exception& e) {
        std::cerr << "Semantic analysis FAILED: " << e.what() << "\n";
        return 1;
    }

    // =====================
    // Stage 4: IR Generation
    // =====================
    std::cerr << "\n=== STAGE 4: INTERMEDIATE REPRESENTATION ===\n";
    IRBuilder irb(std::cout);
    irb.build(program.get());
    auto instrs = irb.instrs();
    std::cerr << "RAW IR instrs: " << instrs.size() << "\n";
    size_t show = std::min<size_t>(instrs.size(), 12);
    for (size_t i = 0; i < show; ++i) {
        const auto& ins = instrs[i];
        std::cerr << "  IR[" << i << "] " << static_cast<int>(ins.op)
                  << " a1=" << ins.arg1 << " a2=" << ins.arg2
                  << " res=" << ins.result << "\n";
    }
    if (instrs.size() > show) {
        std::cerr << "  ... (" << (instrs.size() - show) << " more instructions)\n";
    }

    // =====================
    // Stage 5: Optimizer
    // =====================
    std::cerr << "\n=== STAGE 5: CODE OPTIMIZATION ===\n";
    Optimizer opt(std::move(instrs));
    auto optimized = opt.optimize();
    std::cerr << "OPTIMIZED IR instrs: " << optimized.size() << "\n";

    // =====================
    // Stage 6: Code Generation
    // =====================
    std::cerr << "\n=== STAGE 6: CODE GENERATION ===\n";
    CodeGen cg(optimized);
    std::string cpp = cg.generate_cpp();

    std::string out_path = (argc > 2) ? argv[2] : "/tmp/zeid_out.cpp";
    std::ofstream out(out_path);
    out << cpp;
    out.close();

    std::cerr << "Generated C++ code to " << out_path << "\n";
    std::cerr << "Generated C++ lines: " << std::count(cpp.begin(), cpp.end(), '\n') << "\n";

    // Compile and run
    std::string exe = "/tmp/zeid_out";
    std::string cmd = "g++ -std=c++17 -O2 -o " + exe + " " + out_path;
    std::cerr << "\n=== COMPILING & RUNNING ===\n";
    std::cerr << "Command: " << cmd << "\n";
    int rc = std::system(cmd.c_str());
    if (rc != 0) {
        std::cerr << "Compilation failed\n";
        return 1;
    }
    rc = std::system(exe.c_str());
    return rc;
}
