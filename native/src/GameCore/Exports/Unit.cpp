#include "GameCore/Exports/Unit.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Cache/Unit/Instance.hpp"
#include "GameCore/Interfaces/IUnitExperience1.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Reflection/Constants1.hpp"
#include "GameCore/Unit/Reflection/Variants1.hpp"
#include "lua_State.hpp"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c93690
Unit::Unit(GameCore::Unit::Instance * pkUnit)
    : m_pkUnit(pkUnit), m_pkCacheUnit(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c936e0
Unit::Unit(const GameCore::Cache::Unit::Instance * pkUnit)
    : m_pkUnit(nullptr), m_pkCacheUnit(pkUnit), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c93820
void Unit::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c93d20
unsigned int Unit::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c93d50
unsigned int Unit::DecrementReference() {
    if (m_uiRefCount != 1) return --m_uiRefCount;
    delete this;
    return 0;
}

} // namespace GameCore::Exports
