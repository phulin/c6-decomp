#include "GameCore/AI/BehaviorTree/SharedData.inl"
#include "GameCore/AI/Control/Handle.inl"

#include "GameCore/AI/BehaviorTree/PurchasePlotNode.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/BehaviorTree/NodeData.hpp"
#include "GameCore/AI/Control/Factory.hpp"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/AI/Control/PurchasePlotContract.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "au/GameCore/AI/BehaviorTree/PurchasePlotNode.cpp.h"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26df930
ACTION_STATE PurchasePlotNode::Update(
    NodeData & data,
    const GameCore::Player::Instance & owner,
    BehaviorTree & currentTree) {
    PurchasePlotData & myData = data.PurchasePlot;
    myData.MakeContract = false;

    if (!myData.Position.Get()) return ACTION_STATE::BT_ERROR;
    const bool hasValidPosition = myData.Position.Get()->IsValid();
    ACTION_STATE result = ACTION_STATE::BT_SUCCESS;
    if (!hasValidPosition) return result;

    if (myData.PlotContract && currentTree.GetContract(myData.PlotContract) != nullptr) return ACTION_STATE::BT_RUNNING;

    const GameCore::Map::Instance * const map = GameCore::Context::Globals::GetMap();
    const GameCore::Map::Plot::Instance * const plot = map->GetPlot(*myData.Position.Get());
    const GameCore::PlayerTypes plotOwner = plot->GetOwner();
    const GameCore::PlayerTypes ownerId = owner.GetID();
    result = ACTION_STATE::BT_SUCCESS;
    if (plotOwner == ownerId) return result;
    result = ACTION_STATE::BT_FAILURE;
    if (plotOwner == static_cast<GameCore::PlayerTypes>(-1)) {
        myData.MakeContract = true;
        result = ACTION_STATE::BT_RUNNING;
        return result;
    }
    return result;
}

// Linux XP2 RVA 0x26dfb70
void PurchasePlotNode::Execute(
    NodeData & data,
    BehaviorTree & currentTree,
    Manager &,
    GameCore::Player::Instance & player) {
    if (player.IsHuman()) return;

    PurchasePlotData & myData = data.PurchasePlot;
    if (!myData.MakeContract) return;
    if (currentTree.GetContract(myData.PlotContract).As<GameCore::AI::Control::PurchasePlotContract>()) return;

    GameCore::AI::Control::Handle contract =
        GameCore::Context::Globals::GetGame()->GetGlobalAi().GetControlFactory().CreateContract(
            GameCore::AI::Control::ContractType::PurchasePlot);
    GameCore::AI::Control::PurchasePlotContract * plotContract =
        contract.As<GameCore::AI::Control::PurchasePlotContract>();
    if (!plotContract) return;

    const GameCore::AI::Control::ControlPriority priority = currentTree.GetRequestPriority();
    contract = plotContract->Initialize(
        *myData.Position.Get(),
        player.GetID(),
        currentTree.GetControlId(),
        static_cast<int>(priority));
    myData.ContractOwner = player.GetID();
    player.GetAiControlManager().SubmitContract(contract);
    currentTree.ManageContract(contract);
    myData.PlotContract = contract->GetId();
    if (myData.Contract.Get()) *myData.Contract.Get() = static_cast<int>(contract->GetId());
}

} // namespace GameCore::AI::BehaviorTree
