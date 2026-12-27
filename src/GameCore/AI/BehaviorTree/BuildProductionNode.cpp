#include "GameCore/AI/BehaviorTree/SharedData.inl"
#include "GameCore/AI/BehaviorTree/BuildProductionNode.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/BehaviorTree/BuildProductionData.hpp"
#include "GameCore/AI/BehaviorTree/NodeData.hpp"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/IdList.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/Commands/Command.hpp"
#include "GameCore/Unit/Commands/DistrictProduction.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Unit/Commands/WonderProduction.hpp"
#include "GameCore/Unit/Instance.inl"
#include "GameCore/PlotCoord.hpp"
#include "Types/Vector.inl"
#include "au/GameCore/AI/BehaviorTree/BuildProductionNode.cpp.h"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26d42a0
void BuildProductionNode::Execute(
    NodeData & data,
    BehaviorTree &,
    Manager &,
    GameCore::Player::Instance & player) {
    if (player.IsHuman()) return;

    BuildProductionData & myData = data.BuildProduction;
    GameCore::Unit::Instance * unit = player.GetUnits().Find(myData.ChosenBuilder);
    const GameCore::PlotCoord & location = *myData.Location.Get();
    if (!unit) return;
    if (unit->IsDelayedDeath()) return;
    if (!(unit->GetLocation() == location)) return;

    const GameCore::Map::Instance * const map = GameCore::Context::Globals::GetMap();
    const GameCore::Map::Plot::Instance * const plot = map->GetPlot(location);
    if (plot->GetCityAttributes().GetWonderType() != static_cast<GameCore::BuildingTypes>(-1)) {
        GameCore::Unit::Commands::Request req = GameCore::Unit::Commands::WonderProduction::MakeRequest();
        if (GameCore::Unit::Commands::Manager::Edit().CanStart(unit, req, false, nullptr)) {
            GameCore::Unit::Commands::Manager::Edit().Start(unit, req);
        }
    }
    if (plot->GetCityAttributes().GetDistrictType() != static_cast<GameCore::DistrictTypes>(-1)) {
        GameCore::Unit::Commands::Request req = GameCore::Unit::Commands::DistrictProduction::MakeRequest();
        if (GameCore::Unit::Commands::Manager::Edit().CanStart(unit, req, false, nullptr)) {
            GameCore::Unit::Commands::Manager::Edit().Start(unit, req);
        }
    }
}

// Linux XP2 RVA 0x26d3fc0
ACTION_STATE BuildProductionNode::Update(
    NodeData & data,
    const GameCore::Player::Instance & owner,
    BehaviorTree & currentTree) {
    BuildProductionData & myData = data.BuildProduction;
    if (!myData.Location.Get()) return ACTION_STATE::BT_ERROR;

    myData.ChosenBuilder = UINT32_MAX;
    const GameCore::PlotCoord & location = *myData.Location.Get();
    const GameCore::Map::Instance * const map = GameCore::Context::Globals::GetMap();
    const GameCore::Map::Plot::Instance * const plot = map->GetPlot(location);
    if (plot->GetCityAttributes().GetWonderType() != static_cast<GameCore::BuildingTypes>(-1)) {
        if (owner.GetUnitModifiedWonderPercent() <= 0) {
            return ACTION_STATE::BT_FAILURE;
        }
    } else if (plot->GetCityAttributes().GetDistrictType() != static_cast<GameCore::DistrictTypes>(-1)) {
        if (owner.GetUnitModifiedDistrictPercent() <= 0) {
            return ACTION_STATE::BT_FAILURE;
        }
    }

    GameCore::IdList myUnits;
    owner.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);
    if (myUnits.size() == 0) return ACTION_STATE::BT_SUCCESS;

    myData.ChosenBuilder = UINT32_MAX;
    GameCore::Unit::Instance * chosenBuilder = nullptr;
    bool hasUnitOnWay = false;
    for (auto it = myUnits.begin(); it != myUnits.end(); ++it) {
        GameCore::Unit::Instance * builder = owner.GetUnits().Find(*it);
        if (builder && builder->GetBuildCharges() > 0) {
            if (builder->GetLocation() == location ||
                (builder->GetAiPlanner() &&
                 builder->GetAiPlanner()->CanReach(location, 1, true, 0, nullptr))) {
                myData.ChosenBuilder = builder->GetID();
                chosenBuilder = builder;
                break;
            } else if (builder->GetAiPlanner() &&
                       builder->GetAiPlanner()->CanReach(location, 1, false, 0, nullptr)) {
                hasUnitOnWay = true;
            }
        }
    }

    if (myData.ChosenBuilder == UINT32_MAX) {
        if (hasUnitOnWay) return ACTION_STATE::BT_RUNNING;
        return ACTION_STATE::BT_FAILURE;
    }
    if (!myData.Release.Get() || *myData.Release.Get()) {
        chosenBuilder->SetAiController(UINT32_MAX);
    }
    return ACTION_STATE::BT_SUCCESS;
}

} // namespace GameCore::AI::BehaviorTree
