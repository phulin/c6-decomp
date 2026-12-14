#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::GameSummary {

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
private:
    xp2::Type<"GameCore::GameSummary::InternedString"> Id;  // 0x0
    int ObjectId;  // 0x8
    int ValueObjectId;  // 0xc
    xp2::Type<"GameCore::Optional<int>"> ValueNumeric;  // 0x10
    xp2::Type<"GameCore::GameSummary::InternedString"> ValueString;  // 0x18
    xp2::Type<"GameCore::GameSummary::InternedString"> ValueType;  // 0x20
};

} // namespace xp2::GameCore::GameSummary
