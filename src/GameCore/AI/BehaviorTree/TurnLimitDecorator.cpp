#include "GameCore/AI/BehaviorTree/TurnLimitDecorator.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"

namespace GameCore::AI::BehaviorTree {
using enum ACTION_STATE;

// Linux XP2 RVA 0x26da800
ACTION_STATE TurnLimitDecorator::Update(DecisionState & decision, NodeData & data, const GameCore::Player::Instance & owner, BehaviorTree & currentTree) {
    auto& timer = data.get<TurnLimitData>();
    if (!timer.TurnLimit.Get()) return BT_ERROR;
    if (!timer.NumTurns) timer.NumTurns = currentTree.manager().currentTurn();
    return BT_READY;
}

// Linux XP2 RVA 0x26da840
unsigned int TurnLimitDecorator::ParentUpdate(ACTION_STATE & currentState, ACTION_STATE childState, unsigned int childIndex, NodeData & data, DecisionState & decision, const Manager& manager) {
    const auto& timer = data.get<TurnLimitData>();
    const int elapsed = static_cast<int>(static_cast<unsigned>(manager.currentTurn()) - timer.NumTurns);
    const auto* minimum = timer.TurnLimitIsMinimum.Get();
    auto state = childState;
    if (minimum && *minimum && childState != BT_FAILURE && childState != BT_ERROR &&
        elapsed <= *timer.TurnLimit.Get()) {
        state = BT_RUNNING;
    } else if (childState == BT_RUNNING && elapsed >= manager.adjustTurns(*timer.TurnLimit.Get())) {
        const auto* fail = timer.FailAtLimit.Get();
        state = !fail || *fail ? BT_FAILURE : BT_SUCCESS;
    }
    currentState = state;
    return childState == BT_READY ? 0 : decision.Jump;
}

// XP2 pending 0x26da920
const char * TurnLimitDecorator::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26da920: push   rbp
    0x26da921: push   r14
    0x26da923: push   rbx
    0x26da924: mov    r14,rcx
    0x26da927: mov    rbx,rdi
    0x26da92a: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26da92f: mov    rdi,rax
    0x26da932: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x26da937: mov    ebp,eax
    0x26da939: sub    ebp,DWORD PTR [rbx+0x30]
    0x26da93c: mov    rdi,rbx
    0x26da93f: call   1f6cfd0 <GameCore::AI::BehaviorTree::SharedData<int const>::Get() const@plt>
    0x26da944: test   rax,rax
    0x26da947: je     26da955
    0x26da949: mov    rdi,rbx
    0x26da94c: call   1f6cfd0 <GameCore::AI::BehaviorTree::SharedData<int const>::Get() const@plt>
    0x26da951: mov    ecx,DWORD PTR [rax]
    0x26da953: jmp    26da95a
    0x26da955: mov    ecx,0xffffffff
    0x26da95a: lea    rsi,[rip+0x82a5fe]        # 2f04f5f <typeinfo name for GameCore::AI::BehaviorTree::NearestCityJob+0x9f>
    0x26da961: xor    eax,eax
    0x26da963: mov    rdi,r14
    0x26da966: mov    edx,ebp
    0x26da968: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26da96d: mov    rdi,r14
    0x26da970: pop    rbx
    0x26da971: pop    r14
    0x26da973: pop    rbp
    0x26da974: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x26da920);
}

} // namespace GameCore::AI::BehaviorTree
