#ifndef ZEID_LEXER_H
#define ZEID_LEXER_H

#include <string>
#include <unordered_map>
#include <vector>
#include <variant>

namespace zeid {

enum class TokenType {
    INT, ID, STRING,
    TRUE_, FALSE_,
    PLUS, MINUS, STAR, SLASH, MOD,
    EQ, EQEQ, NE, LT, GT, LE, GE, BANG,
    AND, OR, NOT,
    LPAREN, RPAREN, LBRACE, RBRACE, SEMI, COMMA,
    VAR, IF, ELSE, WHILE, PRINT,
    EOF_
};

struct Token {
    TokenType type;
    std::string lexeme;
    long long int_val;
    std::string str_val;
    bool bool_val;
    int line;
    int col;
};

class Lexer {
public:
    explicit Lexer(std::string text);

    std::vector<Token> tokenize();

private:
    std::string text_;
    size_t pos_ = 0;
    int line_ = 1;
    int col_ = 1;

    char peek();
    char advance();
    bool is_at_end();
    void skip_whitespace();
    Token read_number();
    Token read_string();
    Token read_identifier();
    void error(const std::string& msg);
    Token make_token(TokenType type, const std::string& lexeme,
                     long long iv = 0, const std::string& sv = "", bool bv = false);
};

} // namespace zeid

#endif
