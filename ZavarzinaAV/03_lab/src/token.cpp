#include "token.h"

#include <cctype>
#include <stdexcept>
using namespace std;

vector<Token> Tokenizer::Tokenize(const string& expression)
{
    vector<Token> tokens;
    bool expectOperand = true;
    int bracketBalance = 0;
    size_t i = 0;

    while (i < expression.size()) {
        const unsigned char ch = static_cast<unsigned char>(expression[i]);

        if (isspace(ch)) {
            ++i;
            continue;
        }

        if (isdigit(ch) || expression[i] == '.') {
            if (!expectOperand)
                throw runtime_error("нет операции между операторами");

            const size_t start = i;
            bool hasDigit = false; 
            bool hasDot = false; 

            while (i < expression.size()) {
                const char current = expression[i];

                if (isdigit(static_cast<unsigned char>(current))) {
                    hasDigit = true;
                    ++i;
                } else if (current == '.') {
                    if (hasDot)
                        throw runtime_error("точка уже была");
                    hasDot = true;
                    ++i;
                } else {
                    break;
                }
            }

            if (!hasDigit)
                throw runtime_error("Invalid number");

            tokens.emplace_back(LexemeType::Number, expression.substr(start, i - start));
            expectOperand = false;
            continue;
        }

        if (isalpha(ch)) {
            if (!expectOperand)
                throw runtime_error("нет операции между операторами");
            tokens.emplace_back(LexemeType::Variable, string(1, expression[i]));
            expectOperand = false;
            ++i;
            continue;
        }

        const char symbol = expression[i];
        if (symbol == '(') {
            if (!expectOperand)
                throw runtime_error("Missing operator before '('");
            tokens.emplace_back(LexemeType::LeftParen, "(");
            ++bracketBalance;
            expectOperand = true;
            ++i;
            continue;
        }

        if (symbol == ')') {
            if (expectOperand || bracketBalance == 0)
                throw runtime_error("Incorrect expression or brackets");
            tokens.emplace_back(LexemeType::RightParen, ")");
            --bracketBalance;
            expectOperand = false;
            ++i;
            continue;
        }

        if (symbol == '+' || symbol == '-' || symbol == '*' || symbol == '/') {
            if (expectOperand) {
                if (symbol != '-')
                    throw runtime_error("Unexpected binary operator");
                tokens.emplace_back(LexemeType::UnaryMinus, "~");
                
            } else {
                tokens.emplace_back(LexemeType::BinaryOperator, string(1, symbol));
                expectOperand = true;
            }
            ++i;
            continue;
        }

        throw runtime_error("Incorrect symbol in expression");
    }

    if (tokens.empty() || expectOperand || bracketBalance != 0)
        throw runtime_error("Incomplete expression or incorrect brackets");

    return tokens;
}
