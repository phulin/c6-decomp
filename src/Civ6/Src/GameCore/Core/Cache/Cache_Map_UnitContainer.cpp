#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::Cache::Map {

// Linux XP2 RVA 0x27c43b0
void UnitContainer::Initialize(int iX, int iY, const GameCore::Map::ComponentIDFixedVector & kUnits, int iLayerIndex) {
    if (kUnits.size() == 0) {
        m_aLayers[iLayerIndex].GetGrid()->Clear(iX, iY);
    } else {
        auto * pkEntry = m_aLayers[iLayerIndex].GetGrid()->Add(iX, iY);
        *pkEntry = kUnits;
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
