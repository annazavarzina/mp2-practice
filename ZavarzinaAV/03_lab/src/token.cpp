#include "token.h"

#include <cctype>
#include <stdexcept>

std::vector<Token> Tokenizer::Tokenize(const std::string& expression)
{
    std::vector<Token> tokens;
    bool expectOperand = true;
    int bracketBalance = 0;
    std::size_t i = 0;

    while (i < expression.size()) {
        const unsigned char ch = static_cast<unsigned char>(expression[i]);

        if (std::isspace(ch)) {
            ++i;
            continue;
        }

        if (std::isdigit(ch) || expression[i] == '.') {
            if (!expectOperand)
                throw std::runtime_error("Missing operator between operands");

            const std::size_t start = i;
            bool hasDigit = false;
            bool hasDot = false;

            while (i < expression.size()) {
                const char current = expression[i];
                if (std::isdigit(static_cast<unsigned char>(current))) {
                    hasDigit = true;
                    ++i;
                } else if (current == '.') {
                    if (hasDot)
                        throw std::runtime_error("Invalid number: more than one decimal point");
                    hasDot = true;
                    ++i;
                } else {
                    break;
                }
            }

            if (!hasDigit)
                throw std::runtime_error("Invalid number");

            tokens.emplace_back(LexemeType::Number, expression.substr(start, i - start));
            expectOperand = false;
            continue;
        }

        if (std::isalpha(ch)) {
            if (!expectOperand)
                throw std::runtime_error("Missing operator between operands");
            tokens.emplace_back(LexemeType::Variable, std::string(1, expression[i]));
            expectOperand = false;
            ++i;
            continue;
        }

        const char symbol = expression[i];
        if (symbol == '(') {
            if (!expectOperand)
                throw std::runtime_error("Missing operator before '('");
            tokens.emplace_back(LexemeType::LeftParen, "(");
            ++bracketBalance;
            expectOperand = true;
            ++i;
            continue;
        }

        if (symbol == ')') {
            if (expectOperand || bracketBalance == 0)
                throw std::runtime_error("Incorrect expression or brackets");
            tokens.emplace_back(LexemeType::RightParen, ")");
            --bracketBalance;
            expectOperand = false;
            ++i;
            continue;
        }

        if (symbol == '+' || symbol == '-' || symbol == '*' || symbol == '/') {
            if (expectOperand) {
                if (symbol != '-')
                    throw std::runtime_error("Unexpected binary operator");
                tokens.emplace_back(LexemeType::UnaryMinus, "~");
                // Still expecting an operand: supports --A and -(A+B).
            } else {
                tokens.emplace_back(LexemeType::BinaryOperator, std::string(1, symbol));
                expectOperand = true;
            }
            ++i;
            continue;
        }

        throw std::runtime_error("Incorrect symbol in expression");
    }

    if (tokens.empty() || expectOperand || bracketBalance != 0)
        throw std::runtime_error("Incomplete expression or incorrect brackets");

    return tokens;
}
