#include "gtest.h"
#include "Stack.h"

TEST(Stack, can_create_stack_with_positive_length)
{
    ASSERT_NO_THROW(Stack<int> s(5));
}

TEST(Stack, can_create_copied_stack)
{
    Stack<int> s(5);
    s.push(10);

    ASSERT_NO_THROW(Stack<int> s1(s));
}

TEST(Stack, copied_stack_has_its_own_memory)
{
    Stack<int> s(5);
    s.push(10);

    Stack<int> s1(s);
    s1.pop();

    EXPECT_EQ(s.top(), 10);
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