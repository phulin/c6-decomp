#include "GameCore/FreeCities/UrbanDefenses.inl"
#include "GameCore/Player/UrbanDefenses.inl"
#include "GameCore/City/UrbanDefenses.inl"
#include "GameCore/Map/Plot/RiverAccess.inl"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/AI/BehaviorTree/SharedData.inl"
#include "FixedPointT.inl"
#include "GameCore/AI/BehaviorTree/OperationSiegeCityNode.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/AI/Operation/OperationDef.hpp"
#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/GENERALIZEDASSIGNMENT_ALGORITHM/Functions.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/FreeCities/Instance.hpp"
#include "GameCore/FreeCities/Manager.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/DistrictID.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/WallAttack.inl"
#include "GameCore/Unit/IInstance.inl"
#include "GameCore/Unit/Instance.inl"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/MoveTo.hpp"
#include "GameCore/Unit/Operations/RangeAttack.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "GameCore/IdList.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/DirectionTypes.hpp"
#include "GameCore/DomainTypes.hpp"
#include "String/BasicT.inl"
#include "au/GameCore/AI/BehaviorTree/OperationSiegeCityNode.cpp.h"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26f75d0
ACTION_STATE OperationSiegeCityNode::Update(NodeData &, const GameCore::Player::Instance & owner, BehaviorTree & currentTree) {
    const GameCore::AI::Operation::Operation * op = currentTree.GetOperation();
    if (op->IsFinished()) return ACTION_STATE::BT_SUCCESS;
    if (op->GetEnemyPlayer() == static_cast<GameCore::PlayerTypes>(-1)) return ACTION_STATE::BT_ERROR;
    GameCore::IdList myUnits;
    owner.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);
    if (myUnits.size() > 0) return ACTION_STATE::BT_SUCCESS;
    return ACTION_STATE::BT_FAILURE;
}

// Linux XP2 RVA 0x26f7690
void OperationSiegeCityNode::Execute(NodeData &, BehaviorTree & currentTree, Manager &, GameCore::Player::Instance & player) {
    const GameCore::AI::Operation::Operation * op = currentTree.GetOperation();
    const GameCore::PlotCoord & target = op->GetTargetPoint();
    const GameCore::PlayerTypes enemyPlayer = op->GetEnemyPlayer();
    GameCore::Interfaces::ILogFile1 * log = GameCore::Context::Globals::GetLogging()->GetLogFile(0x52137a3f);
    int gameTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();

    GameCore::IdList myUnits;
    player.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);

    const GameCore::Player::Units & kMyUnitList = player.GetUnits();

    bool bHasUrbanDefenses = false;
    bool bPreventBypassOuterDefenses = false;
    bool bMeleeAttackOuterDefenseses = false;
    if (enemyPlayer != static_cast<GameCore::PlayerTypes>(-1)) {
        const GameCore::Player::Instance & kEnemyPlayer = GameCore::Context::Globals::GetPlayer(enemyPlayer);
        if (kEnemyPlayer.IsFreeCities()) {
            const GameCore::District::Instance * pkDistrict = GameCore::City::CManager::GetDistrictAt(target);
            if (pkDistrict && pkDistrict->IsDefensible()) {
                const GameCore::City::Instance * pkCity = pkDistrict->GetCity();
                const GameCore::FreeCities::Manager & kManager = GameCore::FreeCities::Manager::Get();
                const GameCore::FreeCities::Instance * pkFreeCity = kManager.GetFreeCityAt(pkCity->GetLocation());
                if (pkFreeCity) bHasUrbanDefenses = pkFreeCity->GetUrbanDefenses() > 0;
            }
        } else {
            bHasUrbanDefenses = kEnemyPlayer.GetCities().GetCityUrbanDefenses() > 0;
            const GameCore::District::Instance * pkDistrict = GameCore::City::CManager::GetDistrictAt(target);
            if (pkDistrict && pkDistrict->IsDefensible()) {
                const GameCore::City::Instance * pkCity = pkDistrict->GetCity();
                if (pkCity) {
                    bPreventBypassOuterDefenses = pkCity->GetPreventBypassOuterDefenses();
                    bMeleeAttackOuterDefenseses = pkCity->GetPreventMeleeAttackOuterDefenses();
                }
            }
        }
    }

    for (unsigned int unitId : myUnits) {
        GameCore::Unit::Instance * unit = kMyUnitList.Find(unitId);
        if (!unit || unit->IsDelayedDeath() || !unit->CanMove()) continue;
        const GameCore::Unit::CombatModifiers & combatMods = unit->GetCombatModifiers();
        if (bHasUrbanDefenses || bPreventBypassOuterDefenses || bMeleeAttackOuterDefenseses) continue;
        if (!combatMods.IsBypassWalls() && !combatMods.IsEnableWallAttack() &&
            !unit->HasAnyBypassWallsPromotionClass() && !unit->HasAnyEnableWallAttackPromotionClass()) continue;
        const GameCore::AI::Planning::Instance * const & planning = unit->GetAiPlanner();
        GameCore::PlotCoord adjacentLocation;
        if (!planning->CanReach(target, 1, false, 1, &adjacentLocation)) continue;
        if (log) {
            log->Message("%d, %d, %s, Operation Siege City, %s %d:%d, Move %d:%d",
                         gameTurn, player.GetID(), op->GetOpDef().OpName.c_str(), unit->GetDefinition()->GetUnitType(),
                         unit->GetLocation().x, unit->GetLocation().y, adjacentLocation.x, adjacentLocation.y);
        }
        unit->SetProcessedTurn(true);
        GameCore::Unit::Operations::Manager::Edit().Add(
            unit, GameCore::Unit::Operations::MoveTo::MakeRequest(adjacentLocation.x, adjacentLocation.y, 0),
            GameCore::Unit::Operations::USE_REQUEST);
    }

    const GameCore::Map::Instance * const map = GameCore::Context::Globals::GetMap();
    const GameCore::Player::DistrictID districtId =
        map->GetPlot(target)->GetCityAttributes().GetDistrict();
    const GameCore::District::Instance * district = GameCore::City::CManager::GetDistrict(districtId);
    if (!district) return;
    bool alreadyBesieged = district->IsBesieged();
    if (!alreadyBesieged) {
        struct CoverageRecord {
            GameCore::PlotCoord location;
            GameCore::DomainTypes domain;
            bool next;
            bool previous;
            int count;
            GameCore::Unit::Instance * assigned;
            CoverageRecord() : location() {}
            void Initialize(const GameCore::Map::Instance * map, const GameCore::PlotCoord & center, int i) {
                location = map->GetAdjacentPlotLocation(center, static_cast<GameCore::DirectionTypes>(i));
                assigned = nullptr;
                const GameCore::Map::Plot::Instance * plot =
                    location.IsValid() ? map->GetPlot(location) : nullptr;
                if (plot) {
                    domain = static_cast<GameCore::DomainTypes>(plot->IsWater() ? 0 : 2);
                    count = 0;
                    int direction = i + 1;
                    if (i == 5) direction = 0;
                    int otherDirection = i - 1;
                    if (i == 0) otherDirection = 5;
                    const GameCore::Map::Plot::Instance * nextPlot = map->GetAdjacentPlot(center, static_cast<GameCore::DirectionTypes>(direction));
                    next = nextPlot && nextPlot->IsWater() == plot->IsWater() &&
                        !plot->IsRiverCrossing(static_cast<GameCore::DirectionTypes>(i > 3 ? i - 4 : i + 2));
                    const GameCore::Map::Plot::Instance * previousPlot = map->GetAdjacentPlot(center, static_cast<GameCore::DirectionTypes>(otherDirection));
                    previous = previousPlot && previousPlot->IsWater() == plot->IsWater() &&
                        !plot->IsRiverCrossing(static_cast<GameCore::DirectionTypes>(i < 2 ? i + 4 : i - 2));
                } else {
                    count = 1;
                }
            }
        };

        CoverageRecord coverage[6];
        for (unsigned int i = 0; i < 6; ++i) coverage[i].Initialize(map, district->GetLocation(), i);

        using SiegeUnits = ::Types::Vector<GameCore::Unit::Instance *, ::Types::LinearAlloc::Default<1, 0>>;
        SiegeUnits units;
        for (unsigned int unitId : myUnits) {
            GameCore::Unit::Instance * unit = kMyUnitList.Find(unitId);
            if (!unit || !unit->CanMove() || unit->GetBombardCombat() || !unit->GetAiPlanner()) continue;
            units.push_back(unit);
        }

        // Linux XP2 RVA 0x26f8970
        const auto profit = [&units, &coverage](unsigned int i, unsigned int j, unsigned int old) -> unsigned int {
            const CoverageRecord & record = coverage[j];
            const GameCore::PlotCoord & location = record.location;
            if (location.IsValid()) {
                GameCore::Unit::Instance * const unit = units[i];
                unsigned int numTurns = 0;
                GameCore::FixedPoint movesRemaining(0);
                if (unit->GetDomain() == record.domain &&
                    unit->GetAiPlanner()->TurnsTo(location, numTurns, movesRemaining)) {
                    if (old != -1) {
                        CoverageRecord & fromRecord = coverage[old];
                        --fromRecord.count;
                        if (unit->ExertsZOC()) {
                            if (fromRecord.next) {
                                --coverage[old + 1 == 6 ? 0 : old + 1].count;
                            }
                            if (fromRecord.previous) {
                                --coverage[old == 0 ? 5 : old - 1].count;
                            }
                        }
                    }
                    const unsigned int turnBase = 1 + (numTurns == 1) + !(movesRemaining == GameCore::FixedPoint(0));
                    const bool isAssigned = unit == record.assigned;
                    std::int64_t uncoveredSpots = std::count_if(coverage, coverage + 6,
                        [](const CoverageRecord & neighbor) { return neighbor.count == 0; });
                    bool getsBonus = isAssigned && !uncoveredSpots;
                    if (!isAssigned && !uncoveredSpots) return 0;
                    const unsigned int doubledScore = isAssigned;
                    unsigned int score = 1 + (record.count == doubledScore);
                    if (isAssigned) getsBonus &= record.count == 1;
                    else if (!record.count) --uncoveredSpots;
                    if (unit->ExertsZOC()) {
                        if (record.next) {
                            const CoverageRecord & neighborRecord = coverage[j + 1 == 6 ? 0 : j + 1];
                            score += 1 + (neighborRecord.count == doubledScore);
                            if (isAssigned) getsBonus &= neighborRecord.count == 1;
                            else if (!neighborRecord.count) --uncoveredSpots;
                        }
                        if (record.previous) {
                            const CoverageRecord & neighborRecord = coverage[j == 0 ? 5 : j - 1];
                            score += 1 + (neighborRecord.count == doubledScore);
                            if (isAssigned) getsBonus &= neighborRecord.count == 1;
                            else if (!neighborRecord.count) --uncoveredSpots;
                        }
                    }
                    if (!isAssigned && numTurns == 1 && uncoveredSpots == 0) getsBonus = true;
                    if (old != -1) {
                        CoverageRecord & fromRecord = coverage[old];
                        ++fromRecord.count;
                        if (unit->ExertsZOC()) {
                            if (fromRecord.next) {
                                ++coverage[old + 1 == 6 ? 0 : old + 1].count;
                            }
                            if (fromRecord.previous) {
                                ++coverage[old == 0 ? 5 : old - 1].count;
                            }
                        }
                    }
                    return score * turnBase + (getsBonus ? 100 : 0);
                }
            }
            return 0;
        };
        const auto unitWeight = [](unsigned int, unsigned int) { return 1u; };
        const auto plotCapacity = [](unsigned int) { return 1u; };
        // Linux XP2 RVA 0x26f8640
        const auto assign = [&units, &coverage](unsigned int i, int j, int old, int) {
            GameCore::Unit::Instance * unit = units[i];
            if (old >= 0) {
                CoverageRecord & fromRecord = coverage[old];
                if (fromRecord.assigned == unit) {
                    fromRecord.assigned = nullptr;
                    unsigned int numTurns = 0;
                    GameCore::FixedPoint movesRemaining(0);
                    if (unit->GetDomain() == fromRecord.domain &&
                        unit->GetAiPlanner()->TurnsTo(fromRecord.location, numTurns, movesRemaining) && numTurns == 1) {
                        --fromRecord.count;
                        if (unit->ExertsZOC()) {
                            if (fromRecord.next) {
                                --coverage[old + 1 == 6 ? 0 : old + 1].count;
                            }
                            if (fromRecord.previous) {
                                --coverage[old == 0 ? 5 : old - 1].count;
                            }
                        }
                    }
                }
            }
            CoverageRecord & record = coverage[j];
            GameCore::Unit::Instance * currentUnit = record.assigned;
            int currentUnitIndex = -1;
            if (currentUnit) {
                auto foundUnit = std::find(units.begin(), units.end(), currentUnit);
                if (foundUnit != units.end()) currentUnitIndex = static_cast<int>(foundUnit - units.begin());
            }
            record.assigned = unit;
            unsigned int numTurns = 0;
            GameCore::FixedPoint movesRemaining(0);
            if (unit->GetDomain() == record.domain &&
                unit->GetAiPlanner()->TurnsTo(record.location, numTurns, movesRemaining) && numTurns == 1) {
                ++record.count;
                if (unit->ExertsZOC()) {
                    if (record.next) {
                        ++coverage[j + 1 == 6 ? 0 : j + 1].count;
                    }
                    if (record.previous) {
                        ++coverage[j == 0 ? 5 : j - 1].count;
                    }
                }
            }
            return currentUnitIndex;
        };
        // Linux XP2 RVA 0x26f9070
        const auto knapsack = [](GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::IntVector weights,
                                 GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::IntVector profits,
                                 unsigned int capacity) {
            GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::IntVector selected;
            selected.assign(weights.size(), 0);
            if (capacity) {
                int * bestProfit = std::max_element(profits.begin(), profits.end());
                if (bestProfit != profits.end() && *bestProfit > 0) {
                    int bestIndex = static_cast<int>(bestProfit - profits.begin());
                    selected[bestIndex] = 1;
                }
            }
            return selected;
        };
        // Linux XP2 RVA 0x26f8590
        const auto setup = [&units, &coverage, &assign](GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::IntVector & result) {
            for (int j = 0; j < 6; ++j) {
                CoverageRecord & record = coverage[j];
                for (unsigned int i = 0; i < units.size(); ++i) {
                    if (units[i]->GetLocation() == record.location) {
                        assign(i, j, -1, 0);
                        result[i] = j;
                    }
                }
            }
        };
        GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::IntVector assignments =
            GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::generalized_assignment(
                units.size(), 6, setup, profit, unitWeight, plotCapacity, assign, knapsack, 3);

        bool unitMoved;
        do {
            unitMoved = false;
            for (int i = 0; i < 6; ++i) {
                CoverageRecord & record = coverage[i];
                if (!record.assigned) continue;
                const GameCore::Map::ComponentIDFixedVector & plotUnits =
                    map->GetUnits().GetUnits(record.location, record.assigned->GetLocationLayer());
                bool movingTarget = false;
                for (const GameCore::Player::ComponentID & plotUnitId : plotUnits) {
                    // Linux XP2 RVA 0x26f9160
                    if (std::find_if(coverage, coverage + 6, [plotUnitId](const CoverageRecord & other) {
                            return other.assigned && other.assigned->GetComponentID() == plotUnitId;
                        }) != coverage + 6) {
                        movingTarget = true;
                        break;
                    }
                }
                if (movingTarget) continue;
                GameCore::Unit::Instance * unit = record.assigned;
                const GameCore::PlotCoord unitStartLocation = unit->GetLocation();
                unit->SetProcessedTurn(true);
                GameCore::Unit::Operations::Manager::Edit().Add(
                    unit, GameCore::Unit::Operations::MoveTo::MakeRequest(record.location.x, record.location.y, 0x10),
                    GameCore::Unit::Operations::USE_REQUEST);
                if (unitStartLocation != unit->GetLocation()) {
                    unitMoved = true;
                    if (log) {
                        log->Message("%d, %d, %s, Operation Siege City, %s, From %d:%d, Goal: %d:%d, Move %d:%d",
                                     gameTurn, player.GetID(), op->GetOpDef().OpName.c_str(),
                                     unit->GetDefinition()->GetUnitType(), unitStartLocation.x, unitStartLocation.y,
                                     record.location.x, record.location.y, unit->GetLocation().x, unit->GetLocation().y);
                    }
                }
            }
        } while (unitMoved);
    }

    if (!district->IsBesieged()) return;
    for (unsigned int unitId : myUnits) {
        GameCore::Unit::Instance * unit = kMyUnitList.Find(unitId);
        if (!unit || !unit->CanMove() || unit->IsDelayedDeath() || unit->GetRange() <= 0) continue;
        GameCore::Unit::Operations::Request rangedAttack;
        GameCore::Unit::Operations::RangeAttack::MakeRequest(target, &rangedAttack);
        if (!GameCore::Unit::Operations::Manager::Get().CanStart(unit, rangedAttack, nullptr, false, nullptr)) continue;
        if (log) {
            log->Message("%d, %d, %s, Operation Siege City Attack, %s %d:%d",
                         gameTurn, player.GetID(), op->GetOpDef().OpName.c_str(), unit->GetDefinition()->GetUnitType(),
                         unit->GetLocation().x, unit->GetLocation().y);
        }
        GameCore::Unit::Operations::Manager::Edit().Add(
            unit, rangedAttack, GameCore::Unit::Operations::USE_REQUEST);
        unit->SetProcessedTurn(true);
    }
}

} // namespace GameCore::AI::BehaviorTree
