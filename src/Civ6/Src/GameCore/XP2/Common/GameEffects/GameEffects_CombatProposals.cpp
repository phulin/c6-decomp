#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ModifierSystem.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_ProposedCombat.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/InstanceLocation.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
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
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceType.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceComponentID.inl"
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
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.parts/CaptureCombat.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/ConstHashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTable.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/UnitID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/AttackRangeModifiers.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.parts/CombatProposals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.parts/ProposedCombat.auto.inl"
#include <algorithm>
#include <utility>
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ContinentAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/GeographyAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/FeatureAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/LandmassAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RiverAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ImprovementOwner.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/TerrainAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/UnitCount.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RouteType.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"

// Linux XP2 RVA 0x2328730
void GameEffects::CombatProposals::ForgetAllCombat() {
    GameEffects::ModifierObjectReferenceList objects(std::move(m_Objects));
    m_Handles.clear();
    m_Objects.clear();
    for (auto & object : objects)
        m_GameEffects.GetModifierSystem().ObjectDestroyed(object);
}

// Linux XP2 RVA 0x2341590
GameCore::Message::Handle GameEffects::CombatProposals::WhenPlayerCombatProposed(
    GameCore::PlayerTypes ePlayer,
    std::function<void (const std::shared_ptr<GameEffects::IModifierObject> &)> func) {
    auto handle = m_PlayerCombatProposedSignals[ePlayer].Subscribe(func);
    for (auto it = m_PlayerCombatProposedSignals.begin(); it != m_PlayerCombatProposedSignals.end();) {
        if (it->second.GetSubscriptionCount() == 0)
            it = m_PlayerCombatProposedSignals.erase(it);
        else
            ++it;
    }
    return handle;
}

// Linux XP2 RVA 0x2343600
GameCore::Message::Handle GameEffects::CombatProposals::WhenUnitCombatProposed(
    GameCore::Player::ComponentID unitId,
    std::function<void (const std::shared_ptr<GameEffects::IModifierObject> &)> func) {
    auto handle = m_UnitCombatProposedSignals[unitId].Subscribe(func);
    for (auto it = m_UnitCombatProposedSignals.begin(); it != m_UnitCombatProposedSignals.end();) {
        if (it->second.GetSubscriptionCount() == 0)
            it = m_UnitCombatProposedSignals.erase(it);
        else
            ++it;
    }
    return handle;
}

// Linux XP2 RVA 0x23ca1a0
GameEffects::CombatProposals::CombatProposals(GameEffects::Instance & gameEffects)
    : m_GameEffects(gameEffects),
      m_Counter(0),
      m_CombatProposedEvent(),
      m_PlayerCombatProposedSignals(),
      m_UnitCombatProposedSignals(),
      m_PlayerCombatProposedRouterHandle(),
      m_UnitCombatProposedRouterHandle(),
      m_Handles(),
      m_Objects() {
    m_PlayerCombatProposedRouterHandle = m_CombatProposedEvent.Subscribe(
        // Linux XP2 RVA 0x2419690
        [this](const std::shared_ptr<GameEffects::IModifierObject> & object) {
            auto * interface = object->QueryInterface<GameEffects::IProposedCombatInterface>();
            if (!interface) return;
            const auto * combat = interface->GetCombat();
            if (!combat) return;

            const auto attacker = combat->AttackingUnit
                ? combat->AttackingUnit->GetOwner()
                : combat->AttackingDistrict
                    ? combat->AttackingDistrict->GetOwner()
                    : static_cast<GameCore::PlayerTypes>(-1);
            const auto defender = combat->DefendingUnit
                ? combat->DefendingUnit->GetOwner()
                : combat->DefendingDistrict
                    ? combat->DefendingDistrict->GetOwner()
                    : static_cast<GameCore::PlayerTypes>(-1);

            if (static_cast<int>(attacker) != -1) {
                auto it = m_PlayerCombatProposedSignals.find(attacker);
                if (it != m_PlayerCombatProposedSignals.end())
                    it->second.Dispatch(object);
            }
            if (static_cast<int>(defender) != -1 && attacker != defender) {
                auto it = m_PlayerCombatProposedSignals.find(defender);
                if (it != m_PlayerCombatProposedSignals.end())
                    it->second.Dispatch(object);
            }
        });
    m_UnitCombatProposedRouterHandle = m_CombatProposedEvent.Subscribe(
        // Linux XP2 RVA 0x2419860
        [this](const std::shared_ptr<GameEffects::IModifierObject> & object) {
            auto * interface = object->QueryInterface<GameEffects::IProposedCombatInterface>();
            if (!interface) return;
            const auto * combat = interface->GetCombat();
            if (!combat) return;

            GameCore::Player::ComponentID attacker = combat->AttackingUnit
                ? GameCore::Player::ComponentID(combat->AttackingUnit->GetComponentID())
                : GameCore::Player::ComponentID();
            GameCore::Player::ComponentID defender = combat->DefendingUnit
                ? GameCore::Player::ComponentID(combat->DefendingUnit->GetComponentID())
                : GameCore::Player::ComponentID();

            if (attacker.IsValid()) {
                auto it = m_UnitCombatProposedSignals.find(attacker);
                if (it != m_UnitCombatProposedSignals.end())
                    it->second.Dispatch(object);
            }
            if (defender.IsValid() && attacker != defender) {
                auto it = m_UnitCombatProposedSignals.find(defender);
                if (it != m_UnitCombatProposedSignals.end())
                    it->second.Dispatch(object);
            }
        });
}

// Linux XP2 RVA 0x23ca3a0
GameEffects::CombatProposals::~CombatProposals() {
    m_PlayerCombatProposedRouterHandle.Unsubscribe();
    m_UnitCombatProposedRouterHandle.Unsubscribe();
    m_PlayerCombatProposedSignals.clear();
    m_UnitCombatProposedSignals.clear();
}

// Linux XP2 RVA 0x23ca480
GameEffects::CombatProposals::Handle GameEffects::CombatProposals::ProposeCombat(
    const GameEffects::ProposedCombat & combatToCopy) {
    GameEffects::ModifierObjectReference object;
    Handle handle = ++m_Counter;
    {
        GameEffects::Memory::Allocator<GameEffects::Objects::ProposedCombat> allocator;
        object = std::allocate_shared<GameEffects::Objects::ProposedCombat>(allocator, combatToCopy);
        object->SetInstanceId(handle);
        m_Handles.emplace_back(handle);
        m_Objects.emplace_back(object);
    }
    m_CombatProposedEvent.Dispatch(object);
    return handle;
}

// Linux XP2 RVA 0x23ca5d0
void GameEffects::CombatProposals::ForgetCombat(Handle handle) {
    GameEffects::ModifierObjectReference object;
    const auto count = m_Handles.size();
    for (size_t index = 0; index < count; ++index) {
        if (m_Handles[index] == handle) {
            object = m_Objects[index];
            m_Objects.erase(m_Objects.begin() + index);
        }
    }
    m_Handles.erase(std::remove(m_Handles.begin(), m_Handles.end(), handle), m_Handles.end());
    if (object)
        m_GameEffects.GetModifierSystem().ObjectDestroyed(object);
}

// Linux XP2 RVA 0x23ca7c0
GameEffects::ModifierReferenceList GameEffects::CombatProposals::GetModifiers(Handle handle) const {
    const auto count = m_Handles.size();
    for (size_t index = 0; index < count; ++index) {
        if (m_Handles[index] == handle)
            return m_GameEffects.GetModifierSystem().GetModifiersAffecting(m_Objects[index]);
    }
    GameEffects::ModifierReferenceList empty;
    return empty;
}

// Linux XP2 RVA 0x23ca8a0
const GameEffects::ProposedCombat * GameEffects::CombatProposals::GetCombatInfo(Handle handle) const {
    const auto count = m_Handles.size();
    for (size_t index = 0; index < count; ++index) {
        if (m_Handles[index] == handle) {
            const auto * interface = m_Objects[index]->QueryInterface<GameEffects::IProposedCombatInterface>();
            if (interface)
                return interface->GetCombat();
        }
    }
    return nullptr;
}

// Linux XP2 RVA 0x242ab40
GameEffects::ProposedCombat::PostCombatYield::PostCombatYield(
    GameCore::YieldTypes eYield, int iPercentDefeatedStrength,
    int iOnlyWhenDefeatedEarlierEraUnit, int iReligiousCombat)
    : m_eYield(eYield),
      m_iPercentDefeatedStrength(iPercentDefeatedStrength),
      m_bOnlyWhenDefeatedEarlierEraUnit(iOnlyWhenDefeatedEarlierEraUnit),
      m_bReligiousCombat(iReligiousCombat) {}

// Linux XP2 RVA 0x23ca920
GameEffects::ProposedCombat::ProposedCombat(
    const GameCore::Unit::Instance *attacker,
    const GameCore::Unit::Instance *defender,
    const GameCore::Map::Plot::Instance *plot,
    GameCore::CombatTypes combatType)
    : AttackingUnit(attacker),
      AttackingDistrict(nullptr),
      DefendingUnit(defender),
      DefendingDistrict(nullptr),
      Plot(plot),
      CombatType(combatType),
      AttackerStrengthModifier(0),
      DefenderStrengthModifier(0),
      bCanCaptureCombatUnits(false),
      eCaptureUnitType(static_cast<GameCore::UnitTypes>(-1)) {}

// Linux XP2 RVA 0x23ca990
GameEffects::ProposedCombat::ProposedCombat(
    const GameCore::District::Instance *attacker,
    const GameCore::Unit::Instance *defender,
    const GameCore::Map::Plot::Instance *plot,
    GameCore::CombatTypes combatType)
    : AttackingUnit(nullptr),
      AttackingDistrict(attacker),
      DefendingUnit(defender),
      DefendingDistrict(nullptr),
      Plot(plot),
      CombatType(combatType),
      AttackerStrengthModifier(0),
      DefenderStrengthModifier(0),
      bCanCaptureCombatUnits(false),
      eCaptureUnitType(static_cast<GameCore::UnitTypes>(-1)) {}

// Linux XP2 RVA 0x23caa00
GameEffects::ProposedCombat::ProposedCombat(
    const GameCore::Unit::Instance *attacker,
    const GameCore::District::Instance *defender,
    const GameCore::Map::Plot::Instance *plot,
    GameCore::CombatTypes combatType)
    : AttackingUnit(attacker),
      AttackingDistrict(nullptr),
      DefendingUnit(nullptr),
      DefendingDistrict(defender),
      Plot(plot),
      CombatType(combatType),
      AttackerStrengthModifier(0),
      DefenderStrengthModifier(0),
      bCanCaptureCombatUnits(false),
      eCaptureUnitType(static_cast<GameCore::UnitTypes>(-1)) {}

// Linux XP2 RVA 0x23caa70
GameEffects::ProposedCombat::ProposedCombat(
    const GameCore::Unit::Instance *attacker,
    const GameCore::Map::Plot::Instance *plot)
    : AttackingUnit(attacker),
      AttackingDistrict(nullptr),
      DefendingUnit(nullptr),
      DefendingDistrict(nullptr),
      Plot(plot),
      CombatType(static_cast<GameCore::CombatTypes>(0x61c414a2)),
      AttackerStrengthModifier(0),
      DefenderStrengthModifier(0),
      bCanCaptureCombatUnits(false),
      eCaptureUnitType(static_cast<GameCore::UnitTypes>(-1)) {}

// Linux XP2 RVA 0x23caae0
void GameEffects::ProposedCombat::AdjustOpponentStrengthModifier(
    GameCore::PlayerTypes ePlayer, int strength) {
    if (PlayerIsAttacking(ePlayer)) {
        DefenderStrengthModifier += strength;
    } else {
        AttackerStrengthModifier += strength;
    }
}

// Linux XP2 RVA 0x23508b0
void GameEffects::ProposedCombat::AdjustPlayerStrengthModifier(
    GameCore::PlayerTypes ePlayer, int strength) {
    if (PlayerIsAttacking(ePlayer)) {
        AttackerStrengthModifier += strength;
    } else {
        DefenderStrengthModifier += strength;
    }
}

// Linux XP2 RVA 0x236d660
bool GameEffects::ProposedCombat::PlayerIsAttacking(
    GameCore::PlayerTypes ePlayer) const {
    if (AttackingUnit != nullptr && AttackingUnit->GetOwner() == ePlayer) {
        return true;
    }
    if (AttackingDistrict != nullptr) return AttackingDistrict->GetOwner() == ePlayer;
    return false;
}

// Linux XP2 RVA 0x23416d0
bool GameEffects::ProposedCombat::HasPlayer(GameCore::PlayerTypes ePlayer) const {
    if (AttackingUnit != nullptr && AttackingUnit->GetOwner() == ePlayer) {
        return true;
    }
    if (AttackingDistrict != nullptr && AttackingDistrict->GetOwner() == ePlayer) {
        return true;
    }
    if (DefendingUnit != nullptr && DefendingUnit->GetOwner() == ePlayer) {
        return true;
    }
    if (DefendingDistrict != nullptr) return DefendingDistrict->GetOwner() == ePlayer;
    return false;
}

// Linux XP2 RVA 0x23cab00
const GameEffects::ProposedCombat::PostCombatYieldList &
GameEffects::ProposedCombat::GetPostCombatYields(GameCore::PlayerTypes ePlayer) const {
    if (PlayerIsAttacking(ePlayer)) return AttackerPostCombatYields;
    return DefenderPostCombatYields;
}

// Linux XP2 RVA 0x23cab20
void GameEffects::ProposedCombat::AddPostCombatYield(
    GameCore::PlayerTypes ePlayer, GameCore::YieldTypes eYield,
    int iPercentDefeatedStrength, bool bOnlyWhenDefeatedEarlierEraUnit,
    bool bReligiousCombat) {
    if (PlayerIsAttacking(ePlayer)) {
        AttackerPostCombatYields.push_back(PostCombatYield(
            eYield, iPercentDefeatedStrength, bOnlyWhenDefeatedEarlierEraUnit,
            bReligiousCombat));
    } else {
        DefenderPostCombatYields.push_back(PostCombatYield(
            eYield, iPercentDefeatedStrength, bOnlyWhenDefeatedEarlierEraUnit,
            bReligiousCombat));
    }
}
