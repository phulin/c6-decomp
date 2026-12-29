#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Reconstruction/inc/GameCore/Player/Functions.hpp"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/Core/Exports/Export_MapCityPlots.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_CityPlots.h"
#include "Civ6/Src/GameCore/Core/Common/Map_CityPlots.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Reconstruction/auto/Types/Functions.inl"
#include "Civ6/Src/GameCore/Core/Exports/Export_MapCityPlots.inl"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8ab00
MapCityPlots::MapCityPlots(const GameCore::Map::CityPlots * pkMapCityPlots)
    : m_pkMapCityPlots(pkMapCityPlots), m_pkCacheMapCityPlots(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c8ab40
MapCityPlots::MapCityPlots(const GameCore::Cache::Map::CityPlots * pkMapCityPlots)
    : m_pkMapCityPlots(nullptr), m_pkCacheMapCityPlots(pkMapCityPlots), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c8abf0
void MapCityPlots::Destroy() {
    DecrementReference();
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8aae0
void MapCityPlots::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c8aaf0
void * MapCityPlots::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}

// Linux XP2 RVA 0x2c8ab90
void * MapCityPlots::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IMapCityPlots1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IMapCityPlots1*>(this);
    }
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8acc0
uint MapCityPlots::GetPurchasedPlots(const GameCore::Player::CityID & kID, GameCore::Interfaces::IMapCityPlots1::CityPlotArray & kOutput) const {
    if (m_pkMapCityPlots) return m_pkMapCityPlots->GetPurchasedPlots(kID, kOutput);
    if (m_pkCacheMapCityPlots) return m_pkCacheMapCityPlots->GetPurchasedPlots(kID, kOutput);
    return 0;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8ac60
GameCore::Player::CityID MapCityPlots::GetPurchasedByCityID(const GameCore::PlotCoord & kLocation) const {
    if (m_pkMapCityPlots) return m_pkMapCityPlots->GetPurchasedByCityID(kLocation);
    if (m_pkCacheMapCityPlots) return m_pkCacheMapCityPlots->GetPurchasedByCityID(kLocation);
    return GameCore::Player::CityID();
}

// Linux XP2 RVA 0x2c8ac00
GameCore::Player::CityID MapCityPlots::GetWorkingCityID(const GameCore::PlotCoord & kLocation) const {
    if (m_pkMapCityPlots) return m_pkMapCityPlots->GetWorkingCityID(kLocation);
    if (m_pkCacheMapCityPlots) return m_pkCacheMapCityPlots->GetWorkingCityID(kLocation);
    return GameCore::Player::CityID();
}

} // namespace GameCore::Exports
