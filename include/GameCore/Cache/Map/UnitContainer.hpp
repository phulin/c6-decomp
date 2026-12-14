#pragma once

#include "xp2/types.hpp"
#include "c6/initialization/starting_grants.hpp"

namespace GameCore::Cache::Map {

// Linux XP2 RVA 0x27c40e0 (implicit default constructor)
class UnitContainer : public GameCore::Map::UnitContainer {
public:
    // XP2 declaration 0x27c43b0
    void Initialize(int iX, int iY, const GameCore::Map::ComponentIDFixedVector & kUnits, int iLayerIndex);
    // XP2 declaration 0x27c4430
    void Update(int iX, int iY, const GameCore::Map::ComponentIDFixedVector & kUnits, int iLayerIndex, bool bSyncCheck);
};

} // namespace GameCore::Cache::Map
