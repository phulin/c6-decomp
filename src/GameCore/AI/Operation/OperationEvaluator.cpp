#include "GameCore/Player/AliveIDs.inl"
#include "GameCore/Player/Manager.inl"
#include "GameCore/Player/Instance.inl"
#include "GameCore/AI/CityKnowledge.inl"
#include "GameCore/AI/CityKnowledgeOwner.inl"
#include "GameCore/AI/BarbarianKnowledge.inl"
#include "GameCore/Context/ScriptSystem.inl"
#include "GameCore/AI/Operation/OperationEvaluator.hpp"
#include "Data/TypedVariantManager.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/AI/Operation/OperationDef.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/WMDs.hpp"
#include "GameCore/AI/CivKnowledge.hpp"
#include "GameCore/AI/CityKnowledge.hpp"
#include "GameCore/AI/BarbarianKnowledge.hpp"
#include "GameCore/AI/Trade/City.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/RandomEvents.hpp"
#include "GameCore/Map/Feature/Manager.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Lua/Args/Handle.hpp"
#include "GameCore/Lua/Utility/Functions.hpp"
#include "Types/Vector.inl"

#include <algorithm>
#include <cmath>

namespace GameCore::AI {
extern AiTargetType TARGET_MY_CITY;
extern AiTargetType TARGET_ENEMY_COMBAT_DISTRICT;
extern AiTargetType TARGET_ENEMY_PASSIVE_DISTRICT;
extern AiTargetType TARGET_BARBARIAN_CAMP;
extern AiTargetType TARGET_SETTLE_LOCATION;
extern AiTargetType TARGET_ALLY_SUPPORT;
extern AiTargetType TARGET_NAVAL_SUPERIORITY;
extern AiTargetType TARGET_SCRIPT_SUPPLIED;
extern AiTargetType TARGET_DISASTER_CAPABLE;
}

// Linux XP2 RVA 0x214ebc0
bool GameCore::AI::Operation::OperationEvaluator::IsValid() const {
    return m_isValid;
}

// Linux XP2 RVA 0x214f0e0
float GameCore::AI::Operation::OperationEvaluator::GetOdds() const {
    return m_successRate;
}

// Linux XP2 RVA 0x214f0f0
GameCore::FixedPoint GameCore::AI::Operation::OperationEvaluator::Value() const {
    return m_presentValue;
}

// Linux XP2 RVA 0x216fde0
void GameCore::AI::Operation::OperationEvaluator::StartupGame() {
}

namespace GameCore::AI::Operation {

static Data::TypedVariantManager ms_kVariantManager;

// Linux XP2 RVA 0x216fe00
OperationEvaluator::OperationEvaluator(const GameCore::Player::Instance * player)
    : Platform::Job(),
      m_operation(nullptr),
      m_owner(player),
      m_enemy(nullptr),
      m_searchPoint(),
      m_combatStrength(-1),
      m_operationBackupId(UINT32_MAX),
      m_isValid(false),
      m_successRate(0.0f),
      m_presentValue(0),
      m_rally(),
      m_target() {}

// Linux XP2 RVA 0x216fe90
// Linux XP2 RVA 0x216fea0
OperationEvaluator::~OperationEvaluator() = default;

// Linux XP2 RVA 0x216fdf0
void OperationEvaluator::ShutdownGame() {
    ms_kVariantManager.Clear();
}

// Linux XP2 RVA 0x214eba0
GameCore::IDType OperationEvaluator::GetRunningOperation() const {
    return m_operationBackupId;
}

// Linux XP2 RVA 0x214ebb0
const GameCore::AI::Operation::OperationDef * OperationEvaluator::GetOp() const { return m_operation; }

// Linux XP2 RVA 0x216fec0
void OperationEvaluator::Reset() {
    m_operation = nullptr;
    m_enemy = nullptr;
    m_operationBackupId = UINT32_MAX;
}

} // namespace GameCore::AI::Operation

namespace GameCore::AI::Operation {

// Linux XP2 RVA 0x216ff40
void OperationEvaluator::Execute(uint32 threadId) {
    if (!m_operation || !m_owner) {
        m_isValid = false;
        return;
    }
    if (m_operation->MustBeAtWar &&
        (!m_enemy || !m_owner->IsAtWarWith(m_enemy->GetID()))) {
        m_isValid = false;
        return;
    }
    if (m_operation->MustHaveNukes && m_owner->GetWMDs().GetAllWMDCounts() <= 0) {
        m_isValid = false;
        return;
    }
    if (m_operation->MustHaveMinUnits > 0 &&
        m_owner->GetUnits().GetCount() < static_cast<uint>(m_operation->MustHaveMinUnits)) {
        m_isValid = false;
        return;
    }

    const float TIME_DISCOUNT = 0.75f;
    const GameCore::Map::Instance * map = GameCore::Context::Globals::GetMap();
    const GameCore::AI::CivKnowledge & knowledge = m_owner->GetTargets().GetKnowledgeBase();
    m_successRate = -1.0f;
    int targetIndex = 0;
    int opponentStrength = 0;
    GameCore::PlotCoord targetLocation;
    GameCore::FixedPoint targetValue{0};

    while (GetNextPotentialTarget(targetIndex, targetLocation, opponentStrength, targetValue)) {
        if (m_enemy && targetValue <= GameCore::FixedPoint{0})
            continue;

        const GameCore::Map::Plot::Instance * targetPlot = map->GetPlot(targetLocation);
        if (!targetPlot && m_operation->TargetType != GameCore::AI::TARGET_SCRIPT_SUPPLIED) {
            return;
        }

        for (GameCore::PlotCoord originLocation : m_owner->GetTargets().GetOperationStartPoints()) {
            if (m_searchPoint.IsValid())
                originLocation = m_searchPoint;
            const int dist = map->GetPlotDistance(originLocation, targetLocation);
            if (dist == 0 && m_operation->TargetType != GameCore::AI::TARGET_MY_CITY)
                continue;

            const GameCore::Map::Plot::Instance * cityPlot = map->GetPlot(originLocation);
            if (!cityPlot)
                continue;

            if (m_operation->TargetType != GameCore::AI::TARGET_SCRIPT_SUPPLIED) {
                if (cityPlot->GetArea() == targetPlot->GetArea()) {
                    if (cityPlot->GetRegion() == targetPlot->GetRegion()) {
                        if (m_operation->MaxDistInRegion >= 0 && dist > m_operation->MaxDistInRegion)
                            continue;
                    } else if (m_operation->MaxDistInArea >= 0 && dist > m_operation->MaxDistInArea) {
                        continue;
                    }
                } else if (m_operation->MaxDistInWorld >= 0 && dist > m_operation->MaxDistInWorld) {
                    continue;
                }
            }

            int combat;
            if (m_combatStrength >= 0) {
                combat = m_combatStrength;
            } else {
                GameCore::AI::CivKnowledge::ArmyInfo armyInfo;
                combat = knowledge.GetArmyAt(m_owner->GetID(), originLocation, 10, armyInfo, 0, 2, false);
            }

            const int enemy = m_enemy ? std::max(1, m_enemy->GetStats().GetMaxMeleeStrengthTrained()) : 1;
            const int own = std::max(1, m_owner->GetStats().GetMaxMeleeStrengthTrained());
            const int baseUnitStrength = std::min(enemy, own);
            const int advantage = static_cast<int>(static_cast<unsigned>(combat) - static_cast<unsigned>(opponentStrength));
            const float base = std::min(
                (static_cast<float>(advantage) / static_cast<float>(baseUnitStrength) + 1.0f) * 0.5f, 0.9f);
            const int deficit = std::max(0, static_cast<int>(static_cast<unsigned>(opponentStrength) - static_cast<unsigned>(combat)));
            const int delay = static_cast<int>(static_cast<unsigned>(deficit) +
                static_cast<unsigned>(static_cast<int>(static_cast<float>(dist) * TIME_DISCOUNT)));
            float odds = std::pow(0.97f, static_cast<float>(delay)) * base;

            if (m_enemy) {
                if (own < enemy)
                    odds = std::min(odds, static_cast<float>(enemy - own) * -0.75f / 25.0f + 1.0f);
                else
                    odds = std::max(odds, std::min(1.0f, static_cast<float>(own - enemy) * 0.75f / 25.0f));
            }

            if ((m_operation->MinOddsOfSuccess <= 0.0f || odds > m_operation->MinOddsOfSuccess) &&
                (!m_target.IsValid() ||
                 targetValue * GameCore::FixedPoint{odds} >= m_presentValue * GameCore::FixedPoint{m_successRate})) {
                m_isValid = true;
                m_successRate = odds;
                m_target = targetLocation;
                m_rally = originLocation;
                m_presentValue = targetValue;
            }

            if (m_searchPoint.IsValid())
                break;
        }

        if (m_operation->TargetType == GameCore::AI::TARGET_SCRIPT_SUPPLIED) {
            m_successRate = 1.0f;
            m_target = targetLocation;
            m_rally = targetLocation;
            m_presentValue = targetValue;
            m_isValid = m_target.IsValid();
        }
    }
}

// Linux XP2 RVA 0x2170530
bool OperationEvaluator::GetNextPotentialTarget(int & i, GameCore::PlotCoord & location,
                                                 int & strength, GameCore::FixedPoint & targetValue) const {
    targetValue = 0;
    const float TARGET_STRENGTH_RATE = 30.0f;
    const GameCore::AI::Targets & targets = m_owner->GetTargets();
    const GameCore::AI::CivKnowledge & knowledge = targets.GetKnowledgeBase();
    bool hasTarget = false;
    const GameCore::AI::Operation::Operation * operationBackup = m_operationBackupId == UINT32_MAX
        ? nullptr : m_owner->GetMilitaryAI().GetOperation(m_operationBackupId);
    while (!hasTarget) {
        float targetStrength = 0.0f;
        bool getEnemyStrength = !m_enemy ||
            m_enemy->GetStats().GetMaxMeleeStrengthTrained() + static_cast<int>(TARGET_STRENGTH_RATE) <
            m_owner->GetStats().GetMaxMeleeStrengthTrained();

        if (m_operation->TargetType == GameCore::AI::TARGET_ENEMY_COMBAT_DISTRICT ||
            m_operation->TargetType == GameCore::AI::TARGET_ENEMY_PASSIVE_DISTRICT) {
            if (!m_enemy || i >= static_cast<int>(knowledge.NumKnownCities()))
                return false;
            const auto * city = &knowledge.GetKnownCity(static_cast<uint>(i));
            while (i++ < static_cast<int>(knowledge.NumKnownCities())) {
                if (city->OwnedBy(m_enemy->GetID()) && city->GetLocation().IsValid()) {
                    if (!m_operation->TargetParameter && city->GetNumDefenses() > city->GetNumDefensiveDistricts())
                        continue;
                    if (operationBackup && city->GetLocation() == operationBackup->GetTargetPoint())
                        continue;
                    if (m_owner->GetMilitaryAI().IsActivelyTargeting(city->GetLocation()))
                        continue;

                    bool hasPath = false;
                    for (const auto & ownCity : m_owner->GetCities()) {
                        if (ownCity.GetCityBuildAI().GetTrade().HasTradePathTo(city->GetId())) {
                            hasPath = true;
                            break;
                        }
                    }
                    if (!hasPath) continue;
                    location = city->GetLocation();
                    if (!m_operation->MustHaveNukes ||
                        !GameCore::Game::Fallout::Manager::Get().HasFallout(location)) {
                        targetValue = GameCore::AI::ValueManager::CityCaptureValue(
                            city->GetId(), m_owner->GetGrandStrategicAI().GetPlayerDiscount(),
                            *m_owner, m_operation->MustHaveNukes, true);
                    }
                    break;
                }
                if (i >= static_cast<int>(knowledge.NumKnownCities())) return false;
                city = &knowledge.GetKnownCity(static_cast<uint>(i));
            }
        } else if (m_operation->TargetType == GameCore::AI::TARGET_ALLY_SUPPORT) {
            if (!m_enemy || i >= static_cast<int>(knowledge.NumKnownCities()))
                return false;

            const auto * city = &knowledge.GetKnownCity(static_cast<uint>(i));
            const int ALLY_SEARCH_RADIUS = 5;
            const int DEFAULT_ALLY_VALUE = 100;
            GameCore::AI::CivKnowledge::ArmyInfo enemyInfo;
            while (i++ < static_cast<int>(knowledge.NumKnownCities())) {
                if (city->OwnedBy(m_enemy->GetID()) && m_owner->GetDiplomacy().HasAllied(m_enemy->GetID())) {
                    for (const auto & aliveMajor : GameCore::Player::Manager::GetInstance().GetAliveMajorIDs()) {
                        if (m_owner->GetDiplomacy().IsAtWarWith(aliveMajor))
                            targetStrength += static_cast<float>(knowledge.GetArmyAt(
                                aliveMajor, city->GetLocation(), ALLY_SEARCH_RADIUS, enemyInfo, 0, 2, false));
                    }
                    if (targetStrength > 0.0f) {
                        targetValue = DEFAULT_ALLY_VALUE;
                        location = city->GetLocation();
                        break;
                    }
                } else if (m_owner->GetDiplomacy().IsAtWarWith(city->GetOwner())) {
                    targetStrength += static_cast<float>(knowledge.GetArmyAt(
                        m_enemy->GetID(), city->GetLocation(), ALLY_SEARCH_RADIUS, enemyInfo, 0, 2, false));
                    if (targetStrength > 0.0f) {
                        targetValue = DEFAULT_ALLY_VALUE;
                        location = city->GetLocation();
                        break;
                    }
                }
            }
            getEnemyStrength = false;
        } else if (m_operation->TargetType == GameCore::AI::TARGET_MY_CITY) {
            if (m_enemy || i >= static_cast<int>(knowledge.NumKnownCities())) return false;
            const auto * city = &knowledge.GetKnownCity(static_cast<uint>(i));
            while (i++ < static_cast<int>(knowledge.NumKnownCities())) {
                if (city->OwnedBy(m_owner->GetID())) {
                    const auto * cityInstance = GameCore::City::CManager::GetCity(city->GetId());
                    if (!cityInstance || (m_operation->TargetParameter > 0 && !cityInstance->GetCityBuildAI().IsUnderThreat()))
                        continue;
                    targetStrength = static_cast<float>(city->GetDefense(false));
                    if (city->GetNumDefenses() >= 2)
                        targetStrength *= 1.5f;
                    if (city->GetNumDefensiveDistricts() >= 2)
                        targetStrength *= 1.5f;
                    if (m_operation->MaxTargetStrength >= 0 &&
                        targetStrength > static_cast<float>(m_operation->MaxTargetStrength))
                        continue;
                    location = city->GetLocation();
                    break;
                }
                if (i >= static_cast<int>(knowledge.NumKnownCities())) return false;
                city = &knowledge.GetKnownCity(static_cast<uint>(i));
            }
        } else if (m_operation->TargetType == GameCore::AI::TARGET_SETTLE_LOCATION) {
            GameCore::PlotCoord backup = operationBackup ? operationBackup->GetTargetPoint() : GameCore::PlotCoord{};
            if (i++)
                return false;
            targetValue = m_owner->GetGrandStrategicAI().GetBestSettleLocation(location, backup);
            if (targetValue <= GameCore::FixedPoint{0})
                return false;
        } else if (m_operation->TargetType == GameCore::AI::TARGET_BARBARIAN_CAMP) {
            const auto & camps = knowledge.GetKnownBarbCamps();
            if (i >= static_cast<int>(camps.size()))
                return false;
            if (!m_owner->IsBarbarian() && m_enemy && !m_enemy->IsBarbarian())
                return false;

            const GameCore::AI::BarbarianKnowledge & camp = camps[i++];
            targetStrength = 6.0f;
            if (!m_owner->IsBarbarian() && !m_enemy) {
                GameCore::AI::CivKnowledge::ArmyInfo enemyInfo;
                for (GameCore::PlayerTypes barbarian : GameCore::Player::Manager::GetInstance().GetAliveBarbarianIDs())
                    targetStrength += static_cast<float>(knowledge.GetArmyAt(
                        barbarian, camp.GetLocation(), 3, enemyInfo, 0, 2, false));
            }
            location = camp.GetLocation();
            targetValue = static_cast<int>(camps.size() * 50u);
        } else if (m_operation->TargetType == GameCore::AI::TARGET_NAVAL_SUPERIORITY) {
            if (i++)
                return false;
            const GameCore::Map::Instance * map = GameCore::Context::Globals::GetMap();
            int biggestCitySize = 0;
            for (const GameCore::City::Instance & city : m_owner->GetCities()) {
                if (city.GetPopulation() <= biggestCitySize || !city.CanBuildUnitsOfDomain(static_cast<GameCore::DomainTypes>(0)))
                    continue;
                GameCore::PlotCoord nearestSeaLocation;
                const GameCore::Map::Plot::Instance * cityPlot = city.GetPlot();
                map->IterateNeighbors(cityPlot, 4, [&](const GameCore::Map::Plot::Instance * plot) {
                    if (!nearestSeaLocation.IsValid() && plot->IsWater() && !plot->IsLake())
                        nearestSeaLocation = plot->GetLocation();
                });
                if (!nearestSeaLocation.IsValid())
                    continue;
                biggestCitySize = city.GetPopulation();
                location = nearestSeaLocation;
            }
            if (location.IsValid()) {
                for (const auto & major : GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
                    targetStrength = std::max(targetStrength,
                        static_cast<float>(major->GetStats().GetMaxMeleeStrengthTrained()));
                }
                targetValue = 100;
            }
        } else if (m_operation->TargetType == GameCore::AI::TARGET_DISASTER_CAPABLE) {
            if (m_enemy && (m_enemy->IsBarbarian() || m_enemy->IsFreeCities()))
                return false;

            ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>> possibleDisasterLocations;
            if (m_enemy) {
                GameCore::Game::RandomEvents::Get().GetLocationsForPossibleTriggerableEvents(
                    m_owner->GetID(), possibleDisasterLocations, m_enemy ? m_enemy->GetID() : m_owner->GetID());
            } else {
                GameCore::Map::Feature::Manager::Get().GetEruptionSusceptibleTiles(
                    m_owner->GetID(), possibleDisasterLocations);
            }
            if (i >= static_cast<int>(possibleDisasterLocations.size()))
                return false;
            const GameCore::Map::Plot::Instance * plot = GameCore::Context::Globals::GetMap()->GetPlot(
                possibleDisasterLocations[i++]);
            location = plot->GetLocation();
            targetValue = 1000;
        } else if (m_operation->TargetType == GameCore::AI::TARGET_SCRIPT_SUPPLIED) {
            if (i++)
                return false;

            const auto & scriptHook = m_operation->TargetLuaScript;
            GameCore::PlotCoord plotIndex;
            Data::TypedVariantMap targetInfo(&ms_kVariantManager);
            GameCore::Lua::Args::Handle args;
            GameCore::Interfaces::IScriptSystem1 * scriptSystem = GameCore::Context::Globals::GetScriptSystem();
            if (GameCore::Lua::Utility::CallProcessor(scriptSystem, scriptHook.c_str(),
                                                      args.get(), targetInfo)) {
                if (const Data::TypedVariant * x = targetInfo.FindVariant(0x1d5666bbu)) {
                    location.x = static_cast<int>(*x);
                    location.y = static_cast<int>(targetInfo.GetVariant(0x6a51562du));
                    (void)static_cast<int>(targetInfo.GetVariant(0x7301dd9eu));
                }
            }
        }

        strength = static_cast<int>(targetStrength);
        if (m_enemy && getEnemyStrength) {
            GameCore::AI::CivKnowledge::ArmyInfo enemyInfo;
            strength += knowledge.GetArmyAt(m_enemy->GetID(), location, 3, enemyInfo, 0, 2, false);
            if (m_operation->MaxTargetDefense >= 0 && strength > m_operation->MaxTargetDefense)
                continue;
        }
        hasTarget = true;
    }
    return location.IsValid() || m_operation->TargetType == GameCore::AI::TARGET_SCRIPT_SUPPLIED;
}

} // namespace GameCore::AI::Operation

// Linux XP2 RVA 0x214ed30
const GameCore::PlotCoord & GameCore::AI::Operation::OperationEvaluator::GetTarget() const { return m_target; }

// Linux XP2 RVA 0x214ed40
const GameCore::PlotCoord & GameCore::AI::Operation::OperationEvaluator::GetRally() const { return m_rally; }

namespace GameCore::AI::Operation {

// Linux XP2 RVA 0x216fee0
void OperationEvaluator::Initialize(const GameCore::AI::Operation::OperationDef & op, GameCore::PlayerTypes enemy) {
    m_operation = &op;
    m_enemy = Player::Manager::GetInstance().GetValidPlayer(enemy);
    m_isValid = false;
    m_operationBackupId = UINT32_MAX;
}

// Linux XP2 RVA 0x216ff20
void OperationEvaluator::SetBackupTargetSearch(const GameCore::PlotCoord & searchFrom, int searchStrength, GameCore::AI::Operation::Operation * op) {
    m_searchPoint = searchFrom;
    m_combatStrength = searchStrength;
    m_operationBackupId = op->GetControlId();
}

// Linux XP2 RVA 0x2171420
GameCore::PlayerTypes OperationEvaluator::GetEnemy() const {
    return m_enemy ? m_enemy->GetID() : PlayerTypes::NO_PLAYER;
}

} // namespace GameCore::AI::Operation

#include "FixedPointT.inl"
