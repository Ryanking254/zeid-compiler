#include "lexer.h"
#include <stdexcept>

namespace zeid {

Lexer::Lexer(std::string text) : text_(std::move(text)) {}

char Lexer::peek() {
    if (is_at_end()) return '\0';
    return text_[pos_];
}

char Lexer::advance() {
    char ch = peek();
    pos_++;
    if (ch == '\n') {
        line_++;
        col_ = 1;
    } else {
        col_++;
    }
    return ch;
}

bool Lexer::is_at_end() { return pos_ >= text_.size(); }

void Lexer::skip_whitespace() {
    while (true) {
        char c = peek();
        if (c == ' ' || c == '\t' || c == '\r' || c == '\n') advance();
        else break;
    }
}

Token Lexer::read_number() {
    size_t start = pos_;
    while (!is_at_end() && std::isdigit(peek())) advance();
    long long v = std::stoll(text_.substr(start, pos_ - start));
    return make_token(TokenType::INT, text_.substr(start, pos_ - start), v);
}

Token Lexer::read_string() {
    char quote = advance();
    std::string chars;
    while (!is_at_end() && peek() != quote) {
        if (peek() == '\\') {
            advance();
            char esc = peek();
            switch (esc) {
                case 'n': chars += '\n'; break;
                case 't': chars += '\t'; break;
                case '\\': chars += '\\'; break;
                case '"': chars += '"'; break;
                case '\'': chars += '\''; break;
                default: chars += esc; break;
            }
            advance();
        } else {
            chars += advance();
        }
    }
    if (is_at_end()) error("unterminated string literal");
    advance(); // closing quote
    return make_token(TokenType::STRING, chars, 0, chars);
}

Token Lexer::read_identifier() {
    size_t start = pos_;
    while (!is_at_end() && (std::isalnum(peek()) || peek() == '_')) advance();
    std::string ident = text_.substr(start, pos_ - start);

    if (ident == "true")
        return make_token(TokenType::TRUE_, ident, 0, "", true);
    if (ident == "false")
        return make_token(TokenType::FALSE_, ident, 0, "", false);

    static const std::unordered_map<std::string, TokenType> keywords = {
        {"var", TokenType::VAR}, {"if", TokenType::IF}, {"else", TokenType::ELSE},
        {"while", TokenType::WHILE}, {"print", TokenType::PRINT},
        {"and", TokenType::AND}, {"or", TokenType::OR}, {"not", TokenType::NOT},
    };
    auto it = keywords.find(ident);
    if (it != keywords.end())
        return make_token(it->second, ident);
    return make_token(TokenType::ID, ident);
}

void Lexer::error(const std::string& msg) {
    throw std::runtime_error(msg + " at line " + std::to_string(line_) +
                             ", col " + std::to_string(col_));
}

Token Lexer::make_token(TokenType type, const std::string& lexeme,
                        long long iv, const std::string& sv, bool bv) {
    Token t{type, lexeme, iv, sv, bv, line_, col_};
    return t;
}

std::vector<Token> Lexer::tokenize() {
    std::vector<Token> tokens;
    while (true) {
        skip_whitespace();
        if (is_at_end()) {
            tokens.push_back(make_token(TokenType::EOF_, ""));
            break;
        }
        char ch = peek();
        if (std::isdigit(ch)) {
            tokens.push_back(read_number());
        } else if (std::isalpha(ch) || ch == '_') {
            tokens.push_back(read_identifier());
        } else if (ch == '"' || ch == '\'') {
            tokens.push_back(read_string());
        } else {
            advance();
            switch (ch) {
                case '+': tokens.push_back(make_token(TokenType::PLUS, "+")); break;
                case '-': tokens.push_back(make_token(TokenType::MINUS, "-")); break;
                case '*': tokens.push_back(make_token(TokenType::STAR, "*")); break;
                case '/':
                    if (peek() == '/') {
                        while (!is_at_end() && peek() != '\n') advance();
                    } else {
                        tokens.push_back(make_token(TokenType::SLASH, "/"));
                    }
                    break;
                case '%': tokens.push_back(make_token(TokenType::MOD, "%")); break;
                case '=':
                    if (peek() == '=') { advance(); tokens.push_back(make_token(TokenType::EQEQ, "==")); }
                    else tokens.push_back(make_token(TokenType::EQ, "="));
                    break;
                case '!':
                    if (peek() == '=') { advance(); tokens.push_back(make_token(TokenType::NE, "!=")); }
                    else tokens.push_back(make_token(TokenType::BANG, "!"));
                    break;
                case '<':
                    if (peek() == '=') { advance(); tokens.push_back(make_token(TokenType::LE, "<=")); }
                    else tokens.push_back(make_token(TokenType::LT, "<"));
                    break;
                case '>':
                    if (peek() == '=') { advance(); tokens.push_back(make_token(TokenType::GE, ">=")); }
                    else tokens.push_back(make_token(TokenType::GT, ">"));
                    break;
                case '&':
                    if (peek() == '&') { advance(); tokens.push_back(make_token(TokenType::AND, "&&")); }
                    else error("unexpected '&'");
                    break;
                case '|':
                    if (peek() == '|') { advance(); tokens.push_back(make_token(TokenType::OR, "||")); }
                    else error("unexpected '|'");
                    break;
                case ';': tokens.push_back(make_token(TokenType::SEMI, ";")); break;
                case ',': tokens.push_back(make_token(TokenType::COMMA, ",")); break;
                case '(': tokens.push_back(make_token(TokenType::LPAREN, "(")); break;
                case ')': tokens.push_back(make_token(TokenType::RPAREN, ")")); break;
                case '{': tokens.push_back(make_token(TokenType::LBRACE, "{")); break;
                case '}': tokens.push_back(make_token(TokenType::RBRACE, "}")); break;
                default: error("unexpected character " + std::string(1, ch)); break;
            }
        }
    }
    return tokens;
}

} // namespace zeid
