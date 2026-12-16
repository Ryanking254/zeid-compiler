#include "parser.h"
#include <stdexcept>

namespace zeid {

Parser::Parser(std::vector<Token> tokens) : tokens_(std::move(tokens)) {}

const Token& Parser::peek() { return tokens_[pos_]; }

const Token& Parser::advance() {
    if (!is_at_end()) pos_++;
    return tokens_[pos_ - 1];
}

bool Parser::is_at_end() { return peek().type == TokenType::EOF_; }

bool Parser::check(TokenType type) {
    if (is_at_end()) return false;
    return peek().type == type;
}

bool Parser::match(TokenType type) {
    if (check(type)) {
        advance();
        return true;
    }
    return false;
}

void Parser::consume(TokenType type, const std::string& msg) {
    if (check(type)) {
        advance();
        return;
    }
    error(peek(), msg);
}

void Parser::error(const Token& tok, const std::string& msg) {
    throw std::runtime_error("Parse error at line " + std::to_string(tok.line) +
                             ", col " + std::to_string(tok.col) + ": " + msg);
}

std::unique_ptr<Program> Parser::parse() {
    auto program = std::make_unique<Program>();
    while (!is_at_end()) {
        program->statements.push_back(declaration());
    }
    return program;
}

std::unique_ptr<Node> Parser::declaration() {
    if (match(TokenType::VAR)) {
        consume(TokenType::ID, "expected variable name");
        std::string name = tokens_[pos_ - 1].lexeme;
        std::unique_ptr<Node> init = nullptr;
        if (match(TokenType::EQ)) {
            init = equality();
        }
        consume(TokenType::SEMI, "expected ';' after variable declaration");
        return std::make_unique<VarDecl>(VarDecl{name, std::move(init)});
    }
    if (match(TokenType::PRINT)) return print_stmt();
    if (match(TokenType::IF)) return if_stmt();
    if (match(TokenType::WHILE)) return while_stmt();
    if (match(TokenType::LBRACE)) return block();
    return assignment_stmt();
}

std::unique_ptr<Node> Parser::print_stmt() {
    auto expr = equality();
    consume(TokenType::SEMI, "expected ';' after print");
    return std::make_unique<PrintStmt>(PrintStmt{std::move(expr)});
}

std::unique_ptr<Node> Parser::block() {
    auto block = std::make_unique<Block>();
    while (!check(TokenType::RBRACE) && !is_at_end()) {
        block->statements.push_back(declaration());
    }
    consume(TokenType::RBRACE, "expected '}' after block");
    return block;
}

std::unique_ptr<Node> Parser::assignment_stmt() {
    // Look ahead for ID =
    if (peek().type == TokenType::ID) {
        size_t saved = pos_;
        const Token& name_tok = advance();
        if (match(TokenType::EQ)) {
            auto value = equality();
            consume(TokenType::SEMI, "expected ';' after assignment");
            return std::make_unique<Assign>(Assign{name_tok.lexeme, std::move(value)});
        }
        pos_ = saved;
    }
    auto expr = equality();
    consume(TokenType::SEMI, "expected ';' after expression");
    return expr;
}

std::unique_ptr<Node> Parser::statement() {
    return declaration();
}

std::unique_ptr<Node> Parser::if_stmt() {
    consume(TokenType::LPAREN, "expected '(' after 'if'");
    auto cond = equality();
    consume(TokenType::RPAREN, "expected ')' after condition");
    auto then_branch = statement();
    std::unique_ptr<Node> else_branch = nullptr;
    if (match(TokenType::ELSE)) {
        else_branch = statement();
    }
    return std::make_unique<IfStmt>(IfStmt{std::move(cond), std::move(then_branch), std::move(else_branch)});
}

std::unique_ptr<Node> Parser::while_stmt() {
    consume(TokenType::LPAREN, "expected '(' after 'while'");
    auto cond = equality();
    consume(TokenType::RPAREN, "expected ')' after condition");
    auto body = statement();
    return std::make_unique<WhileStmt>(WhileStmt{std::move(cond), std::move(body)});
}

std::unique_ptr<Node> Parser::equality() {
    auto left = comparison();
    while (match(TokenType::EQEQ) || match(TokenType::NE) ||
           match(TokenType::AND) || match(TokenType::OR)) {
        std::string op = tokens_[pos_ - 1].lexeme;
        auto right = comparison();
        left = std::make_unique<BinOp>(BinOp{std::move(left), op, std::move(right)});
    }
    return left;
}

std::unique_ptr<Node> Parser::comparison() {
    auto left = term();
    while (match(TokenType::LT) || match(TokenType::GT) ||
           match(TokenType::LE) || match(TokenType::GE)) {
        std::string op = tokens_[pos_ - 1].lexeme;
        auto right = term();
        left = std::make_unique<BinOp>(BinOp{std::move(left), op, std::move(right)});
    }
    return left;
}

std::unique_ptr<Node> Parser::term() {
    auto left = factor();
    while (match(TokenType::PLUS) || match(TokenType::MINUS)) {
        std::string op = tokens_[pos_ - 1].lexeme;
        auto right = factor();
        left = std::make_unique<BinOp>(BinOp{std::move(left), op, std::move(right)});
    }
    return left;
}

std::unique_ptr<Node> Parser::factor() {
    auto left = unary();
    while (match(TokenType::STAR) || match(TokenType::SLASH) || match(TokenType::MOD)) {
        std::string op = tokens_[pos_ - 1].lexeme;
        auto right = unary();
        left = std::make_unique<BinOp>(BinOp{std::move(left), op, std::move(right)});
    }
    return left;
}

std::unique_ptr<Node> Parser::unary() {
    if (match(TokenType::BANG) || match(TokenType::MINUS)) {
        std::string op = tokens_[pos_ - 1].lexeme;
        auto operand = unary();
        return std::make_unique<UnaryOp>(UnaryOp{op, std::move(operand)});
    }
    return primary();
}

std::unique_ptr<Node> Parser::primary() {
    if (match(TokenType::INT)) {
        return std::make_unique<Literal>(Literal{Literal::Type::Int,
                                                 tokens_[pos_ - 1].int_val});
    }
    if (match(TokenType::STRING)) {
        return std::make_unique<Literal>(Literal{Literal::Type::String,
                                                 0, tokens_[pos_ - 1].str_val});
    }
    if (match(TokenType::TRUE_)) {
        return std::make_unique<Literal>(Literal{Literal::Type::Bool, 0, "", true});
    }
    if (match(TokenType::FALSE_)) {
        return std::make_unique<Literal>(Literal{Literal::Type::Bool, 0, "", false});
    }
    if (match(TokenType::ID)) {
        return std::make_unique<Var>(Var{tokens_[pos_ - 1].lexeme});
    }
    if (match(TokenType::LPAREN)) {
        auto expr = equality();
        consume(TokenType::RPAREN, "expected ')' after expression");
        return expr;
    }
    error(peek(), "expected expression");
    return nullptr;
}

} // namespace zeid
