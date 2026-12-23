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
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameCore/Unit/Operations/InsertMode.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/MoveTo.hpp"
#include "GameCore/Unit/Operations/Pillage.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "GameCore/Unit/Placement.hpp"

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
    bool pillageDistricts = true;
    if (myData.PillageDistricts.Get()) pillageDistricts = *myData.PillageDistricts.Get();
    bool pillageImprovements = true;
    if (myData.PillageImprovements.Get()) pillageImprovements = *myData.PillageImprovements.Get();
    bool getGoodyHuts = true;
    if (myData.GoodyHuts.Get()) getGoodyHuts = *myData.GoodyHuts.Get();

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

    const GameCore::Map::Plot::Instance* targetPlot = map->GetPlot(op->GetTargetPoint());
    GameCore::IDType cityTargetId = targetPlot
        ? static_cast<GameCore::IDType>(targetPlot->GetCityAttributes().GetOwningCity().GetID())
        : static_cast<GameCore::IDType>(-1);

    bool pillageDistricts = true;
    if (myData.PillageDistricts.Get()) pillageDistricts = *myData.PillageDistricts.Get();
    bool pillageImprovements = true;
    if (myData.PillageImprovements.Get()) pillageImprovements = *myData.PillageImprovements.Get();
    bool getGoodyHuts = true;
    if (myData.GoodyHuts.Get()) getGoodyHuts = *myData.GoodyHuts.Get();

    GameCore::Interfaces::ILogFile1* log =
        GameCore::Context::Globals::GetLogging()->GetLogFile(0x52137a3f);
    const int gameTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
    for (const GameCore::AI::AiTarget& target : player.GetTargets()) {
        if (!(pillageImprovements && target.TargetType == GameCore::AI::TARGET_ENEMY_IMPROVEMENT) &&
            !(pillageDistricts && target.TargetType == GameCore::AI::TARGET_ENEMY_PASSIVE_DISTRICT) &&
            !(getGoodyHuts && target.TargetType == GameCore::AI::TARGET_GOODY_HUT))
            continue;

        GameCore::PlotCoord bestMoveLocation;
        const GameCore::Map::Plot::Instance* const plot = map->GetPlot(target.Location);
        const bool pillagingWater = plot->IsWater();
        if (cityTargetId != -1 &&
            static_cast<GameCore::IDType>(plot->GetCityAttributes().GetOwningCity().GetID()) != cityTargetId)
            continue;
        if (target.TargetType == GameCore::AI::TARGET_ENEMY_IMPROVEMENT && plot->IsImprovementPillaged())
            continue;
        if (target.TargetType == GameCore::AI::TARGET_ENEMY_PASSIVE_DISTRICT &&
            (!plot->GetCityAttributes().IsDistrictComplete() ||
             plot->GetCityAttributes().IsDistrictPillaged() ||
             plot->GetCityAttributes().GetWonderType() != GameCore::BuildingTypes{-1}))
            continue;

        int bestDistance = 0;
        GameCore::Unit::Instance* bestUnit = nullptr;
        bool bestUnitIsCoastalRaider = false;
        for (const GameCore::AI::Operation::OperationTeam& team : *op) {
            for (const unsigned int& unitId : team) {
                GameCore::Unit::Instance* unit = player.GetUnits().Find(unitId);
                if (!unit) continue;
                if (unit->GetDomain() == GameCore::DomainTypes::DOMAIN_LAND && !pillagingWater) continue;
                if (unit->GetBombardCombat() > 0) continue;
                if (unit->GetFormation()->GetUnitCount() > 1) continue;
                if (unit->IsDelayedDeath()) continue;
                if (!(unit->GetMovesRemaining() > GameCore::FixedPoint(0))) continue;
                if (target.TargetType != GameCore::AI::TARGET_GOODY_HUT &&
                    !GameCore::Rules::Combat::Get().CanPillage(unit))
                    continue;
                if (unit->GetLocation() != target.Location) continue;

                if (!GameCore::Unit::Operations::Manager::Get().CanStart(
                        unit, GameCore::Unit::Operations::Pillage::MakeRequest(), nullptr, false, nullptr))
                    continue;

                GameCore::FixedPoint movesRemaining = unit->GetFormation()->GetMovesRemaining();
                GameCore::Rules::Combat::Get().GetMinimumCoastalRaidMovement(unit);
                bool coastalRaider = false;
                if (unit->GetDomain() == GameCore::DomainTypes::DOMAIN_SEA)
                    coastalRaider = unit->GetCombatModifiers().CanConductRaid();

                const GameCore::PlotCoord& curLocation = unit->GetLocation();
                int distToTarget = map->GetPlotDistance(target.Location, curLocation);
                int pillageMovesNeeded = 2 * movesRemaining.AsInt();
                if (distToTarget >= pillageMovesNeeded &&
                    target.TargetType != GameCore::AI::TARGET_GOODY_HUT)
                    continue;

                GameCore::PlotCoord moveLocation;
                bool canReach = unit->GetAiPlanner() &&
                    unit->GetAiPlanner()->CanReach(target.Location, 2, true, coastalRaider, &moveLocation);
                if (canReach) {
                    canReach = GameCore::Unit::Placement::IsValidLocation(
                        unit->GetFormation(), moveLocation, 0, nullptr, 0x7fffffff, {});
                }

                if (canReach) {
                    if (bestMoveLocation.IsValid() &&
                        map->GetPlotDistance(curLocation, moveLocation) >= bestDistance)
                        continue;
                    bestDistance = map->GetPlotDistance(curLocation, moveLocation);
                    bestMoveLocation = moveLocation;
                    bestUnitIsCoastalRaider = coastalRaider;
                    bestUnit = unit;
                } else {
                    if (target.TargetType != GameCore::AI::TARGET_GOODY_HUT) continue;
                    if (bestMoveLocation.IsValid() &&
                        map->GetPlotDistance(curLocation, target.Location) >= bestDistance)
                        continue;
                    bestDistance = map->GetPlotDistance(curLocation, target.Location);
                    bestMoveLocation = target.Location;
                    bestUnitIsCoastalRaider = coastalRaider;
                    bestUnit = unit;
                }
            }
        }

        if (!bestMoveLocation.IsValid() || !bestUnit) continue;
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
                             bestUnit->GetDefinition()->GetUnitType(), bestUnit->GetLocation().x, bestUnit->GetLocation().y,
                             target.Location.x, target.Location.y, bestMoveLocation.x, bestMoveLocation.y);
            }
        } else if (bestUnit->GetLocation() == target.Location) {
            GameCore::Unit::Operations::Manager::Edit().Add(
                bestUnit, GameCore::Unit::Operations::Pillage::MakeRequest(),
                GameCore::Unit::Operations::USE_REQUEST);
            if (log) {
                log->Message("%d, %d, %s, Operation Pillage City, %s, From %d:%d, Goal: %d:%d, Move %d:%d",
                             gameTurn, player.GetID(), op->GetOpDef().OpName.c_str(),
                             bestUnit->GetDefinition()->GetUnitType(), bestUnit->GetLocation().x, bestUnit->GetLocation().y,
                             target.Location.x, target.Location.y, bestMoveLocation.x, bestMoveLocation.y);
            }
        }

        if (bestUnit->GetLocation() == target.Location) bestUnit->FinishMoves();
        if (log && bestUnit->GetLocation() != startLocation) {
            log->Message("%d, %d, %s, Operation Pillage City, %s, From %d:%d, Goal: %d:%d, Move %d:%d",
                         gameTurn, player.GetID(), op->GetOpDef().OpName.c_str(),
                         bestUnit->GetDefinition()->GetUnitType(), bestUnit->GetLocation().x, bestUnit->GetLocation().y,
                         target.Location.x, target.Location.y, bestMoveLocation.x, bestMoveLocation.y);
        }
    }
    (void)movePoint;
}

} // namespace GameCore::AI::BehaviorTree
