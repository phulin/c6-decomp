#include "Reconstruction/inc/GameCore/Player/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_MapCities.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_CityContainer.h"
#include "Civ6/Src/GameCore/Core/Common/Map_CityContainer.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IMapCities.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Reconstruction/auto/Types/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_MapCities.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_CityContainer.inl"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8a910
MapCities::MapCities(const GameCore::Map::CityContainer * pkMapCities)
    : m_pkMapCities(pkMapCities), m_pkCacheMapCities(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c8a950
MapCities::MapCities(const GameCore::Cache::Map::CityContainer * pkMapCities)
    : m_pkMapCities(nullptr), m_pkCacheMapCities(pkMapCities), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c8aa00
void MapCities::Destroy() {
    DecrementReference();
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8a8f0
void MapCities::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c8a900
void * MapCities::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}

// Linux XP2 RVA 0x2c8a9a0
void * MapCities::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IMapCities1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IMapCities1*>(this);
    }
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8aa10
const GameCore::Player::ComponentID MapCities::GetCity(int iX, int iY) const {
    return (m_pkMapCities ? m_pkMapCities : m_pkCacheMapCities)->GetCity(iX, iY);
}

// Linux XP2 RVA 0x2c8aa40
const GameCore::Player::ComponentID MapCities::GetDistrict(int iX, int iY) const {
    return (m_pkMapCities ? m_pkMapCities : m_pkCacheMapCities)->GetDistrict(iX, iY);
}

} // namespace GameCore::Exports
