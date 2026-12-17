#include "GameCore/Pathfinder/PathCache.hpp"

#include <iostream>
#include <stdexcept>
#include <utility>

namespace {

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

void result_node_lifetimes() {
    GameCore::Pathfinder::ResultNode a(512, 3, 0x15, 7, -4);
    GameCore::Pathfinder::ResultNode copied(a);
    check(copied.data1_q8 == 512 && copied.data2 == 3 && copied.flags == 0x15 &&
          copied.x == 7 && copied.y == -4,
          "ResultNode copy constructor preserves every field");

    GameCore::Pathfinder::ResultNode moved(std::move(copied));
    check(moved.data1_q8 == 512 && moved.data2 == 3 && moved.flags == 0x15 &&
          moved.x == 7 && moved.y == -4,
          "ResultNode move constructor preserves every field");

    GameCore::Pathfinder::ResultNode assigned;
    assigned = moved;
    check(assigned.data1_q8 == 512 && assigned.data2 == 3 && assigned.flags == 0x15 &&
          assigned.x == 7 && assigned.y == -4,
          "ResultNode copy assignment preserves every field");
}

void result_node_array_lifetimes() {
    GameCore::Pathfinder::ResultNodeArray empty;
    check(empty.path.empty() && empty.location == Simulation::PlotCoord{-9999, -9999},
          "default ResultNodeArray has empty path and invalid location");

    empty.path.emplace_back(256, 1, 0x3, 2, 5);
    empty.path.emplace_back(768, 2, 0x9, 4, 6);
    empty.location = {4, 6};

    GameCore::Pathfinder::ResultNodeArray copied(empty);
    check(copied.path.size() == 2 && copied.location == Simulation::PlotCoord{4, 6} &&
          copied.path[0].data1_q8 == 256 && copied.path[1].x == 4 && copied.path[1].y == 6,
          "ResultNodeArray copy constructor duplicates nodes independently");
    empty.path.clear();
    check(copied.path.size() == 2, "copied ResultNodeArray owns independent vector");

    GameCore::Pathfinder::ResultNodeArray target;
    target = std::move(copied);
    check(target.path.size() == 2 && target.location == Simulation::PlotCoord{4, 6} &&
          target.path[0].data2 == 1 && target.path[1].flags == 0x9,
          "ResultNodeArray move assignment transfers path storage");
}

} // namespace

int main() {
    try {
        result_node_lifetimes();
        result_node_array_lifetimes();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}

// XP2 test 0x2a539b0 ResultNode::toString

// XP2 test 0x2a53a30 ResultNodeArray::toString
