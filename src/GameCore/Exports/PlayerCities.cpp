#include "auto/GameCore/Cache/Player/Cities.inl"
#include "GameCore/Functions.hpp"
#include "GameCore/Interfaces/IPlayerCities1.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Functions.hpp"
#include "GameCore/Cache/City/Instance.hpp"
#include "auto/GameCore/Player/Cities.inl"
#include "auto/GameCore/Cache/City/Instance.inl"
#include "auto/GameCore/City/Instance.inl"
#include "GameCore/AI/CityPlotReservationInfo.hpp"
#include "GameCore/Pathfinder/ResultNode.hpp"
#include "GameCore/Player/Cities.inl"
#include "GameCore/Exports/City.hpp"
#include "GameCore/Exports/Context.hpp"
#include "Types/Functions.hpp"
#include "Types/guid_t.hpp"
#include "GameCore/Exports/PlayerCities.hpp"
#include "GameCore/Cache/Player/Cities.hpp"
#include "GameCore/Interfaces/ICity1.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Player/Cities.hpp"
#include "au/GameCore/Exports/PlayerCities.cpp.h"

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

}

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

} // namespace GameCore::Exports

namespace GameCore::Exports {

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
#include "RecycledIDContainer.inl"
#include "ReflectedIDContainer.inl"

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
