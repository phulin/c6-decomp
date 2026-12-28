#include "GameCore/Exports/Context.hpp"
#include "Types/Functions.hpp"
#include "Types/guid_t.hpp"
#include "GameCore/Exports/Map.hpp"
#include "GameCore/Cache/Map/Instance.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"
#include "GameCore/Interfaces/IMapCities1.hpp"
#include "GameCore/Interfaces/IPlot1.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Reflection/Constants1.hpp"
#include "GameCore/Map/Reflection/Counts1.hpp"
#include "GameCore/Map/Reflection/Resources1.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "au/GameCore/Exports/Map.cpp.h"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c89920
Map::Map(GameCore::Map::Instance * pkMap)
    : m_pkMap(pkMap), m_pkCacheMap(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c89960
Map::Map(const GameCore::Cache::Map::Instance * pkMap)
    : m_pkMap(nullptr), m_pkCacheMap(pkMap), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c89a10
void Map::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c8a7c0
unsigned int Map::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c8a7d0
unsigned int Map::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c89900
void Map::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c89910
void * Map::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}


// Linux XP2 RVA 0x2c899b0
void * Map::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IMap1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IMap1*>(this);
    }
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {
Map::~Map() = default;
}

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8a760
void Map::FillCache(GameCore::Map::Reflection::Resources1 * pkData, bool bOnlyChanged) const {
    if (m_pkMap) {
        GameCore::Cache::Map::Instance::Fill(m_pkMap, pkData, false);
        return;
    }
    m_pkCacheMap->Get(pkData, false);
}

// Linux XP2 RVA 0x2c8a720
void Map::FillCache(GameCore::Map::Reflection::Constants1 * pkData) const {
    if (m_pkMap) {
        GameCore::Cache::Map::Instance::Fill(m_pkMap, pkData);
        return;
    }
    m_pkCacheMap->Get(pkData);
}

// Linux XP2 RVA 0x2c8a740
void Map::FillCache(GameCore::Map::Reflection::Counts1 * pkData, bool bOnlyChanged) const {
    if (m_pkMap) {
        GameCore::Cache::Map::Instance::Fill(m_pkMap, pkData, false);
        return;
    }
    m_pkCacheMap->Get(pkData, false);
}

// Linux XP2 RVA 0x2c8a670
const GameCore::Player::ComponentID Map::GetCity(int iX, int iY) const {
    return m_pkMap->GetCities().GetCity(iX, iY);
}

// Linux XP2 RVA 0x2c8a150
GameCore::DirectionTypes Map::GetDirectionToPlot(const GameCore::PlotCoord & kSource, const GameCore::PlotCoord & kDest) const {
    if (m_pkMap) return m_pkMap->GetDirectionToPlot(kSource, kDest);
    return m_pkCacheMap->GetDirectionToPlot(kSource, kDest);
}

// Linux XP2 RVA 0x2c8a6b0
const GameCore::Player::ComponentID Map::GetDistrict(int iX, int iY) const {
    return m_pkMap->GetCities().GetDistrict(iX, iY);
}

// Linux XP2 RVA 0x2c8a100
int Map::GetPlotDistance(const GameCore::PlotCoord & kSource, const GameCore::PlotCoord & kDest) const {
    if (m_pkMap) return m_pkMap->GetPlotDistance(kSource, kDest);
    return m_pkCacheMap->GetPlotDistance(kSource, kDest);
}

// Linux XP2 RVA 0x2c8a440
uint32 Map::GetPlotIndex(GameCore::PlotCoord kCoord) const {
    if (m_pkMap != nullptr) {
        kCoord = GetPlotCoord(kCoord);
        if (kCoord.IsValid()) return (m_pkMap->GetGridWidth() * kCoord.y) + kCoord.x;
        return 0;
    }
    kCoord = GetPlotCoord(kCoord);
    if (kCoord.IsValid()) return (m_pkCacheMap->GetGridWidth() * kCoord.y) + kCoord.x;
    return 0;
}

// Linux XP2 RVA 0x2c8a6f0
const GameCore::Map::ComponentIDFixedVector & Map::GetUnits(int iX, int iY, uint uiLayerID) const {
    return m_pkMap->GetUnits().GetUnits(iX, iY, uiLayerID);
}

// Linux XP2 RVA 0x2c8a4d0
int Map::GetPlotCount() const {
    if (m_pkMap) return m_pkMap->GetPlotCount();
    return m_pkCacheMap->GetPlotCount();
}

} // namespace GameCore::Exports
