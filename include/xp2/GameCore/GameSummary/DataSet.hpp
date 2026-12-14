#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::GameSummary {

class DataSet {
public:
    // XP2 declaration 0x2a266a0
    ~DataSet();
    // XP2 declaration 0x2a2ad80
    DataSet(const GameCore::GameSummary::DataSet &);
    // XP2 declaration 0x2d354d0
    void SetValue(int x, int y);
    // XP2 declaration 0x2d35650
    bool GetValue(int x, int & y) const;
    // XP2 declaration 0x2d356f0
    int AdjustValue(int x, int y_delta);
    // XP2 declaration 0x2d373d0
    DataSet();
    // XP2 declaration 0x2d38c40
    GameCore::GameSummary::DataSet & operator=(GameCore::GameSummary::DataSet &&);
private:
    xp2::Type<"GameCore::GameSummary::InternedString"> Id;  // 0x0
    int ObjectId;  // 0x8
    xp2::Type<"GameCore::GameSummary::InternedString"> Type;  // 0x10
    xp2::Type<"std::__1::deque<std::__1::pair<int, int>, std::__1::allocator<std::__1::pair<int, int> > >"> Values;  // 0x18
};

} // namespace xp2::GameCore::GameSummary
