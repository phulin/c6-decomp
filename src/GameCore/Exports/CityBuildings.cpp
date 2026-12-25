#include "GameCore/Exports/Context.hpp"
#include "Types/Functions.hpp"
#include "Types/guid_t.hpp"
#include "GameCore/Exports/CityBuildings.hpp"
#include "GameCore/Cache/City/Buildings.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/CityBuildings/Reflection/Variants1.hpp"
#include "GameCore/Messages/Manager.hpp"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c7ad10
CityBuildings::CityBuildings(GameCore::City::Buildings * pkBuildings)
    : m_pkBuildings(pkBuildings), m_pkCacheBuildings(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c7ad50
CityBuildings::CityBuildings(const GameCore::Cache::City::Buildings * pkBuildings)
    : m_pkBuildings(nullptr), m_pkCacheBuildings(pkBuildings), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c7ae00
void CityBuildings::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c7b050
unsigned int CityBuildings::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c7b060
unsigned int CityBuildings::DecrementReference() {
    if (m_uiRefCount != 1) return --m_uiRefCount;
    delete this;
    return 0;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c7acf0
void CityBuildings::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c7ad00
void * CityBuildings::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}

// Linux XP2 RVA 0x2c7ad90
CityBuildings::~CityBuildings() = default;

// Linux XP2 RVA 0x2c7ada0
void * CityBuildings::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::ICityBuildings1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::ICityBuildings1*>(this);
    }
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c7afd0
bool CityBuildings::HasBuilding(GameCore::BuildingTypes eBuilding) const {
    return m_pkBuildings ? m_pkBuildings->HasBuilding(eBuilding) : m_pkCacheBuildings->HasBuilding(eBuilding);
}

} // namespace GameCore::Exports
