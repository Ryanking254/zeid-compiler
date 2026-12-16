#ifndef ZEID_PARSER_H
#define ZEID_PARSER_H

#include "ast.h"
#include "lexer.h"

namespace zeid {

class Parser {
public:
    explicit Parser(std::vector<Token> tokens);

    std::unique_ptr<Program> parse();

private:
    std::vector<Token> tokens_;
    size_t pos_ = 0;

    const Token& peek();
    const Token& advance();
    bool is_at_end();
    bool check(TokenType type);
    bool match(TokenType type);
    void consume(TokenType type, const std::string& msg);
    void error(const Token& tok, const std::string& msg);

    std::unique_ptr<Node> statement();
    std::unique_ptr<Node> declaration();
    std::unique_ptr<Node> assignment_stmt();
    std::unique_ptr<Node> print_stmt();
    std::unique_ptr<Node> block();
    std::unique_ptr<Node> if_stmt();
    std::unique_ptr<Node> while_stmt();
    std::unique_ptr<Node> assignment();

    std::unique_ptr<Node> equality();
    std::unique_ptr<Node> comparison();
    std::unique_ptr<Node> term();
    std::unique_ptr<Node> factor();
    std::unique_ptr<Node> unary();
    std::unique_ptr<Node> primary();
};

} // namespace zeid

#endif
