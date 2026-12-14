#pragma once

#include "GameCore/GameSummary/InternedString.hpp"
#include "GameCore/Optional.hpp"
#include "xp2/types.hpp"

namespace GameCore::GameSummary {

class DataPoint {
public:
    // XP2 declaration 0x2a29eb0
    DataPoint(const GameCore::GameSummary::DataPoint &);
    // XP2 declaration 0x2d355f0
    int AdjustValue(int v);
    // XP2 declaration 0x2d37320
    DataPoint();
    // XP2 declaration 0x2d38830
    GameCore::GameSummary::DataPoint & operator=(GameCore::GameSummary::DataPoint &&);

    InternedString Id;  // 0x0
    int ObjectId;  // 0x8
    int ValueObjectId;  // 0xc
    Optional<int> ValueNumeric;  // 0x10
    InternedString ValueString;  // 0x18
    InternedString ValueType;  // 0x20
};

} // namespace GameCore::GameSummary
