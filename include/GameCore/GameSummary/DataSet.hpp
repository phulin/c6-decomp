#pragma once

#include "GameCore/GameSummary/InternedString.hpp"
#include "XP2/Types.hpp"

#include <deque>
#include <utility>

namespace GameCore::GameSummary {

class DataSet {
public:
    ~DataSet();
    DataSet(const GameCore::GameSummary::DataSet &);
    void SetValue(int x, int y);
    bool GetValue(int x, int & y) const;
    int AdjustValue(int x, int y_delta);
    DataSet();
    GameCore::GameSummary::DataSet & operator=(GameCore::GameSummary::DataSet &&);

    InternedString Id;  // 0x0
    int ObjectId;  // 0x8
    InternedString Type;  // 0x10
    std::deque<std::pair<int, int>> Values;  // 0x18
};

} // namespace GameCore::GameSummary
