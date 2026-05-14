#include "App.h"
#include <cstring>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

void printUsage(const char* prog) {
    std::cout << "Usage: " << prog << " [options]\n"
              << "Options:\n"
              << "  --algorithm <name>   Bubble, Quick, Insertion, Selection, Merge\n"
              << "  --size <N>           Array size (5-50)\n"
              << "  --speed <ms>         Delay in ms (10-1000)\n"
              << "  --array <list>       Comma-separated list, e.g. \"5,2,8,1\"\n"
              << "  --help               Show this help\n"
              << "If no arguments, runs interactive mode.\n";
}

int main(int argc, char* argv[]) {
    if (argc == 1) {
        App app;
        app.run();
        return 0;
    }

    std::string algorithm;
    int size = 15;
    int speed = 120;
    std::vector<int> customArray;
    bool help = false;

    for (int i = 1; i < argc; ++i) {
        if (strcmp(argv[i], "--help") == 0) {
            help = true;
            break;
        } else if (strcmp(argv[i], "--algorithm") == 0 && i + 1 < argc) {
            algorithm = argv[++i];
        } else if (strcmp(argv[i], "--size") == 0 && i + 1 < argc) {
            size = std::stoi(argv[++i]);
        } else if (strcmp(argv[i], "--speed") == 0 && i + 1 < argc) {
            speed = std::stoi(argv[++i]);
        } else if (strcmp(argv[i], "--array") == 0 && i + 1 < argc) {
            std::string list = argv[++i];
            std::stringstream ss(list);
            std::string item;
            while (std::getline(ss, item, ',')) {
                customArray.push_back(std::stoi(item));
            }
        } else {
            std::cerr << "Unknown argument: " << argv[i] << "\n";
            printUsage(argv[0]);
            return 1;
        }
    }

    if (help) {
        printUsage(argv[0]);
        return 0;
    }

    App app;
    if (!customArray.empty()) {
        app.setData(customArray);
        size = static_cast<int>(customArray.size());
    }
    app.setArraySize(size);
    app.setSpeed(speed);
    if (!algorithm.empty()) {
        SortType type = SortType::Bubble;
        if (algorithm == "Bubble") type = SortType::Bubble;
        else if (algorithm == "Quick") type = SortType::Quick;
        else if (algorithm == "Insertion") type = SortType::Insertion;
        else if (algorithm == "Selection") type = SortType::Selection;
        else if (algorithm == "Merge") type = SortType::Merge;
        else {
            std::cerr << "Unknown algorithm: " << algorithm << "\n";
            return 1;
        }
        app.setCurrentType(type);
    }
    app.runNonInteractive();
    return 0;
}