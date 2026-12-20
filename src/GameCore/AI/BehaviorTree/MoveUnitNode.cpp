#include "Simulation/CityTransfer/Roster.hpp"
#include "GameCore/AI/BehaviorTree/MoveUnitNode.hpp"
#include "Simulation/Initialization/GrantPlayer.hpp"
#include "GameCore/Game/Initialization.hpp"

#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/InfluenceMap.hpp"
#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Unit/Operations/Movement.hpp"

namespace GameCore::AI::BehaviorTree {
namespace {
bool enabled(SharedData<const bool>& field) {
    return !field.Get() || *field.Get();
}

void releaseUnit(const Player::Instance& owner, Unit::Instance& unit) {
    unit.SetAiController(UINT32_MAX);
    if (auto* view = owner.GetAiControlManager().findUnit(unit.GetID()))
        view->controller = unit.GetAiController();
}

Unit::Operations::Manager& moveOperations(const Player::Instance& player, Unit::Instance& unit) {
    return player.game->commands->worlds.formation->operations(unit);
}

void issueMove(Player::Instance& player, Unit::Instance& unit, PlotCoord target, int flags) {
    auto& swap = moveOperations(player, unit);
    swap.Add(Unit::Operations::SwapUnits::MakeRequest(*swap.context.registry, target.x, target.y, flags));
    auto& move = moveOperations(player, unit);
    move.Add(Unit::Operations::MoveTo::MakeRequest(move.context, target.x, target.y, flags));
}
} // namespace

// Linux XP2 RVA 0x26d8180
ACTION_STATE MoveUnitNode::Update(NodeData& data, const Player::Instance& owner, BehaviorTree& tree) {
    using enum ACTION_STATE;
    auto& fields = data.get<MoveUnitData>();
    const unsigned range = fields.Range.Get() ? *fields.Range.Get() : 0;
    std::vector<unsigned> ids;
    auto find = [&](unsigned id) { return owner.roster->grants.FindByID(id); };
    if (!fields.Location.Get() && fields.UnitList.Get()) {
        fields.ChosenUnit = UINT32_MAX;
        if (enabled(fields.Release)) {
            for (const auto& item : *fields.UnitList.Get())
                if (auto* unit = find(item.Item)) releaseUnit(owner, *unit);
        }
        return BT_SUCCESS;
    }
    if (const auto* list = fields.UnitList.Get()) {
        for (const auto& item : *list) ids.push_back(item.Item);
    } else {
        owner.GetAiControlManager().GetMyUnits(tree.GetControlId(), ids);
    }
    if (ids.empty()) {
        fields.ChosenUnit = UINT32_MAX;
        return BT_SUCCESS;
    }

    const auto target = fields.Location.Get() ? PlotCoord::Copy(*fields.Location.Get()) : PlotCoord::Default();
    const bool allowDanger = enabled(fields.AllowDanger);
    const bool safe = !target.IsValid() || allowDanger || !owner.GetInfluenceMap().GetInfluence(target);
    if (fields.ChosenUnit != UINT32_MAX && fields.ChosenUnit != 0) {
        auto* unit = find(fields.ChosenUnit);
        if (unit && !unit->operations.IsDelayedDeath()) {
            const auto* planner = unit->GetAiPlanner();
            if (!planner) return BT_FAILURE;
            if (!planner->CanReach(target, 1, false, range, nullptr)) return BT_RUNNING;
            if (!safe) fields.ChosenUnit = UINT32_MAX;
            return BT_SUCCESS;
        }
    }

    fields.ChosenUnit = UINT32_MAX;
    if (!target.IsValid()) {
        for (auto id : ids) {
            auto* unit = find(id);
            if (!unit || !unit->GetAiGoal().IsValid()) continue;
            const auto* planner = unit->GetAiPlanner();
            if (planner && planner->CanReach(unit->GetAiGoal(), 1, false, 0, nullptr) &&
                !allowDanger && owner.GetInfluenceMap().GetInfluence(unit->GetAiGoal())) continue;
            if (!planner || !planner->CanReach(unit->GetAiGoal(), 1, true, 0, nullptr)) return BT_RUNNING;
        }
        return BT_SUCCESS;
    }

    Unit::Instance* best = nullptr;
    int turns = 0;
    bool movesLeft = false;
    for (auto id : ids) {
        auto* unit = find(id);
        if (!unit || unit->operations.IsDelayedDeath()) continue;
        const auto* planner = unit->GetAiPlanner();
        if (planner && planner->CanReach(target, 1, false, 0, nullptr)) {
            // A one-turn arrival without spare moves keeps any earlier candidate.
            if (!movesLeft && planner->CanReach(target, 1, true, 0, nullptr)) {
                best = unit;
                movesLeft = true;
            } else if (!best) {
                best = unit;
            }
            turns = 1;
        } else if (safe && (!best || turns > 1)) {
            const Simulation::SkipTurn::MoveExecution preview(moveOperations(owner, *unit));
            const int estimate = preview.TestMoveTo(PlotCoord::Copy(target), 0x1000);
            if (estimate > 0 && (!best || estimate < turns)) {
                best = unit;
                turns = estimate;
            }
        }
    }
    if (!best) return BT_FAILURE;
    fields.ChosenUnit = best->GetID();
    if (!movesLeft) return BT_RUNNING;
    if (enabled(fields.Release)) releaseUnit(owner, *best);
    return BT_SUCCESS;
}

// XP2 pending 0x26d8810
const char * MoveUnitNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26d8810: push   rbp
    0x26d8811: push   r14
    0x26d8813: push   rbx
    0x26d8814: mov    rbx,rcx
    0x26d8817: mov    ebp,esi
    0x26d8819: mov    r14,rdi
    0x26d881c: lea    rsi,[rip+0x72452f]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x26d8823: mov    rdi,rbx
    0x26d8826: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26d882b: test   ebp,ebp
    0x26d882d: je     26d886a
    0x26d882f: cmp    ebp,0x3
    0x26d8832: je     26d886a
    0x26d8834: cmp    DWORD PTR [r14+0x50],0xffffffff
    0x26d8839: je     26d886a
    0x26d883b: add    r14,0x10
    0x26d883f: mov    rdi,r14
    0x26d8842: call   1e07be0 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get() const@plt>
    0x26d8847: test   rax,rax
    0x26d884a: je     26d886a
    0x26d884c: mov    rdi,r14
    0x26d884f: call   1e07be0 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get() const@plt>
    0x26d8854: mov    edx,DWORD PTR [rax]
    0x26d8856: mov    ecx,DWORD PTR [rax+0x4]
    0x26d8859: lea    rsi,[rip+0x82c68d]        # 2f04eed <typeinfo name for GameCore::AI::BehaviorTree::NearestCityJob+0x2d>
    0x26d8860: xor    eax,eax
    0x26d8862: mov    rdi,rbx
    0x26d8865: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26d886a: mov    rdi,rbx
    0x26d886d: pop    rbx
    0x26d886e: pop    r14
    0x26d8870: pop    rbp
    0x26d8871: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x26d8810);
}

// Linux XP2 RVA 0x26d8880
void MoveUnitNode::Execute(NodeData& data, BehaviorTree& tree, Manager&, Player::Instance& player) {
    auto& fields = data.get<MoveUnitData>();
    const bool allowDanger = enabled(fields.AllowDanger);
    const unsigned range = fields.Range.Get() ? *fields.Range.Get() : 0;
    const int flags = allowDanger ? 0x1000 : 0x100a;
    if (!player.IsAI(player.game->config)) return;
    if (fields.ChosenUnit != UINT32_MAX) {
        auto* unit = player.EditUnits()->FindByID(fields.ChosenUnit);
        if (!unit || unit->operations.IsDelayedDeath() || !fields.Location.Get()) return;
        auto target = PlotCoord::Copy(*fields.Location.Get());
        if (const auto* planner = unit->GetAiPlanner())
            planner->CanReach(target, 1, false, range, &target);
        player.roster->manager.SetProcessedTurn(unit->GetID(), true);
        if (!allowDanger && player.GetInfluenceMap().GetInfluence(target)) return;
        if (unit->GetLocation() != target) issueMove(player, *unit, target, flags);
        return;
    }

    std::vector<unsigned> ids;
    player.GetAiControlManager().GetMyUnits(tree.GetControlId(), ids);
    for (auto id : ids) {
        auto* unit = player.EditUnits()->FindByID(id);
        if (!unit || !unit->GetAiGoal().IsValid() || unit->GetLocation() == unit->GetAiGoal()) continue;
        player.roster->manager.SetProcessedTurn(id, true);
        const auto target = unit->GetAiGoal();
        if (unit->GetLocation() == target) continue;
        if (!allowDanger && player.GetInfluenceMap().GetInfluence(target)) {
            const auto* planner = unit->GetAiPlanner();
            if (!planner || !planner->CanReach(target, 1, true, 0, nullptr)) continue;
        }
        issueMove(player, *unit, target, flags);
    }
}

} // namespace GameCore::AI::BehaviorTree
