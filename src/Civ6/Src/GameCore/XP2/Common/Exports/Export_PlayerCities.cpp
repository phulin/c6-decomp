#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Cities.inl"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlayerCities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Reconstruction/inc/GameCore/City/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.inl"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_City.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerCities.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Cities.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICity.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/UrbanDefenses.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.parts/Placement.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICity.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Reconstruction/auto/Types/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerCities.inl"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8d280
PlayerCities::PlayerCities(GameCore::Player::Cities * pkPlayerCities)
    : m_pkPlayerCities(pkPlayerCities), m_pkCachePlayerCities(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c8d2c0
PlayerCities::PlayerCities(const GameCore::Cache::Player::Cities * pkPlayerCities)
    : m_pkPlayerCities(nullptr), m_pkCachePlayerCities(pkPlayerCities), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c8d370
void PlayerCities::Destroy() {
    DecrementReference();
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8d260
void PlayerCities::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c8d270
void * PlayerCities::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}

// Linux XP2 RVA 0x2c8d310
void * PlayerCities::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IPlayerCities1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IPlayerCities1*>(this);
    }
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8d4f0
GameCore::Interfaces::ICity1 * PlayerCities::Find(GameCore::IDType id) const {
    if (m_pkPlayerCities) {
        auto* value = m_pkPlayerCities->Find(id);
        if (value) return new GameCore::Exports::City(value);
        return nullptr;
    }
    auto* value2 = m_pkCachePlayerCities->Find(id);
    if (value2) return new GameCore::Exports::City(value2);
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8d580
uint PlayerCities::GetSize() const {
    if (m_pkPlayerCities) return m_pkPlayerCities->GetList().Size();
    return m_pkCachePlayerCities->GetList().Size();
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

GameCore::Interfaces::ICity1 * PlayerCities::Get(GameCore::Interfaces::IPlayerCities1::CityListConstIterator kIter) const {
    if (m_pkPlayerCities) {
        RecycledIDContainer<GameCore::City::Instance, 8, 16>::iterator it(static_cast<decltype(RecycledIDContainer<GameCore::City::Instance, 8, 16>::iterator().data())>(kIter));
        return new GameCore::Exports::City(&*it);
    }
    ReflectedIDContainer<GameCore::Cache::City::Instance, 8, 16>::iterator it(static_cast<decltype(ReflectedIDContainer<GameCore::Cache::City::Instance, 8, 16>::iterator().data())>(kIter));
    return new GameCore::Exports::City(&*it);
}

GameCore::Interfaces::IPlayerCities1::CityListConstIterator PlayerCities::Next(GameCore::Interfaces::IPlayerCities1::CityListConstIterator kIter) const {
    if (m_pkPlayerCities) {
        RecycledIDContainer<GameCore::City::Instance, 8, 16>::const_iterator it(static_cast<decltype(RecycledIDContainer<GameCore::City::Instance, 8, 16>::iterator().data())>(kIter));
        ++it;
        return const_cast<decltype(RecycledIDContainer<GameCore::City::Instance, 8, 16>::iterator().data())>(it.data());
    }
    ReflectedIDContainer<GameCore::Cache::City::Instance, 8, 16>::const_iterator it(static_cast<decltype(ReflectedIDContainer<GameCore::Cache::City::Instance, 8, 16>::iterator().data())>(kIter));
    ++it;
    return const_cast<decltype(ReflectedIDContainer<GameCore::Cache::City::Instance, 8, 16>::iterator().data())>(it.data());
}

int PlayerCities::GetNetAmenities() const {
    int net = 0;
    if (m_pkPlayerCities) {
        for (auto it = m_pkPlayerCities->begin(); it != m_pkPlayerCities->end(); ++it) {
            net += it->GetGrowth().GetAmenities();
            net -= it->GetGrowth().GetAmenitiesNeeded();
        }
    } else if (m_pkCachePlayerCities) {
        for (auto it = m_pkCachePlayerCities->begin(); it != m_pkCachePlayerCities->end(); ++it) {
            net += it->GetGrowth().GetAmenities();
            net -= it->GetGrowth().GetAmenitiesNeeded();
        }
    }
    return net;
}

} // namespace GameCore::Exports

#ifdef _MSC_VER
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "Civ6/Src/GameCore/XP2/Cache/ReflectedIDContainer.inl"

namespace GameCore::Exports {

void* PlayerCities::Begin() const {
    if (m_pkPlayerCities) return m_pkPlayerCities->Begin().data();
    return const_cast<void*>(static_cast<const void*>(m_pkCachePlayerCities->Begin().data()));
}

void* PlayerCities::End() const {
    if (m_pkPlayerCities) return m_pkPlayerCities->End().data();
    return const_cast<void*>(static_cast<const void*>(m_pkCachePlayerCities->End().data()));
}

} // namespace GameCore::Exports
#endif
