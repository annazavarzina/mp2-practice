#include "postfix_form.h"
#include<iostream>
#include "Stack.h"
#include<cctype>
#include<algorithm>
using namespace std;


ArithmeticExpression::ArithmeticExpression(const string& ex)
    : expression(ex), operatorStack(ex.size() + 1),postfixStack(ex.size() + 1){}


string ArithmeticExpression::GetPostfix(){

    CheckExpression();
    operatorStack.clear();
    postfixStack.clear();

    for (char c : expression){

        if (isalpha(static_cast<unsigned char>(c))) 

            postfixStack.push(c);

        else if (c == '(')

            operatorStack.push(c);

        else if (c == ')'){

            ProcessClosingBracket();
        }

        else if (c == '+' || c == '-' || c == '*' || c == '/')

            ProcessOperator(c);

        else

            throw std::runtime_error("Incorrect symbol");
    }

    MoveRemainingOperators();

    string result;

    while (!postfixStack.is_empty()){

        char op = postfixStack.top();
        postfixStack.pop();
        result += op;
    }

    reverse(result.begin(), result.end());
    return result;
}



double ArithmeticExpression::Compute(const vector<pair<char, double>>& vars)
{
    string postfix = GetPostfix();

    Stack<double> valueStack(expression.size() + 1);

    for (char c : postfix){

        if (isalpha(static_cast<unsigned char>(c))){

            double value;

            if (!FindVariableValue(c, vars, value))
                throw runtime_error("Variable not found");

            valueStack.push(value);
        }
        else{

            if (valueStack.is_empty())
                throw runtime_error("Incorrect expression");

            double b = valueStack.top();
            valueStack.pop();

            if (valueStack.is_empty())
                throw runtime_error("Incorrect expression");

            double a = valueStack.top();
            valueStack.pop();

            double result = Calculate(c, a, b);

            valueStack.push(result);
        }
    }

    if (valueStack.is_empty())
        throw runtime_error("Incorrect expression");

    double answer = valueStack.top();
    valueStack.pop();

    if (!valueStack.is_empty())
        throw runtime_error("Incorrect expression");

    return answer;
}

vector<pair<char, double>> ArithmeticExpression::MakeVectorPair(){

    vector<pair<char, double>> vars;

    for (char c : expression){

        if (isalpha(static_cast<unsigned char>(c))){
            double value;

            if (!FindVariableValue(c, vars, value)) {
                cout << "Введите значение " << c << ": ";
                cin >> value;
                vars.push_back({ c, value });
            }
        }
    }

    return vars;
}


int ArithmeticExpression::Priority(char op) {

    switch (op) {

    case '+':
    case '-':
        return 1;

    case '*':
    case '/':
        return 2;

    default:
        return 0;
    }
}


void ArithmeticExpression::ProcessOperator(char op) {
    while (!operatorStack.is_empty() && operatorStack.top() != '(' && Priority(operatorStack.top()) >= Priority(op)) {

        char op = operatorStack.top();
        operatorStack.pop();
        postfixStack.push(op);
    }

    operatorStack.push(op);
}


void ArithmeticExpression::ProcessClosingBracket() {
    while (!operatorStack.is_empty() && operatorStack.top() != '(') {

        postfixStack.push(operatorStack.top());
        operatorStack.pop();
    }

    if (operatorStack.is_empty())
        throw std::runtime_error("Incorrect brackets");

    operatorStack.pop();
}


void ArithmeticExpression::MoveRemainingOperators() {
    while (!operatorStack.is_empty()) {

        if (operatorStack.top() == '(')
            throw std::runtime_error("Incorrect brackets");

        char op = operatorStack.top();
        operatorStack.pop();
        postfixStack.push(op);
    }
}

bool ArithmeticExpression::FindVariableValue(char name, const vector<pair<char, double>>& vars, double& value ) {

    for (const auto& var : vars) {

        if (var.first == name) {

            value=var.second;
            return true;
        }
    }
    return false;
}

double ArithmeticExpression::Calculate(char op, double a, double b) {

    switch (op)
    {
    case '+':
        return a + b;

    case '-':
        return a - b;
      
    case '*':
        return  a * b;

    case '/':
        if (b == 0)
            throw std::runtime_error("Division by zero");

        return a / b;

    default:
        throw std::runtime_error("Unknown operator");
    }
}

//A+B*A
vector<char> ArithmeticExpression::GetUnique()
{
    vector<char> result;

    for (char c : expression)
    {
        if (isalpha(static_cast<unsigned char>(c)))
        {
            if (find(result.begin(), result.end(), c) == result.end())
                result.push_back(c);
        }
    }

    return result;
}

void ArithmeticExpression::CheckExpression() const
{
    bool expectOperand = true;
    int brackets = 0;

    for (char c : expression)
    {
        if (isspace(static_cast<unsigned char>(c)))
            continue;

        if (isalpha(static_cast<unsigned char>(c)))
        {
            if (!expectOperand)
                throw runtime_error("Incorrect expression");

            expectOperand = false;
        }
        else if (c == '(')
        {
            if (!expectOperand)
                throw runtime_error("Incorrect expression");

            brackets++;
            expectOperand = true;
        }
        else if (c == ')')
        {
            if (expectOperand || brackets == 0)
                throw runtime_error("Incorrect expression");

            brackets--;
            expectOperand = false;
        }
        else if (c == '+' || c == '-' || c == '*' || c == '/')
        {
            if (expectOperand)
                throw runtime_error("Incorrect expression");

            expectOperand = true;
        }
        else
            throw runtime_error("Incorrect symbol");
    }

    if (expectOperand || brackets != 0)
        throw runtime_error("Incorrect expression");
}
