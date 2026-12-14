#include "gtest.h"
#include "postfix_form.h"
#include <vector>

using namespace std;

TEST(PostfixForm, can_find_unique_in_simple_expression) {
    ArithmeticExpression ae("A+B-A");
    vector<char> expected = { 'A', 'B' };
    EXPECT_EQ(ae.GetUnique(), expected);
}

TEST(PostfixForm, can_find_unique_in_complex_expression) {
    ArithmeticExpression ae("(A+B)*C-D/E");
    vector<char> expected = { 'A', 'B', 'C', 'D', 'E' };
    EXPECT_EQ(ae.GetUnique(), expected);
}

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

TEST(PostfixForm, cant_double_operators) {
    ArithmeticExpression ae1("A++B");
    EXPECT_THROW(ae1.GetPostfix(), std::exception);

    ArithmeticExpression ae2("A+++B");
    EXPECT_THROW(ae2.GetPostfix(), std::exception);

    ArithmeticExpression ae3("A*-B");
    EXPECT_THROW(ae3.GetPostfix(), std::exception);
}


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

TEST(PostfixForm, cant_starts_with_operator) {
    ArithmeticExpression ae("*A");
    EXPECT_THROW(ae.GetPostfix(), std::exception);
}

TEST(PostfixForm, cant_ends_with_operator) {
    ArithmeticExpression ae("A+");
    EXPECT_THROW(ae.GetPostfix(), std::exception);
}

TEST(PostfixForm, cant_empty_expression) {
    ArithmeticExpression ae("");
    EXPECT_THROW(ae.GetPostfix(), std::exception);
}

TEST(PostfixForm, cant_invalid_parentheses) {
    ArithmeticExpression ae1("((A+B)");
    EXPECT_THROW(ae1.GetPostfix(), std::exception);

    ArithmeticExpression ae2("A+B)");
    EXPECT_THROW(ae2.GetPostfix(), std::exception);

    ArithmeticExpression ae3(")A+B(");
    EXPECT_THROW(ae3.GetPostfix(), std::exception);

    ArithmeticExpression ae4("A+()");
    EXPECT_THROW(ae4.GetPostfix(), std::exception);
}