#include "GameCore/Exports/Context.hpp"
#include "Types/Functions.hpp"
#include "Types/guid_t.hpp"
#include "GameCore/Exports/CityPower.hpp"
#include "GameCore/Cache/City/Power.hpp"
#include "GameCore/City/Power.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "au/GameCore/Exports/CityPower.cpp.h"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c7c190
CityPower::CityPower(GameCore::City::Power * pkPower)
    : m_pkPower(pkPower), m_pkCachePower(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c7c1d0
CityPower::CityPower(const GameCore::Cache::City::Power * pkPower)
    : m_pkPower(nullptr), m_pkCachePower(pkPower), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c7c280
void CityPower::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c7c3b0
unsigned int CityPower::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c7c3c0
unsigned int CityPower::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c7c170
void CityPower::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c7c180
void * CityPower::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}


// Linux XP2 RVA 0x2c7c220
void * CityPower::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::ICityPower1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::ICityPower1*>(this);
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c7c290
GameCore::FixedPoint CityPower::GetFreePower() const {
    return m_pkPower ? m_pkPower->GetFreePower() : m_pkCachePower->GetFreePower();
}

// Linux XP2 RVA 0x2c7c2c0
GameCore::FixedPoint CityPower::GetTemporaryPower() const {
    return m_pkPower ? m_pkPower->GetTemporaryPower() : m_pkCachePower->GetTemporaryPower();
}

// Linux XP2 RVA 0x2c7c2f0
GameCore::FixedPoint CityPower::GetRequiredPower() const {
    if (m_pkPower) return m_pkPower->GetRequiredPower();
    return m_pkCachePower->GetRequiredPower();
}

// Linux XP2 RVA 0x2c7c320
GameCore::FixedPoint CityPower::GetMissingPower() const {
    return m_pkPower ? m_pkPower->GetMissingPower() : m_pkCachePower->GetMissingPower();
}

// Linux XP2 RVA 0x2c7c350
bool CityPower::IsFullyPowered() const {
    return m_pkPower ? m_pkPower->IsFullyPowered() : m_pkCachePower->IsFullyPowered();
}

} // namespace GameCore::Exports

namespace GameCore::Exports {
CityPower::~CityPower() = default;
}
