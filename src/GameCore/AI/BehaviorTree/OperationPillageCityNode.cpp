#include "GameCore/AI/BehaviorTree/SharedData.inl"
#include "FixedPointT.inl"
#include "GameCore/AI/BehaviorTree/OperationPillageCityNode.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/BehaviorTree/NodeData.hpp"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/AI/Functions.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/AI/Operation/OperationTeam.hpp"
#include "GameCore/AI/AiTarget.hpp"
#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Rules/Combat/Instance.hpp"
#include "GameCore/Rules/Combat/Functions.hpp"
#include "GameCore/Unit/IInstance.inl"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameCore/Unit/Operations/InsertMode.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/MoveTo.hpp"
#include "GameCore/Unit/Operations/Pillage.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "GameCore/Unit/Placement.hpp"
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
                static_cast<GameCore::IDType>(plot->GetCityAttributes().GetOwningCity().GetID()) != cityTargetId)
                continue;
            if (target.TargetType == GameCore::AI::TARGET_ENEMY_IMPROVEMENT && plot->IsImprovementPillaged())
                continue;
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
