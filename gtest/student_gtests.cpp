// ------------------------- Your tests - student_gtests.cpp ----------------------------- //
// Your own GoogleTest suite for SetList. It is graded: the autograder runs it against a correct
// SetList and against several with one bug each. A test is worth something only when it passes
// on the correct SetList and fails on a broken one, so a test that always fails (or that tests
// nothing) earns nothing.
//
// Two examples are given. Add tests of your own for contains, for inserting a value twice, for
// what insert returns, for iterating, and for a SetList of something other than int.
// --------------------------------------------------------------------------------------- //

#include <gtest/gtest.h>

#include "set_list.hpp"

TEST(SetListTests, NewSetContainsNothing) {
    SetList<int> s;
    EXPECT_FALSE(s.contains(1));
}

TEST(SetListTests, InsertedValuesAreFound) {
    SetList<int> s;
    s.insert(4);
    EXPECT_TRUE(s.contains(4));
}


// ADD YOUR TESTS HERE:

static_assert(
    std::forward_iterator<SetList<int>::iterator>
);

TEST(SetListTests, EmptyList) {
    SetList<int> s;

    EXPECT_FALSE(s.contains(1));
    EXPECT_FALSE(s.contains(0));
    EXPECT_TRUE(s.begin() == s.end());
}

TEST(SetListTests, InsertOneElement) {
    SetList<int> s;

    s.insert(10);

    EXPECT_TRUE(s.contains(10));
    EXPECT_FALSE(s.contains(20));
}

TEST(SetListTests, InsertMultipleElements) {
    SetList<int> s;

    s.insert(10);
    s.insert(20);
    s.insert(30);

    EXPECT_TRUE(s.contains(10));
    EXPECT_TRUE(s.contains(20));
    EXPECT_TRUE(s.contains(30));
    EXPECT_FALSE(s.contains(40));
}

TEST(SetListTests, DuplicateInsertion) {
    SetList<int> s;

    s.insert(10);
    s.insert(10);
    s.insert(10);

    int count = 0;

    for (auto it = s.begin(); it != s.end(); ++it) {
        ++count;
    }

    EXPECT_EQ(count, 1);
}

TEST(SetListTests, InsertAtFront) {
    SetList<int> s;

    s.insert(10);
    s.insert(20);
    s.insert(30);

    auto it = s.begin();

    ASSERT_NE(it, s.end());
    EXPECT_EQ(*it, 30);

    ++it;
    ASSERT_NE(it, s.end());
    EXPECT_EQ(*it, 20);

    ++it;
    ASSERT_NE(it, s.end());
    EXPECT_EQ(*it, 10);

    ++it;
    EXPECT_EQ(it, s.end());
}

TEST(SetListTests, InsertReturnsIterator) {
    SetList<int> s;

    auto it = s.insert(10);

    ASSERT_NE(it, s.end());
    EXPECT_EQ(it, s.begin());
    EXPECT_EQ(*it, 10);

    auto it2 = s.insert(20);

    ASSERT_NE(it2, s.end());
    EXPECT_EQ(it2, s.begin());
    EXPECT_EQ(*it2, 20);
}

TEST(SetListTests, PreIncrement) {
    SetList<int> s;

    s.insert(10);
    s.insert(20);

    auto it = s.begin();
    auto result = ++it;

    ASSERT_NE(it, s.end());
    ASSERT_NE(result, s.end());

    EXPECT_EQ(*it, 10);
    EXPECT_EQ(*result, 10);
    EXPECT_EQ(it, result);
}

TEST(SetListTests, PostIncrement) {
    SetList<int> s;

    s.insert(10);
    s.insert(20);

    auto it = s.begin();
    auto old = it++;

    ASSERT_NE(old, s.end());
    ASSERT_NE(it, s.end());

    EXPECT_EQ(*old, 20);
    EXPECT_EQ(*it, 10);
}

TEST(SetListTests, IteratorEquality) {
    SetList<int> s;

    s.insert(10);
    s.insert(20);

    auto it1 = s.begin();
    auto it2 = s.begin();

    EXPECT_EQ(it1, it2);

    ++it1;

    EXPECT_NE(it1, it2);

    ++it2;

    EXPECT_EQ(it1, it2);
}

TEST(SetListTests, ArrowOperator) {
    SetList<std::string> s;

    s.insert("hello");

    auto it = s.begin();

    ASSERT_NE(it, s.end());
    EXPECT_EQ(it->length(), 5);
    EXPECT_EQ(it->at(0), 'h');
}

TEST(SetListTests, RangeConstructor) {
    std::vector<int> values{1, 2, 3, 4, 5};

    SetList<int> s{values};

    for (int value : values) {
        EXPECT_TRUE(s.contains(value));
    }

    EXPECT_FALSE(s.contains(6));
}

TEST(SetListTests, RangeConstructorDuplicates) {
    std::vector<int> values{1, 1, 2, 2, 3, 3};

    SetList<int> s{values};

    int count = 0;

    for (auto it = s.begin(); it != s.end(); ++it) {
        ++count;
    }

    EXPECT_EQ(count, 3);
    EXPECT_TRUE(s.contains(1));
    EXPECT_TRUE(s.contains(2));
    EXPECT_TRUE(s.contains(3));
}
