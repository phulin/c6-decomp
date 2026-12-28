#include "GameCore/CultureTypes.hpp"
#include "GameCore/GenderTypes.hpp"
#include "GameCore/Exports/UnitExperience.hpp"
#include "auto/GameCore/Unit/Operations/BaseHandler.inl"
#include "auto/GameCore/Cache/Unit/Instance.inl"
#include "GameCore/Unit/IInstanceComponentID.inl"
#include "GameCore/Player/Functions.hpp"
#include "auto/GameCore/Unit/Instance.inl"
#include "GameCore/Unit/Operations/Types/TypeHash.hpp"
#include "GameCore/Unit/Functions.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/IInstanceType.inl"
#include "GameCore/UnitTypes.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Cache/Lua/IUnit.hpp"
#include "GameCore/Cache/Lua/Functions.hpp"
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

namespace GameCore::Exports {

}

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c93c90
void Unit::FillCache(GameCore::Unit::Reflection::Constants1 * pkData) const {
    GameCore::Cache::Unit::Instance::Fill(m_pkUnit, pkData);
}

// Linux XP2 RVA 0x2c93ca0
void Unit::FillCache(GameCore::Unit::Reflection::Variants1 * pkData, bool bOnlyChanged) const {
    GameCore::Cache::Unit::Instance::Fill(m_pkUnit, pkData, false);
}

// Linux XP2 RVA 0x2c93970
int Unit::GetCombat() const {
    if (m_pkUnit) return m_pkUnit->GetCombat(false);
    return m_pkCacheUnit->GetCombat();
}

// Linux XP2 RVA 0x2c93950
int Unit::GetDamage() const {
    if (m_pkUnit) return m_pkUnit->GetDamage();
    return m_pkCacheUnit->GetDamage();
}

// Linux XP2 RVA 0x2c93b20
int Unit::GetFormationUnitCount() const {
    if (m_pkUnit) return m_pkUnit->GetFormationUnitCount();
    return m_pkCacheUnit->GetFormationUnitCount();
}

// Linux XP2 RVA 0x2c93bc0
int Unit::GetFuelStrengthReductionModifier() const {
    if (m_pkUnit) return m_pkUnit->GetCombatModifiers().GetFuelStrengthReductionModifier();
    return 0;
}

// Linux XP2 RVA 0x2c93920
GameCore::GreatPersonIndividualTypes Unit::GetGreatPersonIndividualType() const {
    if (m_pkUnit) return m_pkUnit->GetGreatPerson().GetIndividual();
    return m_pkCacheUnit->GetGreatPerson().GetIndividual();
}

// Linux XP2 RVA 0x2c93840
uint Unit::GetID() const {
    if (m_pkUnit) return m_pkUnit->GetID();
    return m_pkCacheUnit->GetID();
}

// Linux XP2 RVA 0x2c938d0
GameCore::PlotCoord Unit::GetLocation() const {
    if (m_pkUnit) return m_pkUnit->GetLocation();
    return m_pkCacheUnit->GetLocation();
}

// Linux XP2 RVA 0x2c938b0
GameCore::PlayerTypes Unit::GetOwner() const {
    if (m_pkUnit) return m_pkUnit->GetOwner();
    return m_pkCacheUnit->GetOwner();
}

// Linux XP2 RVA 0x2c939b0
bool Unit::IsDead() const {
    if (m_pkUnit) return m_pkUnit->IsDead();
    return m_pkCacheUnit->IsDead();
}

// Linux XP2 RVA 0x2c939d0
bool Unit::IsDelayedDeath() const {
    if (m_pkUnit) return m_pkUnit->IsDelayedDeath();
    return m_pkCacheUnit->IsDelayedDeath();
}

// Linux XP2 RVA 0x2c93a10
bool Unit::IsEmbarked() const {
    if (m_pkUnit) return m_pkUnit->IsEmbarked();
    return m_pkCacheUnit->IsEmbarked();
}

// Linux XP2 RVA 0x2c939f0
bool Unit::IsReadyToSelect() const {
    if (m_pkUnit) return m_pkUnit->IsReadyToSelect();
    return m_pkCacheUnit->IsReadyToSelect();
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c93860
GameCore::Player::UnitID Unit::GetComponentID() const {
    if (m_pkUnit) return m_pkUnit->GetComponentID();
    return m_pkCacheUnit->GetComponentID();
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c93be0
GameCore::Unit::Operations::Types::TypeHash Unit::GetOperationType() const {
    if (m_pkUnit) {
        auto& operationQueue = m_pkUnit->GetOperationQueue();
        if (operationQueue.GetSize() != 0) {
            auto& value = GameCore::Unit::Operations::Manager::Get();
            auto* handler = value.GetHandler(operationQueue.Front()->eOperation);
            if (handler) return static_cast<GameCore::Unit::Operations::Types::TypeHash>(handler->GetHash());
            return static_cast<GameCore::Unit::Operations::Types::TypeHash>(0);
        }
        return static_cast<GameCore::Unit::Operations::Types::TypeHash>(0);
    }
    return static_cast<GameCore::Unit::Operations::Types::TypeHash>(0);
}

// Linux XP2 RVA 0x2c93890
GameCore::UnitTypes Unit::GetType() const {
    if (m_pkUnit) return m_pkUnit->GetType();
    return m_pkCacheUnit->GetType();
}

// Linux XP2 RVA 0x2c93990
bool Unit::IsCombat() const {
    if (m_pkUnit) return m_pkUnit->IsCombat();
    return m_pkCacheUnit->IsCombat();
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c93a30
GameCore::Interfaces::IUnitExperience1 * Unit::GetExperience() {
    if (m_pkUnit != nullptr) return new GameCore::Exports::UnitExperience(&m_pkUnit->m_kExperience.edit());
    return nullptr;
}

// Linux XP2 RVA 0x2c93cb0
void Unit::Push(lua_State * L) const {
    GameCore::Cache::Lua::IUnit::Push(L, const_cast<GameCore::Cache::Unit::Instance *>(m_pkCacheUnit));
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c93910
GameCore::CultureTypes Unit::GetCulture() const {
    return static_cast<GameCore::CultureTypes>(-1);
}

// Linux XP2 RVA 0x2c93900
GameCore::GenderTypes Unit::GetGender() const {
    return static_cast<GameCore::GenderTypes>(-1);
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c93c40
void Unit::GetOperationParams(::Data::TypedVariantMap & kParams) const {
    if (m_pkUnit) {
        auto& operationQueue = m_pkUnit->GetOperationQueue();
        if (operationQueue.GetSize() != 0) {
            auto* front = operationQueue.Front();
            if (front && front->pkParameters) front->pkParameters->Write(kParams);
        }
    }
}

} // namespace GameCore::Exports
