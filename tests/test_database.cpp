#include <gtest/gtest.h>
#include "vecto_core/database.hpp"

TEST(SanityTest, BasicArithmetic) {
    EXPECT_EQ(1 + 1, 2);
}

TEST(SanityTest, DatabaseInstantiation) {
    EXPECT_NO_THROW({
        vecto_core::Database db;
    });
}