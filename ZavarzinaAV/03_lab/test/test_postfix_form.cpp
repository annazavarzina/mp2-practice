#include "gtest/gtest.h"
#include "postfix_form.h"
#include <stdexcept>

TEST(PostfixForm, preserves_legacy_variable_expressions) {
    EXPECT_EQ(ArithmeticExpression("A+B").GetPostfix(), "AB+");
    EXPECT_EQ(ArithmeticExpression("A+B*C").GetPostfix(), "ABC*+");
    EXPECT_EQ(ArithmeticExpression("(A+B)*(C-D)").GetPostfix(), "AB+CD-*");
}

TEST(PostfixForm, converts_unary_minus) {
    EXPECT_EQ(ArithmeticExpression("-A").GetPostfix(), "A~");
    EXPECT_EQ(ArithmeticExpression("A*-B").GetPostfix(), "AB~*");
    EXPECT_EQ(ArithmeticExpression("-(A+B)").GetPostfix(), "AB+~");
    EXPECT_EQ(ArithmeticExpression("--A").GetPostfix(), "A~~");
}

TEST(PostfixForm, converts_numeric_expressions) {
    EXPECT_EQ(ArithmeticExpression("-5+3").GetPostfix(), "5 ~ 3 +");
    EXPECT_EQ(ArithmeticExpression("10+A*2.5").GetPostfix(), "10 A 2.5 * +");
}

TEST(PostfixForm, computes_numeric_expressions) {
    EXPECT_DOUBLE_EQ(ArithmeticExpression("-5+3").Compute({}), -2.0);
    EXPECT_DOUBLE_EQ(ArithmeticExpression("2.5*4").Compute({}), 10.0);
    EXPECT_DOUBLE_EQ(ArithmeticExpression("-5 + A * 2.5").Compute({{'A', 4.0}}), 5.0);
    EXPECT_DOUBLE_EQ(ArithmeticExpression("-(3+2)").Compute({}), -5.0);
    EXPECT_DOUBLE_EQ(ArithmeticExpression("--5").Compute({}), 5.0);
}

TEST(PostfixForm, computes_variable_expressions) {
    EXPECT_DOUBLE_EQ(ArithmeticExpression("A+B*C").Compute({{'A',2.0},{'B',3.0},{'C',4.0}}), 14.0);
    EXPECT_DOUBLE_EQ(ArithmeticExpression("A*-B").Compute({{'A',3.0},{'B',4.0}}), -12.0);
}

TEST(PostfixForm, rejects_invalid_expressions) {
    EXPECT_THROW(ArithmeticExpression("A++B").GetPostfix(), std::exception);
    EXPECT_THROW(ArithmeticExpression("*A").GetPostfix(), std::exception);
    EXPECT_THROW(ArithmeticExpression("A+").GetPostfix(), std::exception);
    EXPECT_THROW(ArithmeticExpression("A B").GetPostfix(), std::exception);
    EXPECT_THROW(ArithmeticExpression("(A+B").GetPostfix(), std::exception);
    EXPECT_THROW(ArithmeticExpression("A+B)").GetPostfix(), std::exception);
}

TEST(PostfixForm, rejects_division_by_zero_and_missing_variables) {
    EXPECT_THROW(ArithmeticExpression("A/B").Compute({{'A',5.0},{'B',0.0}}), std::exception);
    EXPECT_THROW(ArithmeticExpression("A+B").Compute({{'A',2.0}}), std::exception);
}
