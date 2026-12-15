#include "GameCore/AI/BehaviorTree/ClearPlotNode.hpp"
#include "Simulation/Initialization/GrantPlayer.hpp"
#include "GameCore/Game/Initialization.hpp"

#include "BuilderSelection.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26df560
ACTION_STATE ClearPlotNode::Update(NodeData& data, const Player::Instance& owner, BehaviorTree& tree) {
    auto& state = data.get<ClearPlotData>();
    const auto ids = Simulation::BuilderSelection::candidates(owner, tree, state.BuilderUnit.Get());
    return Simulation::BuilderSelection::select(owner, ids, state.PlotToClear.Get(), true, state.ChosenBuilder);
}

// XP2 pending 0x26df790
const char * ClearPlotNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26df790: push   r14
    0x26df792: push   rbx
    0x26df793: push   rax
    0x26df794: mov    rbx,rcx
    0x26df797: mov    r14,rdi
    0x26df79a: lea    rsi,[rip+0x71d5b1]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x26df7a1: mov    rdi,rbx
    0x26df7a4: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26df7a9: mov    edx,DWORD PTR [r14+0x40]
    0x26df7ad: lea    rsi,[rip+0x825b29]        # 2f052dd <typeinfo name for GameCore::AI::BehaviorTree::CheckPlotNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::$_0+0xad>
    0x26df7b4: xor    eax,eax
    0x26df7b6: mov    rdi,rbx
    0x26df7b9: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26df7be: mov    rdi,rbx
    0x26df7c1: add    rsp,0x8
    0x26df7c5: pop    rbx
    0x26df7c6: pop    r14
    0x26df7c8: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x26df790);
}

// Linux XP2 RVA 0x26df7d0
void ClearPlotNode::Execute(NodeData& data, BehaviorTree&, Manager&, Player::Instance& player) {
    auto& state = data.get<ClearPlotData>();
    auto* unit = player.EditUnits()->FindByID(state.ChosenBuilder);
    if (!unit || player.game->GetConfiguration(player.GetID()).IsHuman() || unit->operations.IsDelayedDeath()) return;
    const auto& map = *Context::Globals::GetMap();
    const auto* site = map.grid.GetPlot(unit->GetLocation());
    if (!site) return;
    auto& orders = player.game->commands->worlds.formation->operations(*unit);
    if (map.GetImprovementYields().plots.at(site->index).GetImprovementType() != -1)
        orders.Add(Unit::Operations::XP2::RemoveImprovement::MakeRequest(orders.context));
    else if (state.ResourceHarvesting.Get() && *state.ResourceHarvesting.Get())
        orders.Add(Unit::Operations::HarvestResource::MakeRequest(orders.context));
    else
        orders.Add(Unit::Operations::RemoveFeature::MakeRequest(orders.context));
    if (state.ReleaseWhenDone.Get() && *state.ReleaseWhenDone.Get())
        Simulation::BuilderSelection::release(player, state.ChosenBuilder);
}

} // namespace GameCore::AI::BehaviorTree
