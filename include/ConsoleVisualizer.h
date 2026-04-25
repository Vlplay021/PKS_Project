#pragma once

#include <cstddef>
#include <string>
#include <vector>

class ConsoleVisualizer {
public:
    void clear() const;
    void showHeader(const std::string& title) const;
    void showMenu() const;
    void render(const std::vector<int>& data,
                std::size_t highlightA,
                std::size_t highlightB,
                const std::string& message) const;
    void pauseHint() const;
};
