#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/SharedData.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/OperationCityAttack.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Reconstruction/inc/GameCore/AI/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Combat.h"
#include "Reconstruction/inc/GameCore/Rules/Combat/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_CoastalRaid.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_MoveTo.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Pillage.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "au/GameCore/AI/BehaviorTree/OperationPillageCityNode.cpp.h"

namespace GameCore::AI {
extern AiTargetType TARGET_ENEMY_IMPROVEMENT;
extern AiTargetType TARGET_ENEMY_PASSIVE_DISTRICT;
extern AiTargetType TARGET_GOODY_HUT;
}

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26f6970
GameCore::AI::BehaviorTree::ACTION_STATE OperationPillageCityNode::Update(
    GameCore::AI::BehaviorTree::NodeData& data,
    const GameCore::Player::Instance& owner,
    GameCore::AI::BehaviorTree::BehaviorTree& currentTree) {
    const OperationPillageData& myData = data.OperationPillage;
    bool pillageDistricts = myData.PillageDistricts.Get() ? *myData.PillageDistricts.Get() : true;
    bool pillageImprovements = myData.PillageImprovements.Get() ? *myData.PillageImprovements.Get() : true;
    bool getGoodyHuts = myData.GoodyHuts.Get() ? *myData.GoodyHuts.Get() : true;

    if (!pillageDistricts && !pillageImprovements && !getGoodyHuts)
        return ACTION_STATE::BT_ERROR;

    const GameCore::AI::Operation::Operation* op = currentTree.GetOperation();
    if (op->IsFinished()) return ACTION_STATE::BT_SUCCESS;

    GameCore::IdList myUnits;
    owner.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);
    return myUnits.size() ? ACTION_STATE::BT_SUCCESS : ACTION_STATE::BT_FAILURE;
}

// Linux XP2 RVA 0x26f6a90
void OperationPillageCityNode::Execute(
    GameCore::AI::BehaviorTree::NodeData& data,
    GameCore::AI::BehaviorTree::BehaviorTree& currentTree,
    GameCore::AI::BehaviorTree::Manager&,
    GameCore::Player::Instance& player) {
    const OperationPillageData& myData = data.OperationPillage;
    GameCore::AI::Operation::OPERATION_POINTS movePoint =
        GameCore::AI::Operation::OP_TARGET_POSITION;
    const GameCore::AI::Operation::Operation* op = currentTree.GetOperation();
    const GameCore::Map::Instance* map = GameCore::Context::Globals::GetMap();
    if (player.IsHuman()) return;

    GameCore::IDType cityTargetId = static_cast<GameCore::IDType>(-1);
    const GameCore::Map::Plot::Instance* targetPlot = map->GetPlot(op->GetTargetPoint());
    if (targetPlot)
        cityTargetId = static_cast<GameCore::IDType>(targetPlot->GetCityAttributes().GetOwningCity().GetID());

    bool pillageDistricts = myData.PillageDistricts.Get() ? *myData.PillageDistricts.Get() : true;
    bool pillageImprovements = myData.PillageImprovements.Get() ? *myData.PillageImprovements.Get() : true;
    bool getGoodyHuts = myData.GoodyHuts.Get() ? *myData.GoodyHuts.Get() : true;

    GameCore::Interfaces::ILogFile1* log =
        GameCore::Context::Globals::GetLogging()->GetLogFile(0x52137a3f);
    const int gameTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
    for (const GameCore::AI::AiTarget& target : player.GetTargets()) {
        bool pillagingWater = false;
        if ((pillageImprovements && target.TargetType == GameCore::AI::TARGET_ENEMY_IMPROVEMENT) ||
            (pillageDistricts && target.TargetType == GameCore::AI::TARGET_ENEMY_PASSIVE_DISTRICT) ||
            (getGoodyHuts && target.TargetType == GameCore::AI::TARGET_GOODY_HUT)) {
            int bestDistance = 0;
            GameCore::PlotCoord bestMoveLocation;
            GameCore::Unit::Instance* bestUnit = nullptr;
            bool bestUnitIsCoastalRaider = false;

            const GameCore::Map::Plot::Instance* const plot = map->GetPlot(target.Location);
            pillagingWater = plot->IsWater();
            if (cityTargetId != -1 &&
                static_cast<GameCore::IDType>(plot->GetCityAttributes().GetOwningCity().GetID()) != cityTargetId || target.TargetType == GameCore::AI::TARGET_ENEMY_IMPROVEMENT && plot->IsImprovementPillaged()) continue;
            if (target.TargetType == GameCore::AI::TARGET_ENEMY_PASSIVE_DISTRICT &&
                (!plot->GetCityAttributes().IsDistrictComplete() ||
                 plot->GetCityAttributes().IsDistrictPillaged() ||
                 plot->GetCityAttributes().GetWonderType() != static_cast<GameCore::BuildingTypes>(-1)))
                continue;

            for (const GameCore::AI::Operation::OperationTeam& team : *op) {
                for (const unsigned int& unitId : team) {
                    GameCore::Unit::Instance* unit = player.GetUnits().Find(unitId);
                    if (!unit || (unit->GetDomain() == GameCore::DomainTypes::DOMAIN_LAND && pillagingWater) ||
                        unit->GetBombardCombat() > 0 || unit->GetFormation()->GetUnitCount() > 1)
                        continue;
                    if (unit->IsDelayedDeath() || !(unit->GetMovesRemaining() > GameCore::FixedPoint(0)) ||
                        (target.TargetType != GameCore::AI::TARGET_GOODY_HUT &&
                         !GameCore::Rules::Combat::Get().CanPillage(unit)))
                        continue;
                    if (unit->GetLocation() != target.Location ||
                        !GameCore::Unit::Operations::Manager::Get().CanStart(
                            unit, GameCore::Unit::Operations::Pillage::MakeRequest(), nullptr, false, nullptr))
                        continue;

                    GameCore::FixedPoint movesRemaining = unit->GetFormation()->GetMovesRemaining();
                    GameCore::Rules::Combat::Get().GetMinimumCoastalRaidMovement(unit);
                    bool coastalRaider = unit->GetDomain() == GameCore::DomainTypes::DOMAIN_SEA &&
                        unit->GetCombatModifiers().CanConductRaid();
                    const int distToTarget = coastalRaider ? 1 : 0;
                    const GameCore::PlotCoord& curLocation = unit->GetLocation();
                    if (map->GetPlotDistance(target.Location, curLocation) >= 2 * movesRemaining.AsInt() &&
                        target.TargetType != GameCore::AI::TARGET_GOODY_HUT)
                        continue;

                    GameCore::PlotCoord moveLocation;
                    if (unit->GetAiPlanner() &&
                        unit->GetAiPlanner()->CanReach(target.Location, 2, true, distToTarget, &moveLocation) &&
                        GameCore::Unit::Placement::IsValidLocation(
                            unit->GetFormation(), moveLocation, 0, nullptr, 0x7fffffff, {})) {
                        if (!bestMoveLocation.IsValid() ||
                            map->GetPlotDistance(curLocation, moveLocation) < bestDistance) {
                            bestDistance = map->GetPlotDistance(curLocation, moveLocation);
                            bestMoveLocation = moveLocation;
                            bestUnitIsCoastalRaider = coastalRaider;
                            bestUnit = unit;
                        }
                    } else if (target.TargetType == GameCore::AI::TARGET_GOODY_HUT &&
                               (!bestMoveLocation.IsValid() ||
                                map->GetPlotDistance(curLocation, target.Location) < bestDistance)) {
                        bestDistance = map->GetPlotDistance(curLocation, target.Location);
                        bestMoveLocation = target.Location;
                        bestUnitIsCoastalRaider = coastalRaider;
                        bestUnit = unit;
                    }
                }
            }

            if (bestMoveLocation.IsValid() && bestUnit) {
                bestUnit->SetProcessedTurn(true);
                const GameCore::PlotCoord startLocation = bestUnit->GetLocation();
                GameCore::Unit::Operations::Manager::Edit().Add(
                    bestUnit, GameCore::Unit::Operations::MoveTo::MakeRequest(
                                  bestMoveLocation.x, bestMoveLocation.y, 0),
                    GameCore::Unit::Operations::USE_REQUEST);

                if (bestUnitIsCoastalRaider) {
                    GameCore::Unit::Operations::Request req;
                    GameCore::Unit::Operations::CoastalRaid::MakeRequest(target.Location, &req);
                    GameCore::Unit::Operations::Manager::Edit().Add(
                        bestUnit, req, GameCore::Unit::Operations::USE_REQUEST);
                    if (log) {
                        log->Message("%d, %d, %s, Operation Pillage City, %s, From %d:%d, Goal: %d:%d, Move %d:%d",
                                     gameTurn, player.GetID(), op->GetOpDef().OpName.c_str(),
                                     bestUnit->GetDefinition()->GetUnitType(), startLocation.x, startLocation.y,
                                     target.Location.x, target.Location.y, bestUnit->GetLocation().x, bestUnit->GetLocation().y);
                    }
                } else if (bestUnit->GetLocation() == target.Location) {
                    GameCore::Unit::Operations::Manager::Edit().Add(
                        bestUnit, GameCore::Unit::Operations::Pillage::MakeRequest(),
                        GameCore::Unit::Operations::USE_REQUEST);
                    if (log) {
                        log->Message("%d, %d, %s, Operation Pillage City, %s, From %d:%d, Goal: %d:%d, Move %d:%d",
                                     gameTurn, player.GetID(), op->GetOpDef().OpName.c_str(),
                                     bestUnit->GetDefinition()->GetUnitType(), startLocation.x, startLocation.y,
                                     target.Location.x, target.Location.y, bestUnit->GetLocation().x, bestUnit->GetLocation().y);
                    }
                }

                if (bestUnit->GetLocation() == target.Location) bestUnit->FinishMoves();
                if (startLocation != bestUnit->GetLocation() && log) {
                    log->Message("%d, %d, %s, Operation Pillage City, %s, From %d:%d, Goal: %d:%d, Move %d:%d",
                                 gameTurn, player.GetID(), op->GetOpDef().OpName.c_str(),
                                 bestUnit->GetDefinition()->GetUnitType(), startLocation.x, startLocation.y,
                                 target.Location.x, target.Location.y, bestUnit->GetLocation().x, bestUnit->GetLocation().y);
                }
            }
        }
    }
    (void)movePoint;
}

} // namespace GameCore::AI::BehaviorTree

#include "Civ6/Src/GameCore/XP2/Common/FreeCities_Instance.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RiverAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/SharedData.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/inc/GameCore/GENERALIZEDASSIGNMENT_ALGORITHM/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/FreeCities_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/FreeCities_Manager.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/WallAttack.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_RangeAttack.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IDList.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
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
