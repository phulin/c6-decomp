#include "GameCore/City/Instance.hpp"
#include "GameCore/AI/BehaviorTree/IsCityThreatenedNode.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26f4ae0
ACTION_STATE IsCityThreatenedNode::Update(NodeData&, ACTION_STATE, bool,
                                          const Player::Instance& owner, BehaviorTree& currentTree) {
    using enum ACTION_STATE;
    const auto* operation = currentTree.GetOperation();
    if (!operation) return BT_FAILURE;
    if (operation->IsFinished()) return BT_SUCCESS;
    const PlotCoord target = operation->GetTargetPoint();
    if (!target.IsValid()) return BT_SUCCESS;

    auto& game = *owner.game;
    const auto* builder = game.map_instance ? &game.map_instance->GetImprovementBuilder() : game.GetSignals().build;
    if (!builder) return BT_FAILURE;
    const auto* plot = builder->yields.map.GetPlot(target);
    if (!plot) return BT_FAILURE;
    const auto id = Simulation::TeleportOperations::GetOwningCity(builder->yields.plots.at(plot->index));
    const auto* city = City::CManager::GetCity(id, *builder);
    return city && city->HasCityBuildAI() && city->GetCityBuildAI().IsUnderThreat() ? BT_SUCCESS : BT_FAILURE;
}

// XP2 pending 0x26f4ba0
const char * IsCityThreatenedNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26f4ba0: cmp    esi,0x1
    0x26f4ba3: lea    rcx,[rip+0x8118a2]        # 2f0644c <typeinfo name for GameCore::AI::BehaviorTree::LaunchNukesNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_0+0x36c>
    0x26f4baa: lea    rax,[rip+0x8118ad]        # 2f0645e <typeinfo name for GameCore::AI::BehaviorTree::LaunchNukesNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_0+0x37e>
    0x26f4bb1: cmove  rax,rcx
    0x26f4bb5: ret
    */
    xp2::unimplemented(0x26f4ba0);
}

} // namespace GameCore::AI::BehaviorTree
