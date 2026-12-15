#include "GameCore/AI/BehaviorTree/OperationChangeTarget.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/UnitAiType.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "RecycledIDContainer.hpp"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26fdac0
GameCore::AI::BehaviorTree::ACTION_STATE OperationChangeTarget::Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    using enum ACTION_STATE;
    auto& state = data.get<OperationChangeTargetData>();
    state.Fighting = state.SwapTarget = false;
    auto* operation = currentTree.EditOperation();
    if (!operation) return BT_ERROR;
    if (!operation->IsTargetValid(false) ||
        (state.AlwaysSwap.Get() && *state.AlwaysSwap.Get() && operation->HasBackupTarget())) {
        state.SwapTarget = operation->HasBackupTarget();
        if (!state.SwapTarget) return BT_FAILURE;
        operation->SwitchToBackupTarget();
        return BT_SUCCESS;
    }
    if (state.FailOnInvalid.Get() && *state.FailOnInvalid.Get() &&
        !operation->MeetsMinimumRequirements()) return BT_FAILURE;

    if (const auto* tag = state.RequiredAiTag.Get()) {
        const auto hash = Utilities::MakeHash(tag->c_str());
        UnitAITypes required{-1};
        for (const auto& type : Definitions::GetUnitAiTypeDefinitions()) {
            if (type->GetAiTypeHash() == hash) {
                required = UnitAITypes(type->GetCollectionIndex());
                break;
            }
        }
        bool found = false;
        for (const auto& team : *operation) {
            for (auto id : team) {
                const auto* unit = RecycledIDContainer<const Unit::Instance>::Find(owner.GetUnits()->units, id);
                if (!unit) continue;
                const auto& production = owner.GetGrandStrategicAI().GetUnitProduction();
                if (!production.HasUnitAiType(UnitTypes(unit->GetType()), required)) continue;
                found = true;
                const auto* planner = unit->GetAiPlanner();
                if (planner && planner->CanReach(operation->GetTargetPoint(), 1, true, 0, nullptr))
                    return BT_SUCCESS;
            }
        }
        if (!found) return BT_FAILURE;
    }

    const auto* enemy = int(operation->GetEnemyPlayer()) == -1 ? nullptr :
        owner.game->GetPlayer(int(operation->GetEnemyPlayer()));
    auto advantage = [&](const auto& input, int fallback) {
        const auto& military = owner.GetMilitaryAI();
        FixedPointT<8> multiplier, strength;
        if (const auto* value = input.Get()) multiplier = *value;
        else multiplier = fallback;
        strength = operation->GetTargetStrength();
        return military.GetOperationAdvantage(multiplier, enemy, strength);
    };
    const auto swap = advantage(state.StrengthWithBackup, 0);
    const auto fail = advantage(state.StrengthForFailure, -1);
    if (operation->GetTargetStrength() <= 0) return BT_SUCCESS;
    auto tooWeak = [&](FixedPointT<8> offset) {
        const int strength = operation->GetCombatStrength();
        const auto adjustment = offset.AsInt();
        return strength < int(unsigned(adjustment) + unsigned(operation->GetTargetStrength()));
    };
    if (tooWeak(swap) && operation->HasBackupTarget()) {
        state.SwapTarget = true;
        operation->SwitchToBackupTarget();
    } else if (!operation->HasBackupTarget() && tooWeak(fail)) {
        return BT_FAILURE;
    }
    return BT_SUCCESS;
}

// XP2 pending 0x26fe1a0
const char * OperationChangeTarget::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26fe1a0: push   rbx
    0x26fe1a1: mov    rbx,rcx
    0x26fe1a4: cmp    BYTE PTR [rdi+0x50],0x0
    0x26fe1a8: je     26fe1b3
    0x26fe1aa: lea    rsi,[rip+0x809235]        # 2f073e6 <typeinfo name for GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_13+0x3e6>
    0x26fe1b1: jmp    26fe1d7
    0x26fe1b3: cmp    BYTE PTR [rdi+0x51],0x0
    0x26fe1b7: je     26fe1c2
    0x26fe1b9: lea    rsi,[rip+0x80923e]        # 2f073fe <typeinfo name for GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_13+0x3fe>
    0x26fe1c0: jmp    26fe1d7
    0x26fe1c2: cmp    esi,0x3
    0x26fe1c5: jne    26fe1d0
    0x26fe1c7: lea    rsi,[rip+0x809240]        # 2f0740e <typeinfo name for GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_13+0x40e>
    0x26fe1ce: jmp    26fe1d7
    0x26fe1d0: lea    rsi,[rip+0x82885d]        # 2f26a34 <GameCore::Configuration::Game::CurrentVersion+0x1158>
    0x26fe1d7: mov    rdi,rbx
    0x26fe1da: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26fe1df: mov    rdi,rbx
    0x26fe1e2: pop    rbx
    0x26fe1e3: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x26fe1a0);
}

// Linux XP2 RVA 0x26fe1f0
void OperationChangeTarget::Execute(NodeData&, BehaviorTree& currentTree, Manager&, Player::Instance&) {
    currentTree.GetOperation();
}

} // namespace GameCore::AI::BehaviorTree
