#include "postfix_form.h"

#include <algorithm>
#include <cctype>
#include <iostream>
#include <stdexcept>
#include <string>

namespace {
int Priority(const Token& token)
{
    if (token.kind == LexemeType::UnaryMinus)
        return 3;
    if (token.kind != LexemeType::BinaryOperator)
        return 0;

    switch (token.text[0]) {
    case '*':
    case '/': return 2;
    case '+':
    case '-': return 1;
    default: return 0;
    }
}

bool IsRightAssociative(const Token& token)
{
    return token.kind == LexemeType::UnaryMinus;
}
}

ArithmeticExpression::ArithmeticExpression(const string& ex)
    : expression(ex)
{
}

vector<Token> ArithmeticExpression::ToPostfixTokens() const
{
    const vector<Token> input = Tokenizer::Tokenize(expression);
    vector<Token> output;
    vector<Token> operators;

    for (const Token& token : input) {
        if (token.kind == LexemeType::Number || token.kind == LexemeType::Variable) {
            output.push_back(token);
        } else if (token.kind == LexemeType::LeftParen) {
            operators.push_back(token);
        } else if (token.kind == LexemeType::RightParen) {
            while (!operators.empty() && operators.back().kind != LexemeType::LeftParen) {
                output.push_back(operators.back());
                operators.pop_back();
            }
            if (operators.empty())
                throw runtime_error("Incorrect brackets");
            operators.pop_back();
        } else {
            while (!operators.empty() &&
                   operators.back().kind != LexemeType::LeftParen &&
                   (Priority(operators.back()) > Priority(token) ||
                    (Priority(operators.back()) == Priority(token) &&
                     !IsRightAssociative(token)))) {
                output.push_back(operators.back());
                operators.pop_back();
            }
            operators.push_back(token);
        }
    }

    while (!operators.empty()) {
        if (operators.back().kind == LexemeType::LeftParen)
            throw runtime_error("Incorrect brackets");
        output.push_back(operators.back());
        operators.pop_back();
    }

    return output;
}

string ArithmeticExpression::GetPostfix() const
{
    const vector<Token> postfix = ToPostfixTokens();
    const bool hasNumber = any_of(postfix.begin(), postfix.end(),
        [](const Token& token) { return token.kind == LexemeType::Number; });

    string result;
    for (const Token& token : postfix) {
        if (!result.empty())
            result += hasNumber ? " " : "";
        result += token.text;
    }
    return result;
}

double ArithmeticExpression::Compute(const vector<pair<char, double>>& vars) const
{
    const vector<Token> postfix = ToPostfixTokens();
    vector<double> values;
    values.reserve(postfix.size());

    for (const Token& token : postfix) {
        if (token.kind == LexemeType::Number) {
            try {
                std::size_t parsed = 0;
                const double number = std::stod(token.text, &parsed);
                if (parsed != token.text.size())
                    throw runtime_error("Invalid number");
                values.push_back(number);
            } catch (const std::exception&) {
                throw runtime_error("Invalid numeric token");
            }
        } else if (token.kind == LexemeType::Variable) {
            double value = 0.0;
            if (!FindVariableValue(token.text[0], vars, value))
                throw runtime_error(string("Variable value not found: ") + token.text);
            values.push_back(value);
        } else if (token.kind == LexemeType::UnaryMinus) {
            if (values.empty())
                throw runtime_error("Incorrect expression: missing operand for unary minus");
            values.back() = -values.back();
        } else {
            if (values.size() < 2)
                throw runtime_error("Incorrect expression: missing operand");
            const double b = values.back();
            values.pop_back();
            const double a = values.back();
            values.pop_back();
            values.push_back(Calculate(token.text[0], a, b));
        }
    }

    if (values.size() != 1)
        throw runtime_error("Incorrect expression");
    return values.back();
}

vector<pair<char, double>> ArithmeticExpression::MakeVectorPair() const
{
    vector<pair<char, double>> vars;
    for (char name : GetUnique()) {
        double value = 0.0;
        cout << "Введите значение " << name << ": ";
        if (!(cin >> value))
            throw runtime_error("Incorrect variable value");
        vars.push_back({name, value});
    }
    return vars;
}

bool ArithmeticExpression::FindVariableValue(
    char name, const vector<pair<char, double>>& vars, double& value) const
{
    for (const auto& var : vars) {
        if (var.first == name) {
            value = var.second;
            return true;
        }
    }
    return false;
}

double ArithmeticExpression::Calculate(char op, double a, double b) const
{
    switch (op) {
    case '+': return a + b;
    case '-': return a - b;
    case '*': return a * b;
    case '/':
        if (b == 0.0)
            throw runtime_error("Division by zero");
        return a / b;
    default:
        throw runtime_error("Unknown operator");
    }
}

vector<char> ArithmeticExpression::GetUnique() const
{
    vector<char> result;
    for (const Token& token : Tokenizer::Tokenize(expression)) {
        if (token.kind == LexemeType::Variable) {
            const char name = token.text[0];
            if (find(result.begin(), result.end(), name) == result.end())
                result.push_back(name);
        }
    }
    return result;
}
