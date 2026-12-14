#pragma once

#include <string>
#include <vector>
#include <utility>
#include "Stack.h"
using namespace std;

class ArithmeticExpression
{
private:
    string expression;
    Stack<char> operatorStack; // перенести во внутрь методов
    Stack<char> postfixStack; // перенести во внутрь методов

    int Priority(char op) const;
    void ProcessOperator(char op);
    void ProcessClosingBracket();
    void MoveRemainingOperators();
    bool FindVariableValue(char name,const vector<pair<char, double>>& vars,double& value);
    double Calculate(char op, double a, double b);
    void CheckExpression() const;

public:
    ArithmeticExpression(const string& ex);
    string GetPostfix(); // const
    double Compute(const vector<pair<char, double>>& vars); // const
    vector<pair<char, double>> MakeVectorPair(); // const
    vector<char> GetUnique(); // const private
};