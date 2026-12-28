#include "GameCore/Cache/District/Instance.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Exports/Context.hpp"
#include "Types/Functions.hpp"
#include "Types/guid_t.hpp"
#include "GameCore/Exports/CityDistricts.hpp"
#include "GameCore/Cache/City/Districts.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/CityDistricts/Reflection/Variants1.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "au/GameCore/Exports/CityDistricts.cpp.h"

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
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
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


// Linux XP2 RVA 0x2c7b820
void * CityDistricts::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::ICityDistricts1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::ICityDistricts1*>(this);
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c7b900
GameCore::DistrictTypes CityDistricts::GetDistrictAt(int iPlotIndex, bool bMustBeComplete) const {
    if (m_pkCityDistricts) {
        const GameCore::District::Instance * pkDistrict = m_pkCityDistricts->GetDistrictAt(iPlotIndex);
        if (!bMustBeComplete || pkDistrict->IsComplete()) return pkDistrict->GetType();
    } else {
        const GameCore::Cache::District::Instance * pkDistrict = m_pkCacheCityDistricts->GetDistrictAt(iPlotIndex);
        if (!bMustBeComplete || pkDistrict->IsComplete()) return pkDistrict->GetType();
    }
    return GameCore::DistrictTypes(-1);
}

// Linux XP2 RVA 0x2c7b890
bool CityDistricts::HasDistrict(GameCore::DistrictTypes eDistrictType, bool bMustBeComplete, bool bAllowReplacements) const {
    return m_pkCityDistricts ? m_pkCityDistricts->HasDistrict(eDistrictType, bMustBeComplete, bAllowReplacements)
        : m_pkCacheCityDistricts->HasDistrict(eDistrictType, bMustBeComplete, bAllowReplacements);
}

// Linux XP2 RVA 0x2c7b8c0
int CityDistricts::GetNumDistricts(bool bIgnoreInternal, bool bMustBeComplete, bool bMustHavePopulationRequirement, bool bMustBeSpecialty) const {
    return m_pkCityDistricts ? m_pkCityDistricts->GetNumDistricts(bIgnoreInternal, bMustBeComplete, bMustHavePopulationRequirement, bMustBeSpecialty, false)
        : m_pkCacheCityDistricts->GetNumDistricts(bIgnoreInternal, bMustBeComplete, bMustHavePopulationRequirement, bMustBeSpecialty);
}

// Linux XP2 RVA 0x2c7b980
void CityDistricts::FillCache(GameCore::CityDistricts::Reflection::Constants1 *) {}

// Linux XP2 RVA 0x2c7b990
void CityDistricts::FillCache(GameCore::CityDistricts::Reflection::Variants1 *, bool) {}

} // namespace GameCore::Exports

namespace GameCore::Exports {
CityDistricts::~CityDistricts() = default;
}
