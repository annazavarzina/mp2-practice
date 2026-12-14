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
    Stack<char> operatorStack;
    Stack<char> postfixStack;

    int Priority(char op);
    void ProcessOperator(char op);
    void ProcessClosingBracket();
    void MoveRemainingOperators();
    bool FindVariableValue(char name,const vector<pair<char, double>>& vars,double& value);
    double Calculate(char op, double a, double b);
    void CheckExpression() const;

public:
    ArithmeticExpression(const string& ex);
    string GetPostfix();
    double Compute(const vector<pair<char, double>>& vars);
    vector<pair<char, double>> MakeVectorPair();
    vector<char> GetUnique();
};