#include "Simulation/CityTransfer/Roster.hpp"
#include "GameCore/AI/BehaviorTree/BuildImprovementNode.hpp"
#include "Simulation/Initialization/GrantPlayer.hpp"
#include "GameCore/Game/Initialization.hpp"

#include "BuilderSelection.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Unit/Operations/BuildImprovement.hpp"
#include "GameCore/Unit/Operations/Pillage.hpp"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26d3340
ACTION_STATE BuildImprovementNode::Update(NodeData& data, const Player::Instance& owner, BehaviorTree& tree) {
    using enum ACTION_STATE;
    auto& state = data.get<BuildImprovementData>();
    state.Repairing = false;
    const auto ids = Simulation::BuilderSelection::candidates(owner, tree, state.WorkerList.Get());
    const auto& trigger = tree.GetTrigger();
    const bool route = trigger.City && trigger.CityId.IsValid();
    const auto* list = state.ImprovementList.Get();
    const auto* goal = state.ImprovementLocation.Get();
    if (ids.empty() || ((!list || list->empty()) && !route) || !goal || !goal->IsValid()) return BT_FAILURE;
    const auto* target = state.BuilderLocation.Get() ? state.BuilderLocation.Get() : goal;
    const auto result = Simulation::BuilderSelection::select(owner, ids, target, false, state.ChosenBuilder);
    if (result != BT_SUCCESS) return result;

    const auto& map = *Context::Globals::GetMap();
    const auto* site = map.grid.GetPlot(*goal);
    state.ChosenImprovement = ImprovementTypes{-1};
    if (site && list) {
        const auto& tile = map.GetImprovementYields().plots.at(site->index);
        for (const auto& row : *list) {
            if (tile.GetImprovementType() == int(row.Item) && tile.IsImprovementPillaged()) {
                state.Repairing = true;
            } else if (tile.GetDistrictType() != -1 ||
                       !map.GetImprovementBuilder().CanHaveImprovement(*site, int(row.Item), owner.GetID(), true)) {
                continue;
            }
            state.ChosenImprovement = row.Item;
            break;
        }
    }
    const bool success = route || state.ChosenImprovement != ImprovementTypes{-1};
    if (!success || !state.Release.Get() || *state.Release.Get()) Simulation::BuilderSelection::release(owner, state.ChosenBuilder);
    return success ? BT_SUCCESS : BT_FAILURE;
}

// XP2 pending 0x26d3750
const char * BuildImprovementNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26d3750: push   rbp
    0x26d3751: push   r14
    0x26d3753: push   rbx
    0x26d3754: mov    rbx,rcx
    0x26d3757: mov    ebp,esi
    0x26d3759: mov    r14,rdi
    0x26d375c: lea    rsi,[rip+0x7295ef]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x26d3763: mov    rdi,rbx
    0x26d3766: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26d376b: cmp    ebp,0x3
    0x26d376e: je     26d37cb
    0x26d3770: cmp    DWORD PTR [r14+0x54],0xffffffff
    0x26d3775: je     26d3787
    0x26d3777: cmp    BYTE PTR [r14+0x58],0x0
    0x26d377c: je     26d3798
    0x26d377e: lea    rsi,[rip+0x8313b0]        # 2f04b35 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x5f5>
    0x26d3785: jmp    26d379f
    0x26d3787: lea    rsi,[rip+0x8313d6]        # 2f04b64 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x624>
    0x26d378e: mov    rdi,rbx
    0x26d3791: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26d3796: jmp    26d37cb
    0x26d3798: lea    rsi,[rip+0x8313ae]        # 2f04b4d <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x60d>
    0x26d379f: mov    rdi,rbx
    0x26d37a2: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26d37a7: call   1ef55e0 <GameCore::Definitions::GetImprovementDefinitions()@plt>
    0x26d37ac: mov    esi,DWORD PTR [r14+0x54]
    0x26d37b0: mov    rdi,rax
    0x26d37b3: call   1ea5480 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::At(unsigned int) const@plt>
    0x26d37b8: mov    rdi,rax
    0x26d37bb: call   1e05ac0 <GameCore::Definition::Improvement::GetImprovementType() const@plt>
    0x26d37c0: mov    rdi,rbx
    0x26d37c3: mov    rsi,rax
    0x26d37c6: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x26d37cb: mov    rdi,rbx
    0x26d37ce: pop    rbx
    0x26d37cf: pop    r14
    0x26d37d1: pop    rbp
    0x26d37d2: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x26d3750);
}

// Linux XP2 RVA 0x26d37e0
void BuildImprovementNode::Execute(NodeData& data, BehaviorTree& tree, Manager&, Player::Instance& player) {
    const auto& trigger = tree.GetTrigger();
    const bool route = trigger.City && trigger.CityId.IsValid();
    if (player.game->GetConfiguration(player.GetID()).IsHuman()) return;
    auto& state = data.get<BuildImprovementData>();
    auto* unit = player.EditUnits()->FindByID(state.ChosenBuilder);
    const auto* goal = state.ImprovementLocation.Get();
    const auto* target = state.BuilderLocation.Get() ? state.BuilderLocation.Get() : goal;
    if (!unit || unit->operations.IsDelayedDeath() || !goal || unit->GetLocation() != *target) return;
    const int type = int(state.ChosenImprovement);
    if (type == -1 && !route) return;
    auto& orders = player.game->commands->worlds.formation->operations(*unit);
    Simulation::SkipTurn::Request request;
    if (type == -1)
        Unit::Operations::XP2::BuildRoute::MakeRequest(*orders.context.registry, request);
    else if (*target != *goal)
        Unit::Operations::XP2::BuildImprovementAdjacent::MakeRequest(*orders.context.registry, type, *goal, request);
    else if (state.Repairing)
        Unit::Operations::Repair::MakeRequest(*orders.context.registry, type, request);
    else
        Unit::Operations::BuildImprovement::MakeRequest(orders.context, type, request);
    orders.Add(request);
}

} // namespace GameCore::AI::BehaviorTree

namespace Simulation::BuilderSelection {

IdList candidates(const GameCore::Player::Instance& owner, GameCore::AI::BehaviorTree::BehaviorTree& tree,
                  const PriorityList<unsigned>* list) {
    IdList ids;
    if (list) {
        for (const auto& item : *list) ids.push_back(item.Item);
    } else {
        owner.GetAiControlManager().GetMyUnits(tree.GetControlId(), ids);
    }
    return ids;
}

ACTION_STATE select(const GameCore::Player::Instance& owner, const IdList& ids, const PlotCoord* target,
                    bool skipDying, IDType& chosen) {
    using enum ACTION_STATE;
    chosen = UINT32_MAX;
    auto result = BT_FAILURE;
    for (const auto id : ids) {
        const auto* unit = owner.roster->grants.FindByID(id);
        if (!unit || (skipDying && unit->operations.IsDelayedDeath()) ||
            Simulation::Builder::GetBuildCharges(*unit) <= 0) continue;
        if (target && unit->GetLocation() != *target) {
            const auto* planner = unit->GetAiPlanner();
            if (!planner) continue;
            if (!planner->CanReach(*target, 1, true, 0, nullptr)) {
                if (planner->CanReach(*target, 1, false, 0, nullptr)) result = BT_RUNNING;
                continue;
            }
        }
        chosen = unit->GetID();
        return BT_SUCCESS;
    }
    return result;
}

void release(const GameCore::Player::Instance& player, IDType id) {
    if (auto* unit = player.roster->grants.FindByID(id)) {
        unit->SetAiController(UINT32_MAX);
        if (auto* view = player.GetAiControlManager().findUnit(id)) view->controller = unit->GetAiController();
    }
}

} // namespace Simulation::BuilderSelection
