#include <gtest/gtest.h>
#include "ballistics.hpp"

TEST(BallisticsTest, CalcPhiBasic) {
    double phi = 0, a = 0, b = 0, c = 0, p = 0, q = 0;
    CalcPhi(9.81f, 0.07f, 0.35f, 0.0f, 10.0f, 100.0f, phi, a, b, c, p, q);
    
    EXPECT_GT(a, 0);
    EXPECT_LT(b, 0);
    EXPECT_GT(c, 0);
}

TEST(BallisticsTest, CalcFlightTimeBasic) {
    double t = 0;
    CalcFlightTime(0.240345, -3.60517, 1.79594, -75, t);
    
    EXPECT_GT(t, 0);
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}