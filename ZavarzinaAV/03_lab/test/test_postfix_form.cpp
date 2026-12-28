#include <gtest/gtest.h>
#include "postfix_form.h"
#include <vector>
#include <utility>
#include <string>
#include <stdexcept>

using namespace std;


TEST(PostfixForm, simple_expression)
{
    ArithmeticExpression expression("A+B");

    EXPECT_EQ(expression.GetPostfix(), "AB+");
}

TEST(PostfixForm, expression_with_priority)
{
    ArithmeticExpression expression("A+B*C");

    EXPECT_EQ(expression.GetPostfix(), "ABC*+");
}

TEST(PostfixForm, expression_with_brackets)
{
    ArithmeticExpression expression("(A+B)*(C-D)");

    EXPECT_EQ(expression.GetPostfix(), "AB+CD-*");
}

TEST(PostfixForm, expression_with_nested_brackets)
{
    ArithmeticExpression expression("A+(B-C)*D");

    EXPECT_EQ(expression.GetPostfix(), "ABC-D*+");
}

TEST(PostfixForm, expression_with_numbers)
{
    ArithmeticExpression expression("-5+A*2.5");

    EXPECT_EQ(expression.GetPostfix(), "5 ~ A 2.5 * +");
}

TEST(PostfixForm, expression_with_unary_minus)
{
    ArithmeticExpression expression("-A+B");

    EXPECT_EQ(expression.GetPostfix(), "A~B+");
}



TEST(PostfixForm, calculate_addition)
{
    ArithmeticExpression expression("A+B");
    vector<pair<char, double>> variables = { {'A', 2}, {'B', 3} };

    EXPECT_DOUBLE_EQ(expression.Compute(variables), 5);
}

TEST(PostfixForm, calculate_subtraction)
{
    ArithmeticExpression expression("A-B");
    vector<pair<char, double>> variables = { {'A', 7}, {'B', 3} };

    EXPECT_DOUBLE_EQ(expression.Compute(variables), 4);
}

TEST(PostfixForm, calculate_multiplication)
{
    ArithmeticExpression expression("A*B");
    vector<pair<char, double>> variables = { {'A', 2}, {'B', 3} };

    EXPECT_DOUBLE_EQ(expression.Compute(variables), 6);
}

TEST(PostfixForm, calculate_division)
{
    ArithmeticExpression expression("A/B");
    vector<pair<char, double>> variables = { {'A', 8}, {'B', 2} };

    EXPECT_DOUBLE_EQ(expression.Compute(variables), 4);
}

TEST(PostfixForm, calculate_expression_with_priority)
{
    ArithmeticExpression expression("A+B*C");
    vector<pair<char, double>> variables = { {'A', 2}, {'B', 3}, {'C', 4} };

    EXPECT_DOUBLE_EQ(expression.Compute(variables), 14);
}

TEST(PostfixForm, calculate_expression_with_numbers)
{
    ArithmeticExpression expression("-5+A*2.5");
    vector<pair<char, double>> variables = { {'A', 4} };

    EXPECT_DOUBLE_EQ(expression.Compute(variables), 5);
}

TEST(PostfixForm, calculate_expression_with_unary_minus)
{
    ArithmeticExpression expression("-A+B");
    vector<pair<char, double>> variables = { {'A', 3}, {'B', 5} };

    EXPECT_DOUBLE_EQ(expression.Compute(variables), 2);
}



TEST(PostfixForm, division_by_zero)
{
    ArithmeticExpression expression("A/B");
    vector<pair<char, double>> variables = { {'A', 5}, {'B', 0} };

    EXPECT_THROW(expression.Compute(variables), runtime_error);
}

TEST(PostfixForm, missing_variable_value)
{
    ArithmeticExpression expression("A+B");
    vector<pair<char, double>> variables = { {'A', 2} };

    EXPECT_THROW(expression.Compute(variables), runtime_error);
}

TEST(PostfixForm, empty_expression)
{
    ArithmeticExpression expression("");

    EXPECT_THROW(expression.GetPostfix(), runtime_error);
}