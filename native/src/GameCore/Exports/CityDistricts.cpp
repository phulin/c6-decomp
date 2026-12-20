#include "GameCore/Exports/Context.hpp"
#include "Types/Functions.hpp"
#include "Types/guid_t.hpp"
#include "GameCore/Exports/CityDistricts.hpp"
#include "GameCore/Cache/City/Districts.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/CityDistricts/Reflection/Variants1.hpp"
#include "GameCore/Messages/Manager.hpp"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c7b790
CityDistricts::CityDistricts(GameCore::City::Districts * pkCityDistricts)
    : m_pkCityDistricts(pkCityDistricts), m_pkCacheCityDistricts(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c7b7d0
CityDistricts::CityDistricts(const GameCore::Cache::City::Districts * pkCityDistricts)
    : m_pkCityDistricts(nullptr), m_pkCacheCityDistricts(pkCityDistricts), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c7b880
void CityDistricts::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c7b9e0
unsigned int CityDistricts::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c7b9f0
unsigned int CityDistricts::DecrementReference() {
    if (m_uiRefCount != 1) return --m_uiRefCount;
    delete this;
    return 0;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c7b770
void CityDistricts::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c7b780
void * CityDistricts::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}

// Linux XP2 RVA 0x2c7b810
CityDistricts::~CityDistricts() = default;

// Linux XP2 RVA 0x2c7b820
void * CityDistricts::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::ICityDistricts1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::ICityDistricts1*>(this);
    }
    return nullptr;
}

} // namespace GameCore::Exports
