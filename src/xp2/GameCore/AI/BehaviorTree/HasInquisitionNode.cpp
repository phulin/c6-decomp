#include "xp2/GameCore/AI/BehaviorTree/HasInquisitionNode.hpp"

namespace xp2::GameCore::AI::BehaviorTree {

// XP2 pending 0x26d68e0
GameCore::AI::BehaviorTree::ACTION_STATE HasInquisitionNode::Update(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE currentState, bool runFromDeferred, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26d68e0: push   rax
    0x26d68e1: mov    rdi,rcx
    0x26d68e4: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x26d68e9: mov    rdi,rax
    0x26d68ec: call   1fb8e70 <GameCore::Player::Religion::HasLaunchedInquisition() const@plt>
    0x26d68f1: xor    al,0x1
    0x26d68f3: movzx  eax,al
    0x26d68f6: lea    eax,[rax+rax*1]
    0x26d68f9: add    eax,0x1
    0x26d68fc: pop    rcx
    0x26d68fd: ret
    */
    xp2::unimplemented(0x26d68e0);
}

// XP2 pending 0x26d6900
const char * HasInquisitionNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26d6900: push   rbx
    0x26d6901: mov    rbx,rcx
    0x26d6904: cmp    esi,0x1
    0x26d6907: lea    rax,[rip+0x82e0e4]        # 2f049f2 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x4b2>
    0x26d690e: lea    rsi,[rip+0x82e37b]        # 2f04c90 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x750>
    0x26d6915: cmove  rsi,rax
    0x26d6919: mov    rdi,rbx
    0x26d691c: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26d6921: mov    rdi,rbx
    0x26d6924: pop    rbx
    0x26d6925: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x26d6900);
}

} // namespace xp2::GameCore::AI::BehaviorTree
