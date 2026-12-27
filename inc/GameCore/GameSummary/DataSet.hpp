#pragma once

#include "Libraries.hpp"

#include "GameCore/GameSummary/InternedString.hpp"

namespace GameCore::GameSummary {

struct DataSet {
    GameCore::GameSummary::InternedString Id;
    int ObjectId;
    GameCore::GameSummary::InternedString Type;
    std::deque<std::pair<int, int>, std::allocator<std::pair<int, int> > > Values;
    // XP2 declaration 0x2d35650
    bool GetValue(int x, int & y) const;
    // XP2 declaration 0x2d354d0
    void SetValue(int x, int y);
    // XP2 declaration 0x2d356f0
    int AdjustValue(int x, int y_delta);
};

} // namespace GameCore::GameSummary
