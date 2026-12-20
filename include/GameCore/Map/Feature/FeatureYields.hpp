#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"
#include <EASTL/vector.h>

namespace GameCore::Map::Feature {

struct ExtraYield {
    GameCore::YieldTypes m_eYield;
    int m_iAmount;
};
static_assert(sizeof(ExtraYield) == 8);

class FeatureYields {
public:
    // XP2 declaration 0x2dd9890
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x2de1480
    ~FeatureYields();
    // XP2 declaration 0x2de18c0
    FeatureYields(GameCore::Map::Feature::FeatureYields &&);
    // XP2 declaration 0x2de1b30
    FeatureYields();
    // XP2 declaration 0x2de1c80
    GameCore::Map::Feature::FeatureYields & operator=(GameCore::Map::Feature::FeatureYields &&);
    int m_iPlotIndex;  // 0x0
    GameCore::Map::Feature::ExtraYieldList m_aExtraYields;  // 0x8
};

} // namespace GameCore::Map::Feature

namespace Serialization {
class IStream;
IStream& operator>>(IStream&, GameCore::Map::Feature::ExtraYield&);
IStream& operator>>(IStream&, GameCore::Map::Feature::FeatureYields&);
} // namespace Serialization
