#pragma once
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Reconstruction/src/AutoVariable/ToString.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribeName.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Signals.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/FormationAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe_ExtraUnit.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe.parts/BarbarianTribe.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe_MapCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe_MapConditionSet.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianAttackForce.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribeName.parts/BarbarianTribeName.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.parts/WeightedVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.parts/Type.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "CivTech/Libs/String/Common/String_Base.h"
inline ::Data::TypedVariantMap & GameCore::Barbarian::Instance::EditDynamicProperties() { return m_kProperties; }
inline void GameCore::Barbarian::Instance::SetAlive(bool value) { this->m_living = value; }
namespace GameCore::Barbarian {
inline PlotCoord Instance::GetCampLocation() const {
    return m_campLocation;
}
}
namespace GameCore::Barbarian {
inline void Instance::SetRampageTarget(PlayerTypes ePlayer) {
    if (m_rampageTarget != ePlayer) m_rampageTarget = ePlayer;
}
}
namespace GameCore::Barbarian {
#ifdef _MSC_VER
__declspec(noinline)
#endif
inline BarbarianTribeTypes Instance::GetTribeType() const {
    const auto* name = Definitions::GetBarbarianTribeNameDefinitions().At(uint(m_tribeName));
    if (!name) return BarbarianTribeTypes(-1);
    const auto* type = name->GetTribeTypeReference();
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
#ifdef _MSC_VER
__declspec(noinline)
#endif
inline int Instance::GetConversionPercent() const {
    const auto& manager = Manager::Get();
    if (manager.GetClansManager().IsActive()) {
        const int threshold = manager.GetClansManager().GetConversionPointThreshold();
        if (threshold > 0) return int(unsigned(m_iConversionPoints) * 100u) / threshold;
    }
    return 0;
}
}
namespace GameCore::Barbarian {
#ifdef _MSC_VER
__declspec(noinline)
#endif
inline int Instance::GetPlayerBribeTurnsRemaining(PlayerTypes ePlayer) const {
    if (ePlayer == PlayerTypes::NO_PLAYER) return 0;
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
    if (eForPlayer == PlayerTypes::NO_PLAYER) return aResults;
    const auto* player = Player::Manager::GetInstance().GetValidPlayer(eForPlayer);
    if (!player) return aResults;
    const auto& diplomacy = player->GetDiplomacy();
    for (const auto& target : m_aInciteTargets) {
        if (target.m_Element == eForPlayer) continue;
        if (!diplomacy.HasMet(target.m_Element)) continue;
        aResults.push_back(target.m_Element, target.m_iWeight);
    }
    return aResults;
}
}
namespace GameCore::Barbarian {
inline const eastl::vector<TechTypes, eastl::allocator> Instance::GetStolenTechs() const {
    return m_clanTechs;
}
}
inline void GameCore::Barbarian::Instance::InitializeSignals() {
}
namespace GameCore::Barbarian {
inline const Utilities::WeightedVector<PlayerTypes, 1> Instance::GetInciteTargets() const {
    return m_aInciteTargets;
}
}
namespace GameCore::Barbarian {
inline bool Instance::IsConversionEnabled() const {
    return m_iConversionPoints >= 0;
}
}
namespace GameCore::Barbarian {
inline void Instance::ResetRaidScore() {
    m_raidingScore = 0;
}
}
namespace GameCore::Barbarian {
inline bool Instance::CreateBonusUnits(const PlotCoord & location, int range) {
    const auto* name = Definitions::GetBarbarianTribeNameDefinitions().At(uint(m_tribeName));
    const auto index = name->GetTribeTypeReference()->GetCollectionIndex();
    const auto* tribe = Definitions::GetBarbarianTribeDefinitions().At(index);
    unsigned count = 0;
    for (const auto* extra : Definitions::GetBarbarianTribe_ExtraUnitDefinitions()) {
        if (extra->GetTribeTypeHash() == tribe->GetTribeTypeHash())
            count += CreateUnits(extra->GetUnitType(), location, range, extra->GetNumber(), true).size();
    }
    return count != 0;
}
}
namespace GameCore::Barbarian {
inline void Instance::SetHasClanTech(TechTypes eTech, bool bAdd) {
    if (bAdd) {
        if (!HasClanTech(eTech)) m_clanTechs.push_back(eTech);
    } else {
        for (auto it = m_clanTechs.rbegin(); it != m_clanTechs.rend(); it++)
            if (*it == eTech) m_clanTechs.erase(it);
    }
}
}
namespace GameCore::Barbarian {
inline void Instance::SetConversionPoints(int iValue) {
    if (!IsConversionEnabled()) return;
    const int delta = int(unsigned(iValue) - unsigned(m_iConversionPoints));
    m_iConversionPoints = iValue;
    Context::Globals::GetGame()->GetSignals().OnBarbarianTribeConversionPointsChanged.Dispatch(this, delta);
}
}
namespace GameCore::Barbarian {
inline void Instance::AddInciteTarget(PlayerTypes ePlayer) {
    auto it = m_aInciteTargets.begin();
    const auto end = m_aInciteTargets.end();
    for (; it != end; ++it) {
        if (it->m_Element == ePlayer) break;
    }
    if (it == end) m_aInciteTargets.push_back(ePlayer, 1);
    else ++it->m_iWeight;
    m_aInciteTargets.StableSortItems();
}
}
namespace GameCore::Barbarian {
inline UnitTypes Instance::FindBestAvailableUnit(const char * pTag) const {
    const auto* tags = Context::Globals::GetTags();
    const auto& manager = Manager::Get();
    GetTribeType();
    auto best = UnitTypes(-1);
    int strength = 0;
    if (!pTag) return best;
    const auto& definitions = Definitions::GetUnitDefinitions();
    auto unit = definitions.begin();
    const auto end = definitions.end();
    for (; unit != end; ++unit) {
        if (!tags->HasTag((*unit)->GetTypeHash(), pTag)) continue;
        const auto type = UnitTypes((*unit)->GetCollectionIndex());
        bool eligible = manager.CanTribeTrainUnitNow(m_tribeIndex, type);
        if (manager.GetClansManager().IsActive())
            eligible |= manager.GetClansManager().CanTribeTrainUnit(this, type);
        if (eligible && (int(best) == -1 || (*unit)->GetCombat() > strength)) {
            strength = (*unit)->GetCombat();
            best = type;
        }
    }
    return best;
}
}
namespace GameCore::Barbarian {
inline const City::Instance * Instance::GetNearestPlayerCity(int iMaxDistance, PlayerTypes eOwner) const {
    const City::Instance * nearest = nullptr;
    int bestDistance = iMaxDistance + 1;
    auto cityId = m_scoutedCities.begin();
    const auto scoutedEnd = m_scoutedCities.end();
    for (; cityId != scoutedEnd; ++cityId) {
        Player::ComponentID id(*cityId);
        if (eOwner != PlayerTypes(-1) && id.GetOwner() != eOwner) continue;
        const auto * city = City::CManager::GetCity(id);
        if (!city) continue;
        const int distance = Context::Globals::GetMap()->GetPlotDistance(city->GetLocation(), m_campLocation);
        if (distance < bestDistance) {
            nearest = City::CManager::GetCity(city->GetComponentID());
            bestDistance = distance;
        }
    }
    auto raidedCityId = m_raidedCities.begin();
    const auto raidedEnd = m_raidedCities.end();
    for (; raidedCityId != raidedEnd; ++raidedCityId) {
        Player::ComponentID id(*raidedCityId);
        if (eOwner != PlayerTypes(-1) && id.GetOwner() != eOwner) continue;
        const auto * city = City::CManager::GetCity(id);
        if (!city) continue;
        const int distance = Context::Globals::GetMap()->GetPlotDistance(city->GetLocation(), m_campLocation);
        if (distance < bestDistance) {
            nearest = City::CManager::GetCity(city->GetComponentID());
            bestDistance = distance;
        }
    }
    if (nearest) return nearest;
    return Rules::Cities::Shared::Instance::GetNearestPlayerCity(eOwner, m_campLocation, iMaxDistance);
}
}
