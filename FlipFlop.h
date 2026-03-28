#pragma once
#include <string>
#include <utility>

struct FlipFlop {
    std::string id;
    int x;
    int y;
    
    FlipFlop() : id(""), x(0), y(0) {}
    FlipFlop(std::string id, int x, int y) : id(std::move(id)), x(x), y(y) {}
};
