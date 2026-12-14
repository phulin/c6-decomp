#include "xp2/GameCore/AI/BehaviorTree/WillUseNukesNode.hpp"

namespace xp2::GameCore::AI::BehaviorTree {

// XP2 pending 0x26f0ab0
GameCore::AI::BehaviorTree::ACTION_STATE WillUseNukesNode::Update(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE currentState, bool runFromDeferred, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26f0ab0: push   rbp
    0x26f0ab1: push   rbx
    0x26f0ab2: push   rax
    0x26f0ab3: mov    rbx,rcx
    0x26f0ab6: mov    rdi,r8
    0x26f0ab9: call   1e0f690 <GameCore::AI::BehaviorTree::BehaviorTree::GetOperation() const@plt>
    0x26f0abe: mov    rcx,rax
    0x26f0ac1: mov    eax,0x3
    0x26f0ac6: test   rcx,rcx
    0x26f0ac9: je     26f0afc
    0x26f0acb: mov    rdi,rcx
    0x26f0ace: call   1ec51a0 <GameCore::AI::Operation::Operation::GetEnemyPlayer() const@plt>
    0x26f0ad3: mov    ebp,eax
    0x26f0ad5: cmp    ebp,0xffffffff
    0x26f0ad8: je     26f0af7
    0x26f0ada: mov    rdi,rbx
    0x26f0add: call   1e486c0 <GameCore::Player::Instance::GetDiplomaticAI() const@plt>
    0x26f0ae2: mov    rdi,rax
    0x26f0ae5: mov    esi,ebp
    0x26f0ae7: call   1f2c150 <GameCore::AI::Diplomatic::WillUseNukesAgainst(GameCore::PlayerTypes) const@plt>
    0x26f0aec: mov    ecx,eax
    0x26f0aee: mov    eax,0x1
    0x26f0af3: test   cl,cl
    0x26f0af5: jne    26f0afc
    0x26f0af7: mov    eax,0x3
    0x26f0afc: add    rsp,0x8
    0x26f0b00: pop    rbx
    0x26f0b01: pop    rbp
    0x26f0b02: ret
    */
    xp2::unimplemented(0x26f0ab0);
}

// XP2 pending 0x26f0b10
const char * WillUseNukesNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26f0b10: push   rbx
    0x26f0b11: mov    rbx,rcx
    0x26f0b14: cmp    esi,0x1
    0x26f0b17: lea    rax,[rip+0x813ef7]        # 2f04a15 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x4d5>
    0x26f0b1e: lea    rsi,[rip+0x8154d6]        # 2f05ffb <RecycledIDContainerVersion_Current+0xd7>
    0x26f0b25: cmove  rsi,rax
    0x26f0b29: mov    rdi,rbx
    0x26f0b2c: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26f0b31: mov    rdi,rbx
    0x26f0b34: pop    rbx
    0x26f0b35: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x26f0b10);
}

} // namespace xp2::GameCore::AI::BehaviorTree
