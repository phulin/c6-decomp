#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/AI/BehaviorTree/IsAtWarNode.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/AI/Operation/Relations.hpp"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26d6350
ACTION_STATE IsAtWarNode::Update(NodeData& data, ACTION_STATE, bool, const Player::Instance& owner, BehaviorTree& currentTree) {
    using enum ACTION_STATE;
    auto& state = data.get<IsAtWarData>();
    const auto* count = state.MinimumNeeded.Get();
    const int minimum = count ? *count : 1;
    const bool includeBarbarians = state.IncludeBarbarians.Get() && *state.IncludeBarbarians.Get();
    bool waitForTarget = state.WithOperationTarget.Get() && *state.WithOperationTarget.Get();
    const auto* operation = currentTree.GetOperation();
    if (waitForTarget && !operation) return BT_ERROR;
    const int target = waitForTarget ? int(operation->GetEnemyPlayer()) : -1;
    state.CurrentWars = 0;
    const auto& game = *owner.game;
    // 0x26d63da tests whether +0x30 is bound, then 0x26d63e8
    // reads +0x20 again. The actual SkipMinors value isn't read.
    if (state.SkipMinors.Get() && waitForTarget && !game.IsMajor(target)) return BT_SUCCESS;

    const auto* wars = Simulation::Diplomacy::operationRelations(game);
    const int player = owner.GetID();
    for (int other : game.GetAliveIDs()) {
        if (other == player || (!includeBarbarians && game.IsBarbarian(other))) continue;
        if (!game.GetPlayer(other) || !game.turn_state(other).IsAlive()) continue;
        if (!wars) throw std::logic_error("missing behavior tree diplomacy");
        if (!wars->IsAtWar(player, other)) continue;
        // 0x26d64f9 clears the filter once the target is encountered.
        if (other == target) waitForTarget = false;
        if (!waitForTarget && ++state.CurrentWars >= minimum) return BT_SUCCESS;
    }
    return BT_FAILURE;
}

// XP2 pending 0x26d6550
const char * IsAtWarNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26d6550: push   rbx
    0x26d6551: mov    rbx,rcx
    0x26d6554: mov    edx,DWORD PTR [rdi+0x40]
    0x26d6557: lea    rsi,[rip+0x82e724]        # 2f04c82 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x742>
    0x26d655e: xor    eax,eax
    0x26d6560: mov    rdi,rbx
    0x26d6563: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26d6568: mov    rdi,rbx
    0x26d656b: pop    rbx
    0x26d656c: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x26d6550);
}

} // namespace GameCore::AI::BehaviorTree
