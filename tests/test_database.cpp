#include <gtest/gtest.h>
#include <stdexcept>
#include <vector>
#include "vecto_core/database.hpp"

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