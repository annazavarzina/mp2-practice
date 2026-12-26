#pragma once

#include <string>
#include <vector>

enum class LexemeType {
    Number,
    Variable,
    BinaryOperator,
    UnaryMinus,
    LeftParen,
    RightParen
};

struct Token {
    LexemeType kind;
    std::string text;

    Token(LexemeType token_kind, const std::string& token_text)
        : kind(token_kind), text(token_text) {}
};

class Tokenizer {
public:
    // Разбивает выражение на числа, переменные, операторы и скобки.
    static std::vector<Token> Tokenize(const std::string& expression);
};
