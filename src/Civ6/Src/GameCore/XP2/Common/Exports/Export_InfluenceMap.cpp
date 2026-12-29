#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_InfluenceMap.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Ai_InfluenceMap.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/InfluenceMap.inl"
#include "Reconstruction/auto/Types/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IInfluenceMap.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_InfluenceMap.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/InfluenceMap.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Ai_InfluenceMap.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/Types/Types_Array.parts/ArrayWrapper.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Default.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/LinearBlock.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c89860
int InfluenceMap::Find(int plot) const {
    if (m_pkInfluenceMap) return m_pkInfluenceMap->GetInfluence(plot);
    return m_pkCacheInfluenceMap->Find(plot);
}

// Linux XP2 RVA 0x2c89820
int InfluenceMap::Find(GameCore::PlotCoord plot) const {
    if (m_pkInfluenceMap) return m_pkInfluenceMap->GetInfluence(plot);
    return m_pkCacheInfluenceMap->Find(plot);
}

// Linux XP2 RVA 0x2c89760
int InfluenceMap::NumCells() const {
    if (m_pkInfluenceMap) return m_pkInfluenceMap->NumCells();
    return m_pkCacheInfluenceMap->NumCells();
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c89750
void InfluenceMap::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c896f0
void * InfluenceMap::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == GameCore::Interfaces::ICvUnknown::GetInterfaceId() || guidInterface == GameCore::Interfaces::IInfluenceMap1::GetInterfaceId()) {
        IncrementReference();
        return this;
    }
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c89780
void InfluenceMap::FillCells(short * cellData, uint mapSize) const {
    if (m_pkInfluenceMap) {
        const auto numCells = m_pkInfluenceMap->NumCells();
        if (mapSize != 0 && m_pkInfluenceMap->front()) {
            memcpy(cellData, m_pkInfluenceMap->front(), (numCells <= mapSize ? m_pkInfluenceMap->NumCells() : mapSize) + (numCells <= mapSize ? m_pkInfluenceMap->NumCells() : mapSize));
            return;
        }
        return;
    }
    const auto numCells2 = m_pkCacheInfluenceMap->NumCells();
    if (mapSize != 0) memcpy(cellData, &m_pkCacheInfluenceMap->m_influence.front(), (numCells2 <= mapSize ? m_pkCacheInfluenceMap->NumCells() : mapSize) + (numCells2 <= mapSize ? m_pkCacheInfluenceMap->NumCells() : mapSize));
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c898c0
unsigned int InfluenceMap::IncrementReference() {
    m_uiRefCount = m_uiRefCount + 1;
    return m_uiRefCount + 1;
}

// Linux XP2 RVA 0x2c896a0
InfluenceMap::InfluenceMap(const GameCore::Cache::AI::InfluenceMap * pkInfluenceMap) {
    m_pkInfluenceMap = nullptr;
    m_pkCacheInfluenceMap = pkInfluenceMap;
    m_uiRefCount = 1;
}

} // namespace GameCore::Exports
