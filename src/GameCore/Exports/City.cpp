#include "GameCore/Exports/Context.hpp"
#include "Types/Functions.hpp"
#include "Types/guid_t.hpp"
#include "GameCore/Exports/City.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Cache/City/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/InstanceYieldAccess.inl"
#include "GameCore/Exports/CityBuildings.hpp"
#include "GameCore/Exports/CityBuildQueue.hpp"
#include "GameCore/City/Reflection/Constants1.hpp"
#include "GameCore/City/Reflection/Variants1.hpp"
#include "GameCore/Interfaces/ICityBuildQueue1.hpp"
#include "GameCore/Interfaces/ICityBuildings1.hpp"
#include "GameCore/Interfaces/ICityCitizens1.hpp"
#include "GameCore/Interfaces/ICityCulture1.hpp"
#include "GameCore/Interfaces/ICityDistricts1.hpp"
#include "GameCore/Interfaces/ICityGold1.hpp"
#include "GameCore/Interfaces/ICityGrowth1.hpp"
#include "GameCore/Interfaces/ICityPower1.hpp"
#include "GameCore/Interfaces/ICityReligion1.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "lua_State.hpp"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c799e0
City::City(GameCore::City::Instance * pkCity)
    : m_pkCity(pkCity), m_pkCacheCity(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c79a20
City::City(const GameCore::Cache::City::Instance * pkCity)
    : m_pkCity(nullptr), m_pkCacheCity(pkCity), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c79ad0
void City::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c7a4c0
unsigned int City::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c7a4d0
unsigned int City::DecrementReference() {
    if (m_uiRefCount != 1) return --m_uiRefCount;
    delete this;
    return 0;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c799c0
void City::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c799d0
void * City::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}

// Linux XP2 RVA 0x2c79a60
City::~City() = default;

// XP2 reaches the city's member directly here and in GetBuildQueue. These call
// its getter instead.
// Linux XP2 RVA 0x2c79e10
const Interfaces::ICityBuildings1 * City::GetBuildings() const {
    return m_pkCity ? new CityBuildings(const_cast<GameCore::City::Buildings *>(&m_pkCity->GetBuildings()))
                    : new CityBuildings(&m_pkCacheCity->GetBuildings());
}

// Linux XP2 RVA 0x2c79ef0
const Interfaces::ICityBuildQueue1 * City::GetBuildQueue() const {
    return m_pkCity ? new CityBuildQueue(const_cast<GameCore::City::BuildQueue *>(&m_pkCity->GetBuildQueue()))
                    : new CityBuildQueue(&m_pkCacheCity->GetBuildQueue());
}

// Linux XP2 RVA 0x2c79a70
void * City::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::ICity1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::ICity1*>(this);
    }
    return nullptr;
}

} // namespace GameCore::Exports
