#include "GameCore/Exports/Context.hpp"
#include "Types/Functions.hpp"
#include "Types/guid_t.hpp"
#include "GameCore/Exports/CityReligion.hpp"
#include "GameCore/Cache/City/Religion.hpp"
#include "GameCore/City/Religion.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Player/ComponentID.hpp"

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
    if (m_uiRefCount != 1) return --m_uiRefCount;
    delete this;
    return 0;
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

// Linux XP2 RVA 0x2c7c480
CityReligion::~CityReligion() = default;

// Linux XP2 RVA 0x2c7c490
void * CityReligion::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::ICityReligion1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::ICityReligion1*>(this);
    }
    return nullptr;
}

} // namespace GameCore::Exports
