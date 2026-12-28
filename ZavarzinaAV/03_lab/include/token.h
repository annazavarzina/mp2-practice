#pragma once

#include <string>
#include <vector>
using namespace std;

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
    string text;

    Token(LexemeType token_kind, const string& token_text): kind(token_kind), text(token_text) {}
};

class Tokenizer {
public:
    static vector<Token> Tokenize(const string& expression);
};
