#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Map/UnitContainer.hpp"

namespace xp2::GameCore::Cache::Map {

class UnitContainer : public GameCore::Map::UnitContainer {
public:
    // XP2 declaration 0x27c40e0
    UnitContainer();
    // XP2 declaration 0x27c43b0
    void Initialize(int iX, int iY, const GameCore::Map::ComponentIDFixedVector & kUnits, int iLayerIndex);
    // XP2 declaration 0x27c4430
    void Update(int iX, int iY, const GameCore::Map::ComponentIDFixedVector & kUnits, int iLayerIndex, bool bSyncCheck);
};

} // namespace xp2::GameCore::Cache::Map
