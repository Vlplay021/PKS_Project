#include <catch2/catch_test_macros.hpp>
#include "ConsoleVisualizer.h"
#include <vector>

TEST_CASE("ConsoleVisualizer methods do not throw", "[visualizer]") {
    ConsoleVisualizer vis;
    std::vector<int> data = {5, 2, 8, 1};

    REQUIRE_NOTHROW(vis.clear());
    REQUIRE_NOTHROW(vis.showHeader("Test"));
    REQUIRE_NOTHROW(vis.showMenu());
    REQUIRE_NOTHROW(vis.render(data, 0, 1, "message"));
    REQUIRE_NOTHROW(vis.pauseHint());
}

TEST_CASE("ConsoleVisualizer render with empty data", "[visualizer]") {
    ConsoleVisualizer vis;
    std::vector<int> empty;
    REQUIRE_NOTHROW(vis.render(empty, 0, 0, "empty"));
}