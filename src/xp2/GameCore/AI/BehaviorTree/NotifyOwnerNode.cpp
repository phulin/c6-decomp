#include "xp2/GameCore/AI/BehaviorTree/NotifyOwnerNode.hpp"

namespace xp2::GameCore::AI::BehaviorTree {

// XP2 pending 0x26b23b0
GameCore::AI::BehaviorTree::ACTION_STATE NotifyOwnerNode::Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26b23b0: mov    eax,0x1
    0x26b23b5: ret
    */
    xp2::unimplemented(0x26b23b0);
}

// XP2 pending 0x26b23c0
const char * NotifyOwnerNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26b23c0: lea    rax,[rip+0x74a98b]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x26b23c7: ret
    */
    xp2::unimplemented(0x26b23c0);
}

// XP2 pending 0x26b23d0
void NotifyOwnerNode::Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x26b23d0: push   rbp
    0x26b23d1: push   r14
    0x26b23d3: push   rbx
    0x26b23d4: mov    rbx,rcx
    0x26b23d7: mov    r14,rsi
    0x26b23da: mov    rbp,rdi
    0x26b23dd: call   1f6cfd0 <GameCore::AI::BehaviorTree::SharedData<int const>::Get() const@plt>
    0x26b23e2: test   rax,rax
    0x26b23e5: je     26b23f3
    0x26b23e7: mov    rdi,rbp
    0x26b23ea: call   1f6cfd0 <GameCore::AI::BehaviorTree::SharedData<int const>::Get() const@plt>
    0x26b23ef: mov    ebp,DWORD PTR [rax]
    0x26b23f1: jmp    26b23f5
    0x26b23f3: xor    ebp,ebp
    0x26b23f5: mov    rdi,rbx
    0x26b23f8: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x26b23fd: lea    rbx,[rax+0x288]
    0x26b2404: mov    rdi,r14
    0x26b2407: call   1e6dd90 <GameCore::AI::BehaviorTree::BehaviorTree::GetTreeId() const@plt>
    0x26b240c: mov    rdi,rbx
    0x26b240f: mov    esi,eax
    0x26b2411: mov    edx,ebp
    0x26b2413: pop    rbx
    0x26b2414: pop    r14
    0x26b2416: pop    rbp
    0x26b2417: jmp    1fa0aa0 <GameCore::Message::SignalBase::ProtoSignal<void (unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::Dispatch(unsigned int, int)@plt>
    */
    xp2::unimplemented(0x26b23d0);
}

} // namespace xp2::GameCore::AI::BehaviorTree
