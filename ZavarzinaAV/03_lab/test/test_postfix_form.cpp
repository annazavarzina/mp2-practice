#include "gtest.h"
#include "postfix_form.h"
#include <vector>

using namespace std;

// Проверка преобразования выражений

TEST(PostfixForm, can_getpostfix_simple_expression)
{
    ArithmeticExpression ae("A+B");

    EXPECT_EQ(ae.GetPostfix(), "AB+");
}

TEST(PostfixForm, can_getpostfix_complex_expression)
{
    ArithmeticExpression ae("A+(B-C)*D");

    EXPECT_EQ(ae.GetPostfix(), "ABC-D*+");
}

TEST(PostfixForm, can_getpostfix_expression_with_brackets)
{
    ArithmeticExpression ae("(A+B)*(C-D)");

    EXPECT_EQ(ae.GetPostfix(), "AB+CD-*");
}

TEST(PostfixForm, can_getpostfix_expression_with_priority)
{
    ArithmeticExpression ae("A+B*C");

    EXPECT_EQ(ae.GetPostfix(), "ABC*+");
}


// Проверка вычисления выражений

TEST(PostfixForm, can_compute_simple_expression)
{
    ArithmeticExpression ae("A+B");

    vector<pair<char, double>> vars =
    {
        { 'A', 2.0 },
        { 'B', 3.0 }
    };

    EXPECT_DOUBLE_EQ(ae.Compute(vars), 5.0);
}

TEST(PostfixForm, can_compute_complex_expression)
{
    ArithmeticExpression ae("A+(B-C)*D");

    vector<pair<char, double>> vars =
    {
        { 'A', 1.0 },
        { 'B', 5.0 },
        { 'C', 2.0 },
        { 'D', 3.0 }
    };

    EXPECT_DOUBLE_EQ(ae.Compute(vars), 10.0);
}

TEST(PostfixForm, can_compute_expression_with_all_operators)
{
    ArithmeticExpression ae("A+B*C-D/E");

    vector<pair<char, double>> vars =
    {
        { 'A', 10.0 },
        { 'B', 2.0 },
        { 'C', 3.0 },
        { 'D', 8.0 },
        { 'E', 4.0 }
    };

    EXPECT_DOUBLE_EQ(ae.Compute(vars), 14.0);
}


// Проверка ошибок

TEST(PostfixForm, cant_divide_by_zero)
{
    ArithmeticExpression ae("A/B");

    vector<pair<char, double>> vars =
    {
        { 'A', 5.0 },
        { 'B', 0.0 }
    };

    EXPECT_THROW(ae.Compute(vars), exception);
}

TEST(PostfixForm, cant_compute_without_variable_value)
{
    ArithmeticExpression ae("A+B");

    vector<pair<char, double>> vars =
    {
        { 'A', 2.0 }
    };

    EXPECT_THROW(ae.Compute(vars), exception);
}

TEST(PostfixForm, cant_use_incorrect_brackets)
{
    EXPECT_THROW(
        ArithmeticExpression("A+B)").GetPostfix(),
        exception
    );

    EXPECT_THROW(
        ArithmeticExpression("(A+B").GetPostfix(),
        exception
    );
}