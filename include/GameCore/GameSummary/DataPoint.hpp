#pragma once

#include "GameCore/GameSummary/InternedString.hpp"
#include "GameCore/Optional.hpp"
#include "XP2/Types.hpp"

namespace GameCore::GameSummary {

class DataPoint {
public:
    DataPoint(const GameCore::GameSummary::DataPoint &);
    int AdjustValue(int v);
    DataPoint();
    GameCore::GameSummary::DataPoint & operator=(GameCore::GameSummary::DataPoint &&);

    InternedString Id;  // 0x0
    int ObjectId;  // 0x8
    int ValueObjectId;  // 0xc
    Optional<int> ValueNumeric;  // 0x10
    InternedString ValueString;  // 0x18
    InternedString ValueType;  // 0x20
};

} // namespace GameCore::GameSummary
