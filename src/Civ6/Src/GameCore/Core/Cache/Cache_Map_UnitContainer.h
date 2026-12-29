#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map { class ComponentIDFixedVector; }

#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"

namespace GameCore::Cache::Map {

class UnitContainer : public GameCore::Map::UnitContainer {
public:
    // XP2 declaration 0x27c43b0
    void Initialize(int iX, int iY, const GameCore::Map::ComponentIDFixedVector & kUnits, int iLayerIndex);
    // XP2 declaration 0x27c4430
    void Update(int iX, int iY, const GameCore::Map::ComponentIDFixedVector & kUnits, int iLayerIndex, bool bSyncCheck);
};

} // namespace GameCore::Cache::Map
