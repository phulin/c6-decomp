#include "GameCore/Map/UnitContainer.inl"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Exports/Context.hpp"
#include "Types/Functions.hpp"
#include "Types/guid_t.hpp"
#include "GameCore/Exports/MapUnits.hpp"
#include "GameCore/Cache/Map/UnitContainer.hpp"
#include "GameCore/Map/ComponentIDFixedVector.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "au/GameCore/Exports/MapUnits.cpp.h"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8c050
MapUnits::MapUnits(const GameCore::Map::UnitContainer * pkMapUnits)
    : m_pkMapUnits(pkMapUnits), m_pkCacheMapUnits(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c8c090
MapUnits::MapUnits(const GameCore::Cache::Map::UnitContainer * pkMapUnits)
    : m_pkMapUnits(nullptr), m_pkCacheMapUnits(pkMapUnits), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c8c140
void MapUnits::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c8c290
unsigned int MapUnits::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c8c2a0
unsigned int MapUnits::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8c030
void MapUnits::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c8c040
void * MapUnits::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}


// Linux XP2 RVA 0x2c8c0e0
void * MapUnits::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IMapUnits1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IMapUnits1*>(this);
    }
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {
MapUnits::~MapUnits() = default;
}

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8c150
int MapUnits::GetLayerCount() const {
    if (m_pkMapUnits) return m_pkMapUnits->GetLayerCount();
    return m_pkCacheMapUnits->GetLayerCount();
}

// Linux XP2 RVA 0x2c8c170
int MapUnits::GetLayerIDIndex(uint uiLayerID) const {
    if (m_pkMapUnits) return m_pkMapUnits->GetLayerIDIndex(uiLayerID);
    return m_pkCacheMapUnits->GetLayerIDIndex(uiLayerID);
}

// Linux XP2 RVA 0x2c8c190
uint MapUnits::GetLayerIndexID(int iLayerIndex) const {
    if (m_pkMapUnits) return m_pkMapUnits->GetLayerIndexID(iLayerIndex);
    return m_pkCacheMapUnits->GetLayerIndexID(iLayerIndex);
}

// Linux XP2 RVA 0x2c8c210
int MapUnits::GetUnitCount(int iX, int iY, uint uiLayerID) const {
    if (m_pkMapUnits) return m_pkMapUnits->GetUnitCount(iX, iY, uiLayerID);
    return m_pkCacheMapUnits->GetUnitCount(iX, iY, uiLayerID);
}

// Linux XP2 RVA 0x2c8c230
int MapUnits::GetUnitCountByIndex(int iX, int iY, int iLayerIndex) const {
    if (m_pkMapUnits) return m_pkMapUnits->GetUnitCountByIndex(iX, iY, iLayerIndex);
    return m_pkCacheMapUnits->GetUnitCountByIndex(iX, iY, iLayerIndex);
}

// Linux XP2 RVA 0x2c8c1f0
uint MapUnits::GetUnitLayer(const GameCore::Player::ComponentID & kID, int iX, int iY) const {
    if (m_pkMapUnits) return m_pkMapUnits->GetUnitLayerID(kID, iX, iY);
    return m_pkCacheMapUnits->GetUnitLayerID(kID, iX, iY);
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8c1b0
const GameCore::Map::ComponentIDFixedVector & MapUnits::GetUnits(int iX, int iY, uint uiLayerID) const {
    return (!m_pkMapUnits ? m_pkCacheMapUnits : m_pkMapUnits)->GetUnits(iX, iY, uiLayerID);
}

// Linux XP2 RVA 0x2c8c1d0
const GameCore::Map::ComponentIDFixedVector & MapUnits::GetUnitsByIndex(int iX, int iY, int iLayerIndex) const {
    return (!m_pkMapUnits ? m_pkCacheMapUnits : m_pkMapUnits)->GetUnitsByIndex(iX, iY, iLayerIndex);
}

} // namespace GameCore::Exports
