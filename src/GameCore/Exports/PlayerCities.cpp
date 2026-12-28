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

// Linux XP2 RVA 0x2c8d750
unsigned int PlayerCities::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c8d760
unsigned int PlayerCities::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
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
PlayerCities::~PlayerCities() = default;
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

// Linux XP2 RVA 0x2c8d580
uint PlayerCities::GetSize() const {
    if (m_pkPlayerCities) return m_pkPlayerCities->GetList().Size();
    return m_pkCachePlayerCities->GetList().Size();
}

} // namespace GameCore::Exports
