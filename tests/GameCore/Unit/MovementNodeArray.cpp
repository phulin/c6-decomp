#include "GameCore/Unit/MovementNodeArray.hpp"
#include "GameCore/Cache/Unit/MovementNodeArray.hpp"
#include "GameCore/Congress/Manager.hpp"

#include <stdexcept>
#include <utility>

namespace {
void check(bool condition) {
    if (!condition) throw std::runtime_error("unexpected movement node or emergency member");
}

template<class Array>
void destinations() {
    Array path;
    check(path.empty() && !path.GetTurnDest(1));
    for (int turn : {4, 3, 3, 1, 1, -1}) {
        path.emplace_back().Copy({17, turn, 9, -2, 12});
        if (path.size() == 1) check(path.GetTurnDest(4) == &path.front());
    }
    check(path.GetTurnDest(4) == &path.front());
    check(path.GetTurnDest(3) == &path[1]);
    check(path.GetTurnDest(1) == &path[3]);
    check(path.GetTurnDest(-1) == &path.back());
    check(!path.GetTurnDest(2) && !path.GetTurnDest(0));
    // A lower turn immediately before a match disqualifies that match.
    path.back().Copy({17, 3, 9, -2, 12});
    check(path.GetTurnDest(3) == &path[1]);
    path[4].Copy({17, 4, 9, -2, 12});
    check(path.GetTurnDest(3) == &path.back());
}

void cachedNode() {
    GameCore::Cache::Unit::MovementNode node;
    check(node.x == -1 && node.y == -1 && !node.data1_q8 && !node.data2 && !node.flags);
    check(node.PortalSource() == -1 && node.PortalDestination() == -1);
    node.Copy({-41, 3, 17, -5, 16});
    GameCore::Cache::Unit::MovementNode copy(std::move(node));
    check(copy.data1_q8 == -41 && copy.data2 == 3 && copy.flags == 17);
    check(copy.x == -5 && copy.y == 16);
    check(copy.PortalSource() == -1 && copy.PortalDestination() == -1);
}

void emergencyMembers() {
    GameCore::Emergency::Instance event;
    check(event.begin() == event.End());
    event.members = {7, 0, 4};
    check(event.begin() == event.members.cbegin() && event.End() == event.members.cend());
    check(event.End() - event.begin() == 3 && event.begin()[1] == 0);
}
} // namespace

int main() {
    destinations<GameCore::Unit::MovementNodeArray>();
    destinations<GameCore::Cache::Unit::MovementNodeArray>();
    cachedNode();
    emergencyMembers();
}
