from dataclasses import dataclass

KEYWORDS = {
    'var', 'if', 'else', 'while', 'print', 'and', 'or', 'not',
}

TT_INT = 'INT'
TT_ID = 'ID'
TT_STRING = 'STRING'
TT_TRUE = 'TRUE'
TT_FALSE = 'FALSE'
TT_PLUS = 'PLUS'
TT_MINUS = 'MINUS'
TT_STAR = 'STAR'
TT_SLASH = 'SLASH'
TT_MOD = 'MOD'
TT_EQ = 'EQ'
TT_EQEQ = 'EQEQ'
TT_NE = 'NE'
TT_LT = 'LT'
TT_GT = 'GT'
TT_LE = 'LE'
TT_GE = 'GE'
TT_BANG = 'BANG'
TT_AND = 'AND'
TT_OR = 'OR'
TT_NOT = 'NOT'
TT_LPAREN = 'LPAREN'
TT_RPAREN = 'RPAREN'
TT_LBRACE = 'LBRACE'
TT_RBRACE = 'RBRACE'
TT_SEMI = 'SEMI'
TT_COMMA = 'COMMA'
TT_EOF = 'EOF'


@dataclass
class Token:
    type: str
    value: object
    line: int
    col: int


class Lexer:
    def __init__(self, text: str):
        self.text = text
        self.pos = 0
        self.line = 1
        self.col = 1

    def error(self, msg: str):
        raise SyntaxError(f"{msg} at line {self.line}, col {self.col}")

    def peek(self) -> str:
        if self.pos >= len(self.text):
            return ''
        return self.text[self.pos]

    def advance(self) -> str:
        ch = self.peek()
        self.pos += 1
        if ch == '\n':
            self.line += 1
            self.col = 1
        else:
            self.col += 1
        return ch

    def skip_whitespace(self):
        while self.peek() in ' \t\r\n':
            self.advance()

    def read_number(self) -> int:
        start = self.pos
        while self.peek().isdigit():
            self.advance()
        return int(self.text[start:self.pos])

    def read_string(self) -> str:
        quote = self.advance()
        chars = []
        while self.peek() != quote and self.peek() != '':
            if self.peek() == '\\':
                self.advance()
                esc = self.peek()
                escapes = {'n': '\n', 't': '\t', '\\': '\\', '"': '"', "'": "'"}
                chars.append(escapes.get(esc, esc))
                self.advance()
            else:
                chars.append(self.advance())
        if self.peek() == '':
            self.error("unterminated string literal")
        self.advance()
        return ''.join(chars)

    def read_identifier(self) -> str:
        start = self.pos
        while self.peek().isalnum() or self.peek() == '_':
            self.advance()
        return self.text[start:self.pos]

    def tokenize(self):
        tokens = []
        while True:
            self.skip_whitespace()
            if self.peek() == '':
                tokens.append(Token(TT_EOF, None, self.line, self.col))
                break
            ch = self.peek()
            if ch.isdigit():
                tokens.append(Token(TT_INT, self.read_number(), self.line, self.col))
            elif ch.isalpha() or ch == '_':
                ident = self.read_identifier()
                if ident == 'true':
                    tokens.append(Token(TT_TRUE, True, self.line, self.col))
                elif ident == 'false':
                    tokens.append(Token(TT_FALSE, False, self.line, self.col))
                elif ident in KEYWORDS:
                    mapping = {
                        'var': 'VAR', 'if': 'IF', 'else': 'ELSE',
                        'while': 'WHILE', 'print': 'PRINT',
                        'and': 'AND', 'or': 'OR', 'not': 'NOT',
                    }
                    tokens.append(Token(mapping[ident], ident, self.line, self.col))
                else:
                    tokens.append(Token(TT_ID, ident, self.line, self.col))
            elif ch == '"' or ch == "'":
                tokens.append(Token(TT_STRING, self.read_string(), self.line, self.col))
            elif ch == '+':
                self.advance(); tokens.append(Token(TT_PLUS, '+', self.line, self.col))
            elif ch == '-':
                self.advance(); tokens.append(Token(TT_MINUS, '-', self.line, self.col))
            elif ch == '*':
                self.advance(); tokens.append(Token(TT_STAR, '*', self.line, self.col))
            elif ch == '/':
                self.advance(); tokens.append(Token(TT_SLASH, '/', self.line, self.col))
            elif ch == '%':
                self.advance(); tokens.append(Token(TT_MOD, '%', self.line, self.col))
            elif ch == '=':
                self.advance()
                if self.peek() == '=':
                    self.advance(); tokens.append(Token(TT_EQEQ, '==', self.line, self.col))
                else:
                    tokens.append(Token(TT_EQ, '=', self.line, self.col))
            elif ch == '!':
                self.advance()
                if self.peek() == '=':
                    self.advance(); tokens.append(Token(TT_NE, '!=', self.line, self.col))
                else:
                    tokens.append(Token(TT_BANG, '!', self.line, self.col))
            elif ch == '<':
                self.advance()
                if self.peek() == '=':
                    self.advance(); tokens.append(Token(TT_LE, '<=', self.line, self.col))
                else:
                    tokens.append(Token(TT_LT, '<', self.line, self.col))
            elif ch == '>':
                self.advance()
                if self.peek() == '=':
                    self.advance(); tokens.append(Token(TT_GE, '>=', self.line, self.col))
                else:
                    tokens.append(Token(TT_GT, '>', self.line, self.col))
            elif ch == '&':
                self.advance()
                if self.peek() == '&':
                    self.advance(); tokens.append(Token(TT_AND, '&&', self.line, self.col))
                else:
                    self.error("unexpected '&'")
            elif ch == '|':
                self.advance()
                if self.peek() == '|':
                    self.advance(); tokens.append(Token(TT_OR, '||', self.line, self.col))
                else:
                    self.error("unexpected '|'")
            elif ch == ';':
                self.advance(); tokens.append(Token(TT_SEMI, ';', self.line, self.col))
            elif ch == ',':
                self.advance(); tokens.append(Token(TT_COMMA, ',', self.line, self.col))
            elif ch == '(':
                self.advance(); tokens.append(Token(TT_LPAREN, '(', self.line, self.col))
            elif ch == ')':
                self.advance(); tokens.append(Token(TT_RPAREN, ')', self.line, self.col))
            elif ch == '{':
                self.advance(); tokens.append(Token(TT_LBRACE, '{', self.line, self.col))
            elif ch == '}':
                self.advance(); tokens.append(Token(TT_RBRACE, '}', self.line, self.col))
            else:
                self.error(f"unexpected character {ch!r}")
        return tokens
