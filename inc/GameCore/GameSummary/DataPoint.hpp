#pragma once

#include "Libraries.hpp"

#include "GameCore/GameSummary/InternedString.hpp"
#include "GameCore/Optional.hpp"

namespace GameCore::GameSummary {

class DataPoint {
public:
    GameCore::GameSummary::InternedString Id;
    int ObjectId;
    int ValueObjectId;
    GameCore::Optional<int> ValueNumeric;
    GameCore::GameSummary::InternedString ValueString;
    GameCore::GameSummary::InternedString ValueType;
    // XP2 declaration 0x2d355f0
    int AdjustValue(int v);
};

} // namespace GameCore::GameSummary
