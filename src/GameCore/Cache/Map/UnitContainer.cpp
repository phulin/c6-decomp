#include "GameCore/Cache/Map/UnitContainer.hpp"

namespace GameCore::Cache::Map {

// Linux XP2 RVA 0x27c43b0
void UnitContainer::Initialize(int iX, int iY, const GameCore::Map::ComponentIDFixedVector& kUnits, int iLayerIndex) {
    auto* grid = m_aLayers.at(iLayerIndex).GetGrid();
    if (kUnits.empty()) return grid->Clear(iX, iY);
    if (auto* cell = grid->Add(iX, iY)) *cell = kUnits;
}

// Linux XP2 RVA 0x27c4430
void UnitContainer::Update(int iX, int iY, const GameCore::Map::ComponentIDFixedVector& kUnits, int iLayerIndex, bool bSyncCheck) {
    // The sync branch reads sizes only. Even equal-sized lists are overwritten.
    if (bSyncCheck) (void)GetUnitsByIndex(iX, iY, iLayerIndex);
    Initialize(iX, iY, kUnits, iLayerIndex);
}

} // namespace GameCore::Cache::Map
