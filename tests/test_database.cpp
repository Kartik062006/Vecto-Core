#include <gtest/gtest.h>
#include <stdexcept>
#include <vector>
#include "vecto_core/database.hpp"
using namespace std;

TEST(DatabaseTest, InstantiationStartsEmpty) {
    vecto_core::Database db(3);
    EXPECT_EQ(db.size(), 0);
}

TEST(DatabaseTest, ValidInsertIncreasesSize) {
    vecto_core::Database db(3);
    db.insert(1, {1.0f, 2.0f, 3.0f});
    db.insert(2, {4.0f, 5.0f, 6.0f});

    EXPECT_EQ(db.size(), 2);
}

TEST(DatabaseTest, InsertDimensionMismatchThrows) {
    vecto_core::Database db(3);

    EXPECT_THROW(db.insert(1, {1.0f, 2.0f}), std::invalid_argument);
    EXPECT_THROW(db.insert(2, {1.0f, 2.0f, 3.0f, 4.0f}), std::invalid_argument);
    EXPECT_EQ(db.size(), 0);
}

TEST(DistanceTest, L2DistanceSquaredKnownValues) {
    std::vector<float> a = {0.0f, 0.0f};
    std::vector<float> b = {3.0f, 4.0f};

    float dist = vecto_core::Database::l2_distance_squared(a, b);
    EXPECT_FLOAT_EQ(dist, 25.0f);
}

TEST(DistanceTest, L2DistanceSquaredIdenticalVectors) {
    std::vector<float> a = {1.5f, -2.5f};
    std::vector<float> b = {1.5f, -2.5f};

    float dist = vecto_core::Database::l2_distance_squared(a, b);
    EXPECT_FLOAT_EQ(dist, 0.0f);
}

TEST(DistanceTest, L2DistanceSquaredSizeMismatchThrows) {
    std::vector<float> a = {1.0f, 2.0f};
    std::vector<float> b = {1.0f, 2.0f, 3.0f};

    EXPECT_THROW(vecto_core::Database::l2_distance_squared(a, b), std::invalid_argument);
}

TEST(DistanceTest, DistanceTest_KnnMismatch_Test){
    vecto_core::Database db(3);
    db.insert(101, {1.0f, 2.0f, 3.0f});
    db.insert(102, {1.2f, 1.9f, 3.1f});
    db.insert(103, {5.0f, 5.0f, 5.0f});
    db.insert(104, {1.5f, 2.2f, 2.8f});
    db.insert(105, {8.0f, 8.5f, 9.0f});
    db.insert(106, {0.8f, 2.1f, 3.2f});
    db.insert(107, {4.8f, 5.2f, 4.9f});
    db.insert(108, {1.1f, 2.0f, 2.9f});
    db.insert(109, {9.0f, 1.0f, 2.0f});
    db.insert(110, {2.0f, 2.5f, 3.5f});
    db.insert(111, {1.3f, 1.8f, 3.0f});
    db.insert(112, {6.0f, 6.1f, 5.9f});
    vector<float> r = {1.12f, 2.04f, 3.03f};
    vector<vecto_core::SearchResult> s = db.search(r,5);
    ASSERT_EQ(s.size(), 5);
    EXPECT_EQ(s[0].id, 101);
    EXPECT_EQ(s[1].id, 108);
    EXPECT_EQ(s[2].id, 102);
    EXPECT_EQ(s[3].id, 111);
    EXPECT_EQ(s[4].id, 106);
}