#include "GameCore/Exports/Context.hpp"
#include "Types/Functions.hpp"
#include "Types/guid_t.hpp"
#include "GameCore/Exports/CityReligion.hpp"
#include "GameCore/Cache/City/Religion.hpp"
#include "GameCore/City/Religion.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "au/GameCore/Exports/CityReligion.cpp.h"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c7c400
CityReligion::CityReligion(GameCore::City::Religion * pkInstance)
    : m_pkInstance(pkInstance), m_pkCacheInstance(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c7c440
CityReligion::CityReligion(const GameCore::Cache::City::Religion * pkInstance)
    : m_pkInstance(nullptr), m_pkCacheInstance(pkInstance), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c7c4f0
void CityReligion::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c7c650
unsigned int CityReligion::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c7c660
unsigned int CityReligion::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c7c3e0
void CityReligion::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c7c3f0
void * CityReligion::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}


// Linux XP2 RVA 0x2c7c490
void * CityReligion::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::ICityReligion1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::ICityReligion1*>(this);
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c7c500
GameCore::ReligionTypes CityReligion::GetMajorityReligion() const {
    return m_pkInstance ? m_pkInstance->GetMajorityReligion() : m_pkCacheInstance->GetMajorityReligion();
}

// Linux XP2 RVA 0x2c7c520
GameCore::BeliefTypes CityReligion::GetActivePantheon() const {
    return m_pkInstance ? m_pkInstance->GetActivePantheon() : m_pkCacheInstance->GetActivePantheon();
}

// Linux XP2 RVA 0x2c7c540
GameCore::FixedPoint CityReligion::GetPressureFromCity() const {
    if (m_pkInstance) return m_pkInstance->GetPressureFromCity();
    return m_pkCacheInstance->GetPressureFromCity();
}

// Linux XP2 RVA 0x2c7c570
GameCore::FixedPoint CityReligion::GetTotalPressureOnCity(GameCore::ReligionTypes eReligion) const {
    if (m_pkInstance) return m_pkInstance->GetTotalPressureOnCity(eReligion);
    return m_pkCacheInstance->GetTotalPressureOnCity(eReligion);
}

// Linux XP2 RVA 0x2c7c5a0
GameCore::FixedPoint CityReligion::GetAdjacentCityReligiousPressure(GameCore::ReligionTypes eReligion, const GameCore::Player::ComponentID & kSourceCityID) const {
    if (m_pkInstance) return m_pkInstance->GetAdjacentCityReligiousPressure(eReligion, kSourceCityID);
    return m_pkCacheInstance->GetAdjacentCityReligiousPressure(eReligion, kSourceCityID);
}

// Linux XP2 RVA 0x2c7c5d0
GameCore::ReligionTypes CityReligion::GetNextReligion() const {
    return m_pkInstance ? m_pkInstance->GetNextReligion() : m_pkCacheInstance->GetNextReligion();
}

// Linux XP2 RVA 0x2c7c5f0
int CityReligion::GetTurnsToNextReligion() const {
    return m_pkInstance ? m_pkInstance->GetTurnsToNextReligion()
        : m_pkCacheInstance->GetTurnsToNextReligion();
}

} // namespace GameCore::Exports

namespace GameCore::Exports {
CityReligion::~CityReligion() = default;
}
