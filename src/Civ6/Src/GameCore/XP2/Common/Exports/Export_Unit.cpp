#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_UnitExperience.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceComponentID.inl"
#include "Reconstruction/inc/GameCore/Player/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitOperations.h"
#include "Reconstruction/inc/GameCore/Unit/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceType.inl"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IUnit.h"
#include "Reconstruction/inc/GameCore/Cache/Lua/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Unit.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Ability.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IUnitExperience.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Unit_Reflection.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.parts/InstanceID.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.parts/InstanceOwner.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/EnvironmentalResistance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/ConductRaid.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/WallAttack.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/WMDBlastResistance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/DamageReduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/ForceRetreat.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/EspionageOperationEnd.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/EspionageEscape.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/EspionageEscaping.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/Espionage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/EspionageOperation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.inl"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceID.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceCoordinates.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/BarbarianTribeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/IgnoreRivers.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/ReligionInitiation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/PlunderFaith.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/ReligionHealCharges.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/ConstHashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTable.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Archaeology.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Experience.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IUnit.parts/IUnit1.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IUnit.parts/IUnit2.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IUnitExperience.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/UnitID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/AttackRangeModifiers.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/CombatModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/Espionage.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/HealthModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/HealthReligionModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/MovementModifiers.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Node.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Operation.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/PreOperationState.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.inl"
#include "Reconstruction/auto/Types/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_GreatPerson.inl"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Unit.inl"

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
        if (operationQueue.GetSize() > 0) {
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
        if (operationQueue.GetSize() > 0) {
            auto* front = operationQueue.Front();
            if (front && front->pkParameters) front->pkParameters->Write(kParams);
        }
    }
}

} // namespace GameCore::Exports
