#pragma once

#include <string>
#include <vector>
#include <utility>
#include "token.h"

using namespace std;

class ArithmeticExpression
{
private:
    string expression;

    vector<Token> ToPostfixTokens() const;
    vector<char> GetUnique() const;
    bool FindVariableValue(char name, const vector<pair<char, double>>& vars, double& value) const;
    double Calculate(char op, double a, double b) const;

public:
    explicit ArithmeticExpression(const string& ex);
    string GetPostfix() const;
    double Compute(const vector<pair<char, double>>& vars) const;
    vector<pair<char, double>> MakeVectorPair() const;
};
