#include <gtest/gtest.h>
#include <cmath>
#include <limits>
#include "zrodlo.hpp"
#include "blad_obwodu.hpp"

TEST(Zrodlo, ZwracaPodaneNapiecie) {
    Zrodlo z(12.0);
    EXPECT_DOUBLE_EQ(z.napiecie(), 12.0);
}

TEST(Zrodlo, ZeroToBlad) {
    EXPECT_THROW(Zrodlo(0.0), BladObwodu);
}

TEST(Zrodlo, UjemneToBlad) {
    EXPECT_THROW(Zrodlo(-5.0), BladObwodu);
}

TEST(Zrodlo, NieskonczonoscToBlad) {
    EXPECT_THROW(Zrodlo(std::numeric_limits<double>::infinity()), BladObwodu);
}

TEST(Zrodlo, NaNToBlad) {
    EXPECT_THROW(Zrodlo(std::nan("")), BladObwodu);
}