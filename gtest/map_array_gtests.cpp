#include <gtest/gtest.h>

#include <string>

#include "map_array.hpp"

using namespace std;
static_assert(std::ranges::random_access_range<MapArray<int, double>>);

TEST(MapArrayTests, Subscript) {
    MapArray<string, int> map;

    EXPECT_EQ(map["foo"], 0);
    map["foo"] = 3;
    EXPECT_EQ(map["foo"], 3);
    map["foo"] = 5;
    EXPECT_EQ(map["foo"], 5);

    MapArray<int, double> map2;
    map2[3] = 2.0;
    EXPECT_EQ(map2[3], 2.0);
    map2[3] += 1.0;
    EXPECT_EQ(map2[3], 3.0);
}

TEST(MapArrayTests, SubscriptIterators) {
    MapArray<string, int> map;

    EXPECT_EQ(map.begin(), map.end());

    map["foo"] = 10;

    EXPECT_LT(map.begin(), map.end());
    EXPECT_EQ(map.end() - map.begin(), 1);

    map["bar"] = 5;
    map["aaa"] = 1;
    map["zzz"] = 20;

    EXPECT_EQ(map.begin()->second, 1);
    EXPECT_EQ(map.end() - map.begin(),  4);
    EXPECT_EQ(map.begin()[2].second, 10);
    EXPECT_EQ((map.begin() + 1)->second, 5);
}

TEST(MapArrayTests, Iteration) {
    MapArray<string, int> map;

    map["z"] = 5;
    map["a"] = 1;
    map["b"] = 4;
    map["aa"] = 2;
    map["aaa"] = 3;

    int i = 1;

    for (const auto& [key, value] : map) {
        EXPECT_EQ(value, i++);
    }
}

TEST(MapArrayTests, EmptyContainer) {
    MapArray<int, int> m;

    EXPECT_EQ(m.begin(), m.end());
}

TEST(MapArrayTests, DefaultValue) {
    MapArray<std::string, int> m;

    EXPECT_EQ(m["apple"], 0);
}

TEST(MapArrayTests, ExistingKey) {
    MapArray<std::string, int> m;

    m["apple"] = 10;
    m["apple"] += 5;

    EXPECT_EQ(m["apple"], 15);
    EXPECT_EQ(m.end() - m.begin(), 1);
}

TEST(MapArrayTests, SortedInsertion) {
    MapArray<std::string, int> m;

    m["zebra"] = 1;
    m["apple"] = 2;
    m["cat"] = 3;
    m["banana"] = 4;

    auto it = m.begin();

    EXPECT_EQ(it[0].first, "apple");
    EXPECT_EQ(it[1].first, "banana");
    EXPECT_EQ(it[2].first, "cat");
    EXPECT_EQ(it[3].first, "zebra");
}

TEST(MapArrayTests, WordCounting) {
    MapArray<std::string, int> m;

    ++m["apple"];
    ++m["banana"];
    ++m["apple"];

    EXPECT_EQ(m["apple"], 2);
    EXPECT_EQ(m["banana"], 1);
    EXPECT_EQ(m.end() - m.begin(), 2);
}
