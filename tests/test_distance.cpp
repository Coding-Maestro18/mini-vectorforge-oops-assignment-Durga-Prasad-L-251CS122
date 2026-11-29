#include <gtest/gtest.h>
#include "vectorforge/distance.hpp"

TEST(Distance, L2MatchesHandCalculation) {
    auto d = choose_dis("l2");
    EXPECT_NEAR(d->getDistance({1, 2, 3}, {4, 5, 6}), 5.19615, 1e-4);
}

TEST(Distance, CosineMatchesHandCalculation) {
    auto d = choose_dis("cosine");
    EXPECT_NEAR(d->getDistance({1, 2, 3}, {4, 5, 6}), 0.0254, 1e-4);
}

TEST(Distance, DotMatchesHandCalculation) {
    auto d = choose_dis("dot");
    EXPECT_NEAR(d->getDistance({1, 2, 3}, {4, 5, 6}), -32.0, 1e-6);
}

TEST(Distance, MismatchedSizesThrow) {
    for (const std::string name : {"l2", "cosine", "dot"}) {
        auto d = choose_dis(name);
        EXPECT_THROW(d->getDistance({1, 2}, {1, 2, 3}), std::invalid_argument);
    }
}

TEST(Distance, EmptyVectorsThrow) {
    for (const std::string name : {"l2", "cosine", "dot"}) {
        auto d = choose_dis(name);
        EXPECT_THROW(d->getDistance({}, {1, 2, 3}), std::invalid_argument);
    }
}

TEST(Distance, CosineZeroVectorThrows) {
    auto d = choose_dis("cosine");
    EXPECT_THROW(d->getDistance({1, 2, 3}, {0, 0, 0}), std::invalid_argument);
}

TEST(Distance, UnknownMetricThrows) {
    EXPECT_THROW(choose_dis("banana"), std::invalid_argument);
}

TEST(Distance, IdenticalVectorsAreZero) {
    for (const std::string name : {"l2", "cosine"}) {
        auto d = choose_dis(name);
        EXPECT_NEAR(d->getDistance({1, 2, 3}, {1, 2, 3}), 0.0, 1e-4);
    }
}
