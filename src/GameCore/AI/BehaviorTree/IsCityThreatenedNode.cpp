#include "GameCore/AI/BehaviorTree/IsCityThreatenedNode.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "au/GameCore/AI/BehaviorTree/IsCityThreatenedNode.cpp.h"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26f4ae0
ACTION_STATE IsCityThreatenedNode::Update(NodeData &, ACTION_STATE, bool,
                                           const GameCore::Player::Instance &,
                                           BehaviorTree & currentTree) {
    const GameCore::AI::Operation::Operation * op = currentTree.GetOperation();
    if (!op) return ACTION_STATE::BT_FAILURE;
    if (op->IsFinished()) return ACTION_STATE::BT_SUCCESS;

    GameCore::PlotCoord goalLocation = op->GetTargetPoint();
    if (!goalLocation.IsValid()) return ACTION_STATE::BT_SUCCESS;

    const GameCore::Map::Plot::Instance * plot =
        GameCore::Context::Globals::GetMap()->GetPlot(goalLocation);
    const GameCore::Player::CityID cityId = plot->GetCityAttributes().GetOwningCity();
    const GameCore::City::Instance * city = GameCore::City::CManager::GetCity(cityId);
    if (!city) return ACTION_STATE::BT_FAILURE;

    return city->GetCityBuildAI().IsUnderThreat()
        ? ACTION_STATE::BT_SUCCESS
        : ACTION_STATE::BT_FAILURE;
}

} // namespace GameCore::AI::BehaviorTree
