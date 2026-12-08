#include "book.h"
#include "bookSet.h"

#include <gtest/gtest.h>
#include <stdexcept>
#include <string>

BookSet make(std::initializer_list<Book> books) {
    BookSet s;
    for (const auto& b : books) s.add(b);
    return s;

}

TEST(BookSetTest, EmptySetZeroSize) {
    BookSet s;
    EXPECT_TRUE(s.empty());
    EXPECT_EQ(s.size(), 0u);
}

TEST(BookSetTest, AddNewReturnsTrue) {
    BookSet s;
    EXPECT_TRUE(s.add(Book("meow", 1997)));
    EXPECT_EQ(s.size(), 1u);
    EXPECT_FALSE(s.empty());
}

TEST(BookSetTest, AddDuplicateReturnsFalse) {
    BookSet s;
    s.add(Book("meow", 1997));
    EXPECT_FALSE(s.add(Book("meow", 1997)));
    EXPECT_EQ(s.size(), 1u);
}

TEST(BookSetTest, DifferentYearIsDifferentBook) {
    BookSet s;
    s.add(Book("meow", 1997));
    EXPECT_TRUE(s.add(Book("meow", 2001)));
    EXPECT_EQ(s.size(), 2u);
}

TEST(BookSetTest, AddConservesSorted) {
    BookSet s = make({Book("mrow", 2000), Book("meow", 2000), Book("meww", 2000)});
    ASSERT_EQ(s.size(), 3u);
    EXPECT_TRUE(s[0] == Book("meow", 2000));
    EXPECT_TRUE(s[1] == Book("meww", 2000));
    EXPECT_TRUE(s[2] == Book("mrow", 2000));
}

TEST(BookSetTest, ContainsAndParenthesisOpAgree) {
    BookSet s = make({Book("A", 2000), Book("B", 2000)});
    EXPECT_TRUE(s.contains(Book("A", 2000)));
    EXPECT_TRUE(s(Book("A", 2000)));
    EXPECT_FALSE(s.contains(Book("bleh", 2000)));
    EXPECT_FALSE(s(Book("bleh", 2000)));
}

TEST(BookSetTest, RemoveExistingBook) {
    BookSet s = make({Book("A", 2000), Book("BBB", 2000)});
    EXPECT_TRUE(s.remove(Book("A", 2000)));
    EXPECT_EQ(s.size(), 1u);
    EXPECT_FALSE(s.contains(Book("A", 2000)));
}

TEST(BookSetTest, RemoveMissingBookReturnsFalse) {
    BookSet s = make({Book("A", 2000)});
    EXPECT_FALSE(s.remove(Book("Z", 2022)));
    EXPECT_EQ(s.size(), 1u);
}

TEST(BookSetTest, RemoveKeepsSorted) {
    BookSet s = make({Book("A", 2000), Book("B", 2000), Book("C", 2000)});
    s.remove(Book("B", 2000));
    ASSERT_EQ(s.size(), 2u);
    EXPECT_TRUE(s[0] == Book("A", 2000));
    EXPECT_TRUE(s[1] == Book("C", 2000));
}

TEST(BookSetTest, ThrowsOutOfRange) {
    BookSet s = make({Book("A", 2000)});
    EXPECT_THROW(s[1], std::out_of_range);
}

TEST(BookSetTest, CopyIsIndependent) {
    BookSet a = make({Book("A", 2000)});
    BookSet b(a);
    b.add(Book("B", 2000));
    EXPECT_EQ(a.size(), 1u);
    EXPECT_EQ(b.size(), 2u);
}

TEST(BookSetTest, CopyIsDeep) {
    BookSet a = make({Book("A", 2000)});
    BookSet b;
    b = a;
    b.add(Book("B", 2000));
    EXPECT_EQ(a.size(), 1u);
    EXPECT_EQ(b.size(), 2u);
}

TEST(BookSetTest, MoveLeavesSourceEmpty) {
    BookSet a = make({Book("A", 2000), Book("B", 2000)});
    BookSet b(std::move(a));
    EXPECT_EQ(b.size(), 2u);
    EXPECT_EQ(a.size(), 0u);
    EXPECT_TRUE(a.empty());
}

TEST(BookSetTest, EqualAndNotEqual) {
    BookSet a = make({Book("A", 2000), Book("B", 2000)});
    BookSet b = make({Book("B", 2000), Book("A", 2000)});
    BookSet c = make({Book("A", 2000)});

    EXPECT_TRUE(a == b);
    EXPECT_FALSE(a != b);
    EXPECT_TRUE(a != c);
}

TEST(SetOpTest, UnionAllElements) {
    BookSet a = make({Book("A", 2000), Book("B", 2000)});
    BookSet b = make({Book("B", 2000), Book("C", 2000)});

    BookSet с = a | b;
    EXPECT_EQ(с.size(), 3u);
    EXPECT_TRUE(с.contains(Book("A", 2000)));
    EXPECT_TRUE(с.contains(Book("B", 2000)));
    EXPECT_TRUE(с.contains(Book("C", 2000)));

    EXPECT_EQ(a.size(), 2u);
    EXPECT_EQ(b.size(), 2u);
}

TEST(SetOpTest, IntersectionOnly) {
    BookSet a = make({Book("A", 2000), Book("B", 2000)});
    BookSet b = make({Book("B", 2000), Book("C", 2000)});

    BookSet с = a & b;
    EXPECT_EQ(с.size(), 1u);
    EXPECT_TRUE(с.contains(Book("B", 2000)));
    EXPECT_FALSE(с.contains(Book("A", 2000)));
}

TEST(SetOpTest, DifferenceRemovesOther) {
    BookSet a = make({Book("A", 2000), Book("B", 2000)});
    BookSet b = make({Book("B", 2000), Book("C", 2000)});

    BookSet с = a - b;
    EXPECT_EQ(с.size(), 1u);
    EXPECT_TRUE(с.contains(Book("A", 2000)));
    EXPECT_FALSE(с.contains(Book("B", 2000)));
}

TEST(BookSetTest, StressTest) {
    BookSet s;
    for (int i = 0; i < 1000; ++i) {
        const std::string title = "Meow" + std::to_string(i);
        ASSERT_TRUE(s.add(Book(title.c_str(), 2000)));
    }
    EXPECT_EQ(s.size(), 1000u);

    EXPECT_TRUE(s[0] == Book("Meow0", 2000));
    EXPECT_TRUE(s.contains(Book("Meow999", 2000)));
}
