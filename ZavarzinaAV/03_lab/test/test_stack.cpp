#include "gtest.h"
#include "Stack.h"

TEST(Stack, can_create_stack_with_positive_length)
{
    ASSERT_NO_THROW(Stack<int> s(5));
}

TEST(Stack, cant_create_stack_with_too_large_length)
{
    ASSERT_ANY_THROW(Stack<int> s(1000005));
}

TEST(Stack, cant_create_stack_with_zero_length)
{
    ASSERT_ANY_THROW(Stack<int> s(0));
}

TEST(Stack, throws_when_create_stack_with_negative_length)
{
    ASSERT_ANY_THROW(Stack<int> s(-5));
}

TEST(Stack, can_create_copied_stack)
{
    Stack<int> s(5);
    ASSERT_NO_THROW(Stack<int> s1(s));
}

TEST(Stack, copied_stack_is_equal_to_source_one)
{
    Stack<int> s(5);

    for (size_t i = 0; i < 5; i++)
        s.push(i);

    Stack<int> s1(s);

    ASSERT_TRUE(s == s1);
}

TEST(Stack, copied_stack_has_its_own_memory)
{
    Stack<int> s(5);
    s.push(10);

    Stack<int> s1(s);
    s1.pop();

    EXPECT_EQ(s.top(), 10);
}

TEST(Stack, can_assign_stack)
{
    Stack<int> s(5);
    s.push(10);
    s.push(20);

    Stack<int> s1(2);
    s1 = s;

    EXPECT_EQ(s1.top(), 20);
}

TEST(Stack, can_assign_stack_to_itself)
{
    Stack<int> s(5);
    s.push(10);
    s.push(20);

    ASSERT_NO_THROW(s = s);

}

TEST(Stack, can_push_element)
{
    Stack<int> s(5);

    ASSERT_NO_THROW(s.push(10));
}

TEST(Stack, cant_push_element_when_stack_is_full)
{
    Stack<int> s(2);

    s.push(1);
    s.push(2);

    ASSERT_ANY_THROW(s.push(3));
}

TEST(Stack, can_pop_element)
{
    Stack<int> s(5);
    s.push(10);

    ASSERT_NO_THROW(s.pop());
}

TEST(Stack, cant_pop_element_when_stack_is_empty)
{
    Stack<int> s(5);

    ASSERT_ANY_THROW(s.pop());
}

TEST(Stack, top_element_changes_after_pop)
{
    Stack<int> s(5);
    s.push(10);
    s.push(20);

    s.pop();

    EXPECT_EQ(s.top(), 10);
}

TEST(Stack, can_get_top_element)
{
    Stack<int> s(5);
    s.push(10);

    EXPECT_EQ(s.top(), 10);
}

TEST(Stack, cant_get_top_element_when_stack_is_empty)
{
    Stack<int> s(5);

    ASSERT_ANY_THROW(s.top());
}

TEST(Stack, can_clear_stack)
{
    Stack<int> s(5);
    s.push(10);
    s.push(20);

    s.clear();

    EXPECT_TRUE(s.is_empty());
}

TEST(Stack, can_push_element_after_clear)
{
    Stack<int> s(5);
    s.push(10);
    s.clear();

    ASSERT_NO_THROW(s.push(20));
    EXPECT_EQ(s.top(), 20);
}