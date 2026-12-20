#include "GameCore/Exports/District.hpp"
#include "GameCore/Cache/District/Instance.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/District/Reflection/Constants1.hpp"
#include "GameCore/District/Reflection/Variants1.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/DistrictID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "lua_State.hpp"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c85770
District::District(GameCore::District::Instance * pkDistrict)
    : m_pkDistrict(pkDistrict), m_pkCacheDistrict(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c857b0
District::District(const GameCore::Cache::District::Instance * pkDistrict)
    : m_pkDistrict(nullptr), m_pkCacheDistrict(pkDistrict), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c85860
void District::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c85ae0
unsigned int District::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c85af0
unsigned int District::DecrementReference() {
    if (m_uiRefCount != 1) return --m_uiRefCount;
    delete this;
    return 0;
}

} // namespace GameCore::Exports
