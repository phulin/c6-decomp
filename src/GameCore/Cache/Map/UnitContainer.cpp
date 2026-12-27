#include "GameCore/Cache/Map/UnitContainer.hpp"
#include "GameCore/Map/ComponentIDFixedVector.hpp"
#include "GameCore/Map/SparseComponentIDGrid.hpp"
#include "GameCore/Map/SparseComponentIDGridEntry.hpp"
#include "au/GameCore/Cache/Map/UnitContainer.cpp.h"

namespace GameCore::Cache::Map {

// Linux XP2 RVA 0x27c43b0
void UnitContainer::Initialize(int iX, int iY, const GameCore::Map::ComponentIDFixedVector & kUnits, int iLayerIndex) {
    const auto unitCount = kUnits.size();
    auto* grid = m_aLayers[iLayerIndex].GetGrid();
    if (unitCount) {
        *grid->Add(iX, iY) = kUnits;
    } else {
        grid->Clear(iX, iY);
    }
}

// Linux XP2 RVA 0x27c4430
void UnitContainer::Update(int iX, int iY, const GameCore::Map::ComponentIDFixedVector & kUnits, int iLayerIndex, bool bSyncCheck) {
    if (bSyncCheck) {
        const auto* cachedUnits = m_aLayers[iLayerIndex].GetGrid()->Get(iX, iY);
        if (cachedUnits && cachedUnits->size() && cachedUnits->size() == kUnits.size()) {
            for (int i = 0; i < cachedUnits->size(); ++i) {}
        }
    }
    const auto unitCount = kUnits.size();
    auto* grid = m_aLayers[iLayerIndex].GetGrid();
    if (unitCount) {
        *grid->Add(iX, iY) = kUnits;
    } else {
        grid->Clear(iX, iY);
    }
}

} // namespace GameCore::Cache::Map
