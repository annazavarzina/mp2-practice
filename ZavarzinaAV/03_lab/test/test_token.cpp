#include "gtest/gtest.h"
#include "token.h"
#include <stdexcept>

TEST(Tokenizer, splits_variables_and_operators) {
    const auto tokens = Tokenizer::Tokenize("A+B*C");
    ASSERT_EQ(tokens.size(), 5u);
    EXPECT_EQ(tokens[0].kind, LexemeType::Variable);
    EXPECT_EQ(tokens[1].kind, LexemeType::BinaryOperator);
    EXPECT_EQ(tokens[2].kind, LexemeType::Variable);
}

TEST(Tokenizer, recognizes_integer_and_decimal_numbers) {
    const auto tokens = Tokenizer::Tokenize("10 + 2.5 * .25");
    ASSERT_EQ(tokens.size(), 5u);
    EXPECT_EQ(tokens[0].kind, LexemeType::Number);
    EXPECT_EQ(tokens[0].text, "10");
    EXPECT_EQ(tokens[2].text, "2.5");
    EXPECT_EQ(tokens[4].text, ".25");
}

TEST(Tokenizer, recognizes_unary_minus) {
    const auto tokens = Tokenizer::Tokenize("-A*-2");
    ASSERT_EQ(tokens.size(), 5u);
    EXPECT_EQ(tokens[0].kind, LexemeType::UnaryMinus);
    EXPECT_EQ(tokens[3].kind, LexemeType::UnaryMinus);
}

TEST(Tokenizer, supports_unary_minus_before_parentheses_and_repetition) {
    const auto tokens = Tokenizer::Tokenize("--(A+2)");
    ASSERT_EQ(tokens[0].kind, LexemeType::UnaryMinus);
    EXPECT_EQ(tokens[1].kind, LexemeType::UnaryMinus);
    EXPECT_EQ(tokens[2].kind, LexemeType::LeftParen);
}

TEST(Tokenizer, ignores_spaces) {
    EXPECT_EQ(Tokenizer::Tokenize(" A + (B) ").size(), 5u);
}

TEST(Tokenizer, rejects_invalid_expressions) {
    EXPECT_THROW(Tokenizer::Tokenize("A++B"), std::runtime_error);
    EXPECT_THROW(Tokenizer::Tokenize("*A"), std::runtime_error);
    EXPECT_THROW(Tokenizer::Tokenize("A+"), std::runtime_error);
    EXPECT_THROW(Tokenizer::Tokenize("(A+B"), std::runtime_error);
    EXPECT_THROW(Tokenizer::Tokenize("A B"), std::runtime_error);
    EXPECT_THROW(Tokenizer::Tokenize("1.2.3"), std::runtime_error);
    EXPECT_THROW(Tokenizer::Tokenize("2A"), std::runtime_error);
}
