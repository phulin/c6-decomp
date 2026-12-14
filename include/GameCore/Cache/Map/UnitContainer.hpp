#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Map/UnitContainer.hpp"

namespace GameCore::Cache::Map {

// Linux XP2 RVA 0x27c40e0 (implicit default constructor)
class UnitContainer : public GameCore::Map::UnitContainer {
public:
    using GameCore::Map::UnitContainer::Initialize;
    void Initialize(int iX, int iY, const GameCore::Map::ComponentIDFixedVector& kUnits, int iLayerIndex);
    void Update(int iX, int iY, const GameCore::Map::ComponentIDFixedVector& kUnits, int iLayerIndex, bool bSyncCheck);
};

} // namespace GameCore::Cache::Map
