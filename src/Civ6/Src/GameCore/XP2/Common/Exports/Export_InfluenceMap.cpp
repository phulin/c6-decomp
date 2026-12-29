#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_InfluenceMap.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Ai_InfluenceMap.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/InfluenceMap.h"
#include "Reconstruction/auto/Types/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IInfluenceMap.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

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

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c89660
InfluenceMap::InfluenceMap(GameCore::AI::InfluenceMap* map)
    : m_pkInfluenceMap(map), m_pkCacheInfluenceMap(nullptr), m_uiRefCount(1) {}

} // namespace GameCore::Exports
