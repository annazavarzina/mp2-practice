#include <gtest/gtest.h>
#include "token.h"
#include <string>
#include <vector>

using namespace std;


TEST(Tokenizer, variables_and_operators)
{
    vector<Token> tokens = Tokenizer::Tokenize("A+B*C");

    ASSERT_EQ(tokens.size(), 5);

    EXPECT_EQ(tokens[0].kind, LexemeType::Variable);
    EXPECT_EQ(tokens[0].text, "A");

    EXPECT_EQ(tokens[1].kind, LexemeType::BinaryOperator);
    EXPECT_EQ(tokens[1].text, "+");

    EXPECT_EQ(tokens[2].kind, LexemeType::Variable);
    EXPECT_EQ(tokens[2].text, "B");

    EXPECT_EQ(tokens[3].kind, LexemeType::BinaryOperator);
    EXPECT_EQ(tokens[3].text, "*");

    EXPECT_EQ(tokens[4].kind, LexemeType::Variable);
    EXPECT_EQ(tokens[4].text, "C");
}

TEST(Tokenizer, integer_number)
{
    vector<Token> tokens = Tokenizer::Tokenize("25+A");

    ASSERT_EQ(tokens.size(), 3);

    EXPECT_EQ(tokens[0].kind, LexemeType::Number);
    EXPECT_EQ(tokens[0].text, "25");
}

TEST(Tokenizer, decimal_number)
{
    vector<Token> tokens = Tokenizer::Tokenize("2.5+A");

    ASSERT_EQ(tokens.size(), 3);

    EXPECT_EQ(tokens[0].kind, LexemeType::Number);
    EXPECT_EQ(tokens[0].text, "2.5");
}

TEST(Tokenizer, unary_minus)
{
    vector<Token> tokens = Tokenizer::Tokenize("-A+B");

    ASSERT_EQ(tokens.size(), 4);

    EXPECT_EQ(tokens[0].kind, LexemeType::UnaryMinus);
    EXPECT_EQ(tokens[0].text, "~");

    EXPECT_EQ(tokens[1].kind, LexemeType::Variable);
    EXPECT_EQ(tokens[1].text, "A");
}

TEST(Tokenizer, expression_with_brackets)
{
    vector<Token> tokens = Tokenizer::Tokenize("(A+B)");

    ASSERT_EQ(tokens.size(), 5);

    EXPECT_EQ(tokens[0].kind, LexemeType::LeftParen);
    EXPECT_EQ(tokens[4].kind, LexemeType::RightParen);
}

TEST(Tokenizer, expression_with_spaces)
{
    vector<Token> tokens = Tokenizer::Tokenize("A + B");

    ASSERT_EQ(tokens.size(), 3);

    EXPECT_EQ(tokens[0].text, "A");
    EXPECT_EQ(tokens[1].text, "+");
    EXPECT_EQ(tokens[2].text, "B");
}



TEST(Tokenizer, empty_expression)
{
    EXPECT_ANY_THROW(Tokenizer::Tokenize(""));
}

TEST(Tokenizer, two_operators_in_row)
{
    EXPECT_ANY_THROW(Tokenizer::Tokenize("A++B"));
}

TEST(Tokenizer, three_operators_in_row)
{
    EXPECT_ANY_THROW(Tokenizer::Tokenize("A+++B"));
}

TEST(Tokenizer, expression_starts_with_binary_operator)
{
    EXPECT_ANY_THROW(Tokenizer::Tokenize("*A"));
}

TEST(Tokenizer, expression_ends_with_operator)
{
    EXPECT_ANY_THROW(Tokenizer::Tokenize("A+"));
}

TEST(Tokenizer, unmatched_left_bracket)
{
    EXPECT_ANY_THROW(Tokenizer::Tokenize("(A+B"));
}

TEST(Tokenizer, unmatched_right_bracket)
{
    EXPECT_ANY_THROW(Tokenizer::Tokenize("A+B)"));
}

TEST(Tokenizer, missing_operator_between_variables)
{
    EXPECT_ANY_THROW(Tokenizer::Tokenize("AB"));
}