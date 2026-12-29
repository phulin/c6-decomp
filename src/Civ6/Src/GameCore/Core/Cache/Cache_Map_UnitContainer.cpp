#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_Array.parts/ArrayWrapper.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Default.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/SparseComponentIDGrid.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/SparseComponentIDGridEntry.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"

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
