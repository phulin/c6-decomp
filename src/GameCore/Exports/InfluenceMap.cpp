#include "auto/GameCore/Exports/InfluenceMap.inl"
#include "auto/GameCore/Cache/AI/InfluenceMap.inl"
#include "auto/GameCore/AI/InfluenceMap.inl"
#include "auto/Types/Functions.inl"
#include "auto/GameCore/Interfaces/ICvUnknown.inl"
#include "GameCore/Interfaces/ICvUnknown.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Interfaces/IInfluenceMap1.hpp"
#include "GameCore/Exports/InfluenceMap.hpp"
#include "GameCore/AI/InfluenceMap.hpp"
#include "GameCore/Cache/AI/InfluenceMap.hpp"
#include "GameCore/PlotCoord.hpp"
#include "au/GameCore/Exports/InfluenceMap.cpp.h"

namespace GameCore::Exports {


} // namespace GameCore::Exports

namespace GameCore::Exports {

}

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

} // namespace GameCore::Exports

namespace GameCore::Exports {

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
