#include "GameCore/Exports/Context.hpp"
#include "Types/Functions.hpp"
#include "Types/VectorLifetime.inl"
#include "Types/guid_t.hpp"
#include "GameCore/Exports/Unit.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Cache/Unit/Ability.inl"
#include "GameCore/Cache/Unit/Experience.hpp"
#include "GameCore/Cache/Unit/Instance.hpp"
#include "GameCore/Interfaces/IUnitExperience1.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Reflection/Constants1.hpp"
#include "GameCore/Unit/Reflection/Variants1.hpp"
#include "lua_State.hpp"
#include "au/GameCore/Exports/Unit.cpp.h"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c93730
// Linux XP2 RVA 0x2c93760
Unit::~Unit() = default;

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
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c93670
void Unit::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c93680
void * Unit::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}

// Linux XP2 RVA 0x2c93790
void * Unit::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IUnit1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IUnit1*>(this);
    }
    if (guidInterface == Interfaces::IUnit2::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IUnit2*>(this);
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c93a90
void Unit::GetPromotions(::Types::Vector<GameCore::UnitPromotionTypes, ::Types::LinearAlloc::Default<1, 0> > & aPromotions) const {
    if (m_pkUnit) {
        aPromotions = m_pkUnit->GetExperience().GetPromotions();
    } else {
        m_pkCacheUnit->GetExperience().GetPromotions(aPromotions);
    }
}

// Linux XP2 RVA 0x2c93b40
void Unit::GetAbilities(::Types::Vector<GameCore::UnitAbilityTypes, ::Types::LinearAlloc::Default<1, 0> > & aAbilities) const {
    if (m_pkUnit) {
        aAbilities = m_pkUnit->GetAbilities();
    } else {
        aAbilities = m_pkCacheUnit->GetAbility().GetAbilities();
    }
}

} // namespace GameCore::Exports
