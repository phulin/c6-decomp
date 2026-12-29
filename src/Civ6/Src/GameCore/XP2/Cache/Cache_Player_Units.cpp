#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.parts/InstanceID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceID.inl"
#include "Reconstruction/inc/GameCore/Player/Functions.hpp"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Reconstruction/inc/GameCore/Cache/Game/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_EventStream.h"
#include "Reconstruction/inc/GameCore/Cache/Context/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Cache/ReflectedIDContainer.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Ability_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Archaeology_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Experience_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_GreatPerson_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_RockBand_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Trade_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Ability.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.parts/InstanceOwner.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_Movement_PlotList.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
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
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Player_Reflection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Units.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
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
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceType.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceCoordinates.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/FormationAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/GreatPersonAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/BarbarianTribeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/BuildCharges.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/IgnoreRivers.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/ReligionInitiation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/PlunderFaith.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/ReligionHealCharges.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/AttackRangeModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/CombatModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/Espionage.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/HealthModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/HealthReligionModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/MovementModifiers.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Node.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Operation.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/PreOperationState.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.inl"

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27f31e0
Units::Units(GameCore::Cache::Player::Instance * pkParent)
    : m_pkParent(pkParent) {}

// Linux XP2 RVA 0x27f32a0
void Units::Uninitialize() {
    m_kUnits.Clear();
}

// Linux XP2 RVA 0x27f3960
GameCore::Cache::Unit::Instance * Units::Find(GameCore::IDType id) const {
    return m_kUnits.Find(id);
}

// Linux XP2 RVA 0x27f3a30
GameCore::Cache::Unit::Instance * Units::GetFirstReadyUnit() const {
    for (auto it = m_kUnits.Begin(); it != m_kUnits.End(); ++it)
        if ((*it).IsReadyToSelect()) return &*it;
    return nullptr;
}

Units::~Units() = default;
}

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27f3ad0
GameCore::Cache::Unit::Instance * Units::GetNextExtractingArchaeologist() const {
    return Find(GameCore::Context::Globals::GetPlayer(m_pkParent->GetID()).GetUnits().GetNextExtractingArchaeologistID());
}

// Linux XP2 RVA 0x27f3500
void Units::Update(const GameCore::Cache::Unit::EventStream::Entry & kEventEntry, bool bUpdateChildObjects) {
    if (kEventEntry.m_eCommand != static_cast<GameCore::Cache::Unit::EventStream::Command>(2)) {
        if (kEventEntry.m_eCommand != static_cast<GameCore::Cache::Unit::EventStream::Command>(1)) {
            if (kEventEntry.m_eCommand == static_cast<GameCore::Cache::Unit::EventStream::Command>(0)) {
                auto* addAt = m_kUnits.AddAt(kEventEntry.m_kConstants.m_id);
                addAt->Update(kEventEntry, bUpdateChildObjects);
                if (addAt->GetLocation().IsValid()) {
                    auto& units = GameCore::Cache::Context::EditMap().EditUnits();
                    if (kEventEntry.m_uiMapLayer != 0xffffffff) {
                        units.AddUnit(addAt->GetComponentID(), addAt->GetLocation(), kEventEntry.m_uiMapLayer);
                        return;
                    }
                    return;
                }
                return;
            }
            return;
        }
        auto* value = m_kUnits.Find(kEventEntry.m_kConstants.m_id);
        if (value && value->GetLocation().IsValid()) {
            auto& units2 = GameCore::Cache::Context::EditMap().EditUnits();
            units2.RemoveUnit(value->GetComponentID(), value->GetLocation(), 0xffffffff);
        }
        m_kUnits.Remove(kEventEntry.m_kConstants.m_id);
        return;
    }
    auto* value2 = m_kUnits.Find(kEventEntry.m_kConstants.m_id);
    if (value2) {
        auto location = value2->GetLocation();
        value2->Update(kEventEntry, bUpdateChildObjects);
        if (location != value2->GetLocation()) {
            auto& units3 = GameCore::Cache::Context::EditMap().EditUnits();
            const auto removeUnit = units3.RemoveUnit(value2->GetComponentID(), location, 0xffffffff);
            if (removeUnit != 0xffffffff) units3.AddUnit(value2->GetComponentID(), value2->GetLocation(), removeUnit);
        }
    }
}

// Linux XP2 RVA 0x27f3800
void Units::Update(const GameCore::Cache::UnitRockBand::EventStream::Entry & kEventEntry, bool bUpdateChildObjects) {
    auto* value = m_kUnits.Find(kEventEntry.m_id);
    if (value) value->Update(kEventEntry, bUpdateChildObjects);
}

// Linux XP2 RVA 0x27f3840
void Units::Update(const GameCore::Cache::UnitTrade::EventStream::Entry & kEventEntry, bool bUpdateChildObjects) {
    auto* value = m_kUnits.Find(kEventEntry.m_id);
    if (value) value->Update(kEventEntry, bUpdateChildObjects);
}

// Linux XP2 RVA 0x27f3740
void Units::Update(const GameCore::Cache::UnitArchaeology::EventStream::Entry & kEventEntry, bool bUpdateChildObjects) {
    auto* value = m_kUnits.Find(kEventEntry.m_id);
    if (value) value->Update(kEventEntry, bUpdateChildObjects);
}

// Linux XP2 RVA 0x27f3780
void Units::Update(const GameCore::Cache::UnitExperience::EventStream::Entry & kEventEntry, bool bUpdateChildObjects) {
    auto* value = m_kUnits.Find(kEventEntry.m_id);
    if (value) value->Update(kEventEntry, bUpdateChildObjects);
}

// Linux XP2 RVA 0x27f37c0
void Units::Update(const GameCore::Cache::UnitGreatPerson::EventStream::Entry & kEventEntry, bool bUpdateChildObjects) {
    auto* value = m_kUnits.Find(kEventEntry.m_id);
    if (value) value->Update(kEventEntry, bUpdateChildObjects);
}

// Linux XP2 RVA 0x27f3880
void Units::Update(const GameCore::Cache::UnitAbility::EventStream::Entry & kEventEntry, bool bUpdateChildObjects) {
    auto* value = m_kUnits.Find(kEventEntry.m_id);
    if (value) value->Update(kEventEntry, bUpdateChildObjects);
}

// Linux XP2 RVA 0x27f3200
void Units::Initialize(const GameCore::Player::Units* pkSource, bool bInitializeChildObjects) {
    const auto itEnd = pkSource->End();
    for (auto it = pkSource->Begin(); it != itEnd; ++it) {
        const auto& kUnit = *it;
        m_kUnits.AddAt(kUnit.GetID())->Initialize(&kUnit, bInitializeChildObjects);
    }
}

} // namespace GameCore::Cache::Player

#ifdef _MSC_VER

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27f32b0
void Units::Update(const GameCore::Player::Units* pkPlayerUnits, bool bUpdateChildObjects, bool bSyncCheck) {
    ::Types::Vector<unsigned int, ::Types::LinearAlloc::DefaultInline<unsigned int, 256, 1, 0>> kPresent;
    const auto itEnd = pkPlayerUnits->End();
    auto it = pkPlayerUnits->Begin();
    for (; it != itEnd; ++it) {
        const auto& kUnit = *it;
        if (kUnit.IsDelayedDeath()) continue;
        kPresent.push_back(kUnit.GetID());
        auto* pkCached = m_kUnits.AddAt(kUnit.GetID());
        pkCached->Update(&kUnit, bUpdateChildObjects, bSyncCheck);
    }

    ::Types::Vector<unsigned int, ::Types::LinearAlloc::DefaultInline<unsigned int, 256, 1, 0>> kGone;
    for (auto itCached = m_kUnits.Begin(); itCached != m_kUnits.End(); ++itCached) {
        const unsigned int uiID = (*itCached).GetID();
        auto itFound = kPresent.begin();
        for (; itFound != kPresent.end(); ++itFound)
            if (*itFound == uiID) break;
        if (itFound == kPresent.end()) kGone.push_back(uiID);
    }
    for (auto itGone = kGone.begin(); itGone != kGone.end(); ++itGone) m_kUnits.Remove(*itGone);
}

void Units::Update(const Game::EventStream::GamePauseEntry& entry, bool updateChildren) {
    for (auto it = m_kUnits.Begin(); it != m_kUnits.End(); ++it)
        (*it).Update(entry, updateChildren);
}

} // namespace GameCore::Cache::Player
#endif

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27f3970
uint Units::GetUnitIDs(GameCore::Cache::Player::Units::UnitIDArray & kIDs) const {
    kIDs.clear();
    if (m_kUnits.Size()) {
        for (auto it = m_kUnits.Begin(); it != m_kUnits.End(); ++it)
            kIDs.push_back((*it).GetID());
    }
    return kIDs.size();
}

// Linux XP2 RVA 0x27f3b00
void Units::Remove(uint uiID) {
    m_kUnits.Remove(uiID);
}

} // namespace GameCore::Cache::Player
