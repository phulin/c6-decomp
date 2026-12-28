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
inline ::Types::Vector<Unit::Instance *, ::Types::LinearAlloc::Default<1, 0> > Instance::CreateUnits(
    const char * tag, const PlotCoord & location, int range, int numUnits, bool bUnitTypeNotTag) {
    UnitTypes bestUnit = static_cast<UnitTypes>(-1);
    DomainTypes domain;
    ::Types::Vector<Unit::Instance *, ::Types::LinearAlloc::Default<1, 0> > createdUnits;
    if (tag) {
        if (!bUnitTypeNotTag) {
            bestUnit = FindBestAvailableUnit(tag);
        } else {
            const auto * pUnit = Definitions::GetUnitDefinitions().Find(tag);
            if (pUnit) bestUnit = static_cast<UnitTypes>(pUnit->GetCollectionIndex());
        }
        if (int(bestUnit) != -1) {
            const auto * const pkUnitInfo = Definitions::GetUnitDefinitions().At(uint(bestUnit));
            domain = Definition::Utility::NameToDomainType(pkUnitInfo->GetDomainHash());
            int numSpawned = 0;
            int numToSpawn = numUnits;
            // Linux XP2 RVA 0x2828c30
            auto unitPlacer = [&numSpawned, &createdUnits, numToSpawn, domain, bestUnit, this](const Map::Plot::Instance * plot) {
                if (numSpawned >= numToSpawn || plot->IsImpassable() ||
                    int(plot->GetCityAttributes().GetDistrictType()) != -1 || plot->GetUnitCount() != 0 ||
                    plot->IsWater() != (domain == static_cast<DomainTypes>(0))) return;
                auto * unit = Unit::Manager::Edit().InitUnit(m_player, bestUnit, PlotCoord());
                if (!unit) return;
                unit->SetBarbarianTribeIndex(m_tribeIndex);
                PlotCoord kSpawnLoc;
                if (!Unit::Placement::IsValidLocation(unit, plot->GetLocation(), 16, &kSpawnLoc, 2, {})) {
                    Unit::Manager::Edit().Kill(unit, true, PlayerTypes(-1));
                    return;
                }
                Unit::Placement::Set(unit, kSpawnLoc, 1, 0);
                createdUnits.push_back(unit);
                ++numSpawned;
                Context::Globals::GetGame()->GetSignals().OnUnitInitialized.Dispatch(unit, nullptr);
                const int turn = Context::Globals::GetGame()->GetCurrentGameTurn();
                if (auto * log = Context::Globals::GetLogging()->GetLogFile(0x94da6ae3u))
                    log->Message("%i, %i, %s", turn, m_tribeIndex, unit->GetDefinition()->GetName());
            };
            Context::Globals::GetMap()->IterateNeighbors(location, uint(range), unitPlacer);
        }
    }
    return createdUnits;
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
namespace GameCore::Barbarian {
inline void Instance::ExpelTribeUnitsFromPlayerTerritory(PlayerTypes ePlayer) {
    std::function<bool(const Map::Plot::Instance *, const Unit::Instance *, const Definition::Unit *)> pFunc = [ePlayer](
        const Map::Plot::Instance * plot, const Unit::Instance *, const Definition::Unit *) {
        return plot->GetOwner() == ePlayer;
    };
    Manager & kBarbarianManager = Manager::Edit();
    const ClansManager & kBarbClanManager = Manager::Get().GetClansManager();
    Player::Instance & kBarbPlayer = Context::Globals::EditPlayer(kBarbarianManager.GetPlayer()->GetID());
    Player::Units & kBarbUnits = kBarbPlayer.EditUnits();
    for (Unit::Instance & kUnitID : kBarbUnits) {
        Unit::Instance * pkUnit = kBarbUnits.Find(kUnitID.GetID());
        if (pkUnit->GetBarbarianTribeIndex() != m_tribeIndex) continue;
        if (kBarbClanManager.IsClanExcludeUnitType(pkUnit->GetType())) continue;
        if (!pkUnit->GetPlot() || pkUnit->GetPlot()->GetOwner() != ePlayer) continue;
        PlotCoord alternateLocation;
        if (int(Unit::Placement::IsValidLocation(pkUnit->GetFormation(), pkUnit->GetLocation(),
                0x20, &alternateLocation, INT_MAX, pFunc)) != 2) continue;
        Unit::Placement::Set(pkUnit->EditFormation(), alternateLocation, 1, 0);
        Unit::Operations::Manager::Edit().Clear(pkUnit);
        Unit::Operations::Manager::Edit().SetActivityType(pkUnit, UnitActivityTypes::ACTIVITY_AWAKE);
    }
}
}
