#include "GameCore/Exports/City.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Cache/City/Instance.hpp"
#include "GameCore/City/Instance.hpp"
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
