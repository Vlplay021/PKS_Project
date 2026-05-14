#include <catch2/catch_test_macros.hpp>
#include "App.h"

TEST_CASE("App size and speed manipulation", "[app]") {
    App app;
    // Исходные значения по умолчанию (15, 120)
    CHECK(app.getArraySize() == 15);
    CHECK(app.getSpeed() == 120);

    SECTION("change size via setter") {
        app.setArraySize(25);
        CHECK(app.getArraySize() == 25);
        CHECK(app.getData().size() == 25);
    }
    SECTION("size clamping") {
        app.setArraySize(3);   // меньше минимума (5)
        CHECK(app.getArraySize() == 5);
        app.setArraySize(100); // больше максимума (50)
        CHECK(app.getArraySize() == 50);
    }
    SECTION("speed clamping") {
        app.setSpeed(5);
        CHECK(app.getSpeed() == 10);
        app.setSpeed(2000);
        CHECK(app.getSpeed() == 1000);
    }
    SECTION("regenerateArray keeps size") {
        size_t sz = app.getArraySize();
        app.regenerateArray();
        CHECK(app.getData().size() == sz);
    }
}

TEST_CASE("App algorithm type", "[app]") {
    App app;
    app.setCurrentType(SortType::Quick);
    CHECK(app.getCurrentType() == SortType::Quick);
    app.setCurrentType(SortType::Merge);
    CHECK(app.getCurrentType() == SortType::Merge);
}

TEST_CASE("App setData", "[app]") {
    App app;
    std::vector<int> custom = {10, 20, 30, 40};
    app.setData(custom);
    CHECK(app.getArraySize() == 4);
    CHECK(app.getData() == custom);
}