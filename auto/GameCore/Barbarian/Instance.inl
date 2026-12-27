#pragma once
#include "GameCore/Barbarian/Instance.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Rules/Cities/Instance.hpp"
#include "GameCore/Barbarian/Instance.inl"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "AutoVariable/ToString.inl"
#include "GameCore/Definition/BarbarianTribeName.hpp"
#include "GameCore/Game/Signals.inl"
#include "RecycledIDContainer.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Barbarian/Manager.inl"
#include "GameCore/Unit/FormationAccess.inl"
#include "GameCore/Definition/Unit.inl"
#include "Types/Vector.inl"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Definition/BarbarianTribe_ExtraUnit.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/Control/UnitEvaluator.hpp"
#include "GameCore/AI/Governors.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/RegionEvaluator.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/BarbarianTribe.inl"
#include "GameCore/Definition/BarbarianTribe_MapCondition.hpp"
#include "GameCore/Definition/BarbarianTribe_MapConditionSet.hpp"
#include "GameCore/Definition/Difficulty.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/ImprovementInitializationParameters.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Message/ISignal.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Utilities/WeightedVector.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Definition/BarbarianAttackForce.hpp"
#include "GameCore/Definition/BarbarianTribeName.inl"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Unit/IInstance.inl"
#include "GameCore/Utilities/WeightedVector.inl"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "GameCore/Unit/Placement.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/Message/Functions.inl"
#include "GameCore/Utilities/Functions.hpp"
#include "Localization/Functions.hpp"
#include "String/Functions.hpp"
inline ::Data::TypedVariantMap & GameCore::Barbarian::Instance::EditDynamicProperties() { return m_kProperties; }
inline void GameCore::Barbarian::Instance::SetAlive(bool value) { this->m_living = value; }
namespace GameCore::Barbarian {
inline PlotCoord Instance::GetCampLocation() const {
    return m_campLocation;
}
}
namespace GameCore::Barbarian {
inline const Instance::ClanPlayerStats & Instance::GetStats(PlayerTypes ePlayer) const {
    return m_aClanPlayerStats[uint(ePlayer)];
}
}
namespace GameCore::Barbarian {
inline Instance::ClanPlayerStats & Instance::EditStats(PlayerTypes ePlayer) {
    return m_aClanPlayerStats[uint(ePlayer)];
}
}
namespace GameCore::Barbarian {
inline void Instance::SetRampageTarget(PlayerTypes ePlayer) {
    if (m_rampageTarget != ePlayer) m_rampageTarget = ePlayer;
}
}
namespace GameCore::Barbarian {
inline void Instance::Reset() {
    auto& trees = m_player->GetBehaviorTreeManager();
    trees.RemoveTree(m_scoutingBehaviorTree);
    m_scoutingBehaviorTree = IDType(-1);
    trees.RemoveTree(m_raidingBehaviorTree);
    m_raidingBehaviorTree = IDType(-1);
    trees.RemoveTree(m_cityAttackBehaviorTree);
    m_cityAttackBehaviorTree = IDType(-1);
    m_aPlayerBribeTurnsRemaining.clear();
    m_aPlayerBribeTurnsRemaining.resize(64);
    m_aClanPlayerStats.clear();
    m_aClanPlayerStats.resize(64);
    m_aInciteTargets.clear();
    m_iLocalFoodYield = 0;
}
}
namespace GameCore::Barbarian {
inline const Definition::BarbarianTribeName * Instance::GetTribeNameReference() const {
    if (int(m_tribeName) == -1) return nullptr;
    return Definitions::GetBarbarianTribeNameDefinitions().At(uint(m_tribeName));
}
}
namespace GameCore::Barbarian {
inline BarbarianTribeTypes Instance::GetTribeType() const {
    const auto* name = Definitions::GetBarbarianTribeNameDefinitions().At(uint(m_tribeName));
    const auto* type = name ? name->GetTribeTypeReference() : nullptr;
    return type ? BarbarianTribeTypes(type->GetCollectionIndex()) : BarbarianTribeTypes(-1);
}
}
namespace GameCore::Barbarian {
inline bool Instance::HasClanTech(TechTypes eTech) const {
    for (auto tech : m_clanTechs)
        if (tech == eTech) return true;
    return false;
}
}
namespace GameCore::Barbarian {
inline void Instance::StealTech(TechTypes eTech) {
    if (HasClanTech(eTech)) return;
    SetHasClanTech(eTech, true);
    m_iTechStealTurnsCooldown = Context::Globals::GetGame()->GetCurrentGameTurn();
    Context::Globals::GetGame()->GetSignals().OnBarbarianTribeStoleTech.Dispatch(this, eTech);
}
}
namespace GameCore::Barbarian {
inline void Instance::SetConversionEnabled(bool bEnable) {
    const bool bWasEnabled = IsConversionEnabled();
    if (bEnable) {
        if (bWasEnabled) return;
        m_iConversionPoints = 0;
        Reporting::Event::Send(Reporting::Event::Type(0x085098ebu), m_campLocation, m_tribeIndex);
    } else if (bWasEnabled) {
        m_iConversionPoints = -1;
        Reporting::Event::Send(Reporting::Event::Type(0xb0c7744cu), m_campLocation, m_tribeIndex);
    }
}
}
namespace GameCore::Barbarian {
inline void Instance::ChangeConversionPoints(int iDelta) {
    if (!IsConversionEnabled()) return;
    const int next = int(unsigned(m_iConversionPoints) + unsigned(iDelta));
    SetConversionPoints(next < 0 ? 0 : next);
}
}
namespace GameCore::Barbarian {
inline int Instance::GetConversionPercent() const {
    const auto& manager = Manager::Get();
    if (!manager.GetClansManager().IsActive()) return 0;
    const int threshold = manager.GetClansManager().GetConversionPointThreshold();
    return threshold > 0 ? int(unsigned(m_iConversionPoints) * 100u) / threshold : 0;
}
}
namespace GameCore::Barbarian {
inline int Instance::GetPlayerBribeTurnsRemaining(PlayerTypes ePlayer) const {
    const int index = int(ePlayer);
    if (index < 0 || index >= int(m_aPlayerBribeTurnsRemaining.size())) return 0;
    return m_aPlayerBribeTurnsRemaining[index];
}
}
namespace GameCore::Barbarian {
inline void Instance::SetPlayerBribeTurnsRemaining(PlayerTypes ePlayer, int iTurns) {
    const int index = int(ePlayer);
    if (index < 0 || index >= int(m_aPlayerBribeTurnsRemaining.size())) return;
    m_aPlayerBribeTurnsRemaining[index] = iTurns < 0 ? 0 : iTurns;
    if (m_aPlayerBribeTurnsRemaining[index] <= 0) return;
    auto& trees = m_player->GetBehaviorTreeManager();
    if (GetRaidingTarget() == ePlayer) {
        trees.RemoveTree(m_raidingBehaviorTree);
        m_raidingBehaviorTree = IDType(-1);
    }
    if (GetAttackTarget() == ePlayer) {
        trees.RemoveTree(m_cityAttackBehaviorTree);
        m_cityAttackBehaviorTree = IDType(-1);
    }
}
}
namespace GameCore::Barbarian {
inline void Instance::ChangePlayerBribeTurnsRemaining(PlayerTypes ePlayer, int iDelta) {
    const int index = int(ePlayer);
    if (index < 0 || index >= int(m_aPlayerBribeTurnsRemaining.size())) return;
    const int next = int(unsigned(m_aPlayerBribeTurnsRemaining[index]) + unsigned(iDelta));
    SetPlayerBribeTurnsRemaining(ePlayer, next < 0 ? 0 : next);
}
}
namespace GameCore::Barbarian {
inline PlayerTypes Instance::GetRaidingTarget() const {
    const auto& trees = m_player->GetBehaviorTreeManager();
    if (m_raidingBehaviorTree == IDType(-1)) return PlayerTypes::NO_PLAYER;
    const auto* tree = trees.FindById(m_raidingBehaviorTree);
    if (!tree) return PlayerTypes::NO_PLAYER;
    return tree->GetTrigger().City ? tree->GetTrigger().City->GetOwner() : tree->GetTrigger().CityId.GetOwner();
}
}
namespace GameCore::Barbarian {
inline PlayerTypes Instance::GetAttackTarget() const {
    const auto& trees = m_player->GetBehaviorTreeManager();
    if (m_cityAttackBehaviorTree == IDType(-1)) return PlayerTypes::NO_PLAYER;
    const auto* tree = trees.FindById(m_cityAttackBehaviorTree);
    if (!tree) return PlayerTypes::NO_PLAYER;
    return tree->GetTrigger().City ? tree->GetTrigger().City->GetOwner() : tree->GetTrigger().CityId.GetOwner();
}
}
namespace GameCore::Barbarian {
inline const Utilities::WeightedVector<PlayerTypes, 1> Instance::GetAvailableInciteTargetsForPlayer(PlayerTypes eForPlayer) const {
    Utilities::WeightedVector<PlayerTypes, 1> aResults;
    if (eForPlayer != PlayerTypes::NO_PLAYER) {
        const Player::Instance * const pkPlayer = Player::Manager::GetInstance().GetValidPlayer(eForPlayer);
        if (pkPlayer) {
            const Player::Diplomacy & kPlayerDiplo = pkPlayer->GetDiplomacy();
            for (const auto & itr : m_aInciteTargets) {
                const PlayerTypes eTargetPlayer = itr.m_Element;
                if (eTargetPlayer == eForPlayer) continue;
                if (!kPlayerDiplo.HasMet(eTargetPlayer)) continue;
                aResults.push_back(itr.m_Element, itr.m_iWeight);
            }
        }
    }
    return aResults;
}
}
namespace GameCore::Barbarian {
inline PlayerTypes Instance::SelectInciteTarget(PlayerTypes eByPlayer) const {
    const auto & kTargetsForPlayer = GetAvailableInciteTargetsForPlayer(eByPlayer);
    const auto first = kTargetsForPlayer.begin();
    if (first != kTargetsForPlayer.end()) return first->m_Element;
    return PlayerTypes::NO_PLAYER;
}
}
namespace GameCore::Barbarian {
inline const eastl::vector<TechTypes, eastl::allocator> Instance::GetStolenTechs() const {
    return m_clanTechs;
}
}
namespace GameCore::Barbarian {
inline Unit::Instance * Instance::FindFirstRansomUnit(PlayerTypes ePlayer) const {
    for (Unit::Instance & unit : m_player->EditUnits()) {
        if (unit.GetBarbarianTribeIndex() != m_tribeIndex) continue;
        if (unit.IsDead() || unit.IsDelayedDeath() || unit.IsCombat()) continue;
        if (unit.GetOriginalOwner() == ePlayer) return &unit;
    }
    return nullptr;
}
}
