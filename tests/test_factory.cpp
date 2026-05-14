#include <catch2/catch_test_macros.hpp>
#include "SortAlgorithmFactory.h"

TEST_CASE("SortAlgorithmFactory create", "[factory]") {
    SECTION("Bubble") {
        auto alg = SortAlgorithmFactory::create(SortType::Bubble);
        REQUIRE(alg != nullptr);
        CHECK(alg->name() == "Bubble Sort");
    }
    SECTION("Quick") {
        auto alg = SortAlgorithmFactory::create(SortType::Quick);
        REQUIRE(alg != nullptr);
        CHECK(alg->name() == "Quick Sort");
    }
    SECTION("Insertion") {
        auto alg = SortAlgorithmFactory::create(SortType::Insertion);
        REQUIRE(alg != nullptr);
        CHECK(alg->name() == "Insertion Sort");
    }
    SECTION("Selection") {
        auto alg = SortAlgorithmFactory::create(SortType::Selection);
        REQUIRE(alg != nullptr);
        CHECK(alg->name() == "Selection Sort");
    }
    SECTION("Merge") {
        auto alg = SortAlgorithmFactory::create(SortType::Merge);
        REQUIRE(alg != nullptr);
        CHECK(alg->name() == "Merge Sort");
    }
}

TEST_CASE("SortAlgorithmFactory nameOf", "[factory]") {
    CHECK(SortAlgorithmFactory::nameOf(SortType::Bubble) == "Bubble Sort");
    CHECK(SortAlgorithmFactory::nameOf(SortType::Quick) == "Quick Sort");
    CHECK(SortAlgorithmFactory::nameOf(SortType::Insertion) == "Insertion Sort");
    CHECK(SortAlgorithmFactory::nameOf(SortType::Selection) == "Selection Sort");
    CHECK(SortAlgorithmFactory::nameOf(SortType::Merge) == "Merge Sort");
}