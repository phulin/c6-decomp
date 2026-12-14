#include "xp2/GameCore/AI/BehaviorTree/HasGreatPersonNode.hpp"

namespace xp2::GameCore::AI::BehaviorTree {

// XP2 pending 0x26d6c70
GameCore::AI::BehaviorTree::ACTION_STATE HasGreatPersonNode::Update(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE currentState, bool runFromDeferred, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26d6c70: push   rbp
    0x26d6c71: push   r15
    0x26d6c73: push   r14
    0x26d6c75: push   r13
    0x26d6c77: push   r12
    0x26d6c79: push   rbx
    0x26d6c7a: sub    rsp,0x18
    0x26d6c7e: mov    rbx,r8
    0x26d6c81: mov    r15,rcx
    0x26d6c84: mov    r14,rdi
    0x26d6c87: cmp    DWORD PTR [r14+0x10],0x0
    0x26d6c8c: jne    26d6cec
    0x26d6c8e: mov    rdi,r14
    0x26d6c91: call   1ee5c80 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Get()@plt>
    0x26d6c96: mov    ebp,0xffffffff
    0x26d6c9b: test   rax,rax
    0x26d6c9e: je     26d6ce8
    0x26d6ca0: mov    rdi,r14
    0x26d6ca3: call   1ee5c80 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Get()@plt>
    0x26d6ca8: mov    rdi,rax
    0x26d6cab: call   1f86640 <String::Base<(String::Encoding)0>::IsEmpty() const@plt>
    0x26d6cb0: test   al,al
    0x26d6cb2: jne    26d6ce8
    0x26d6cb4: call   1f8abd0 <GameCore::Definitions::GetGreatPersonClassDefinitions()@plt>
    0x26d6cb9: mov    rbp,rax
    0x26d6cbc: mov    rdi,r14
    0x26d6cbf: call   1ee5c80 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Get()@plt>
    0x26d6cc4: mov    rdi,rax
    0x26d6cc7: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26d6ccc: mov    rdi,rax
    0x26d6ccf: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26d6cd4: mov    rdi,rbp
    0x26d6cd7: mov    esi,eax
    0x26d6cd9: call   1f60e30 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::Find(unsigned int) const@plt>
    0x26d6cde: mov    rdi,rax
    0x26d6ce1: call   1e0b030 <GameCore::Definition::GreatPersonClass::GetCollectionIndex() const@plt>
    0x26d6ce6: mov    ebp,eax
    0x26d6ce8: mov    DWORD PTR [r14+0x10],ebp
    0x26d6cec: mov    rdi,rsp
    0x26d6cef: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26d6cf4: mov    rdi,r15
    0x26d6cf7: call   1ef48e0 <GameCore::Player::Instance::GetAiControlManager() const@plt>
    0x26d6cfc: mov    rbp,rax
    0x26d6cff: mov    rdi,rbx
    0x26d6d02: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26d6d07: mov    rdx,rsp
    0x26d6d0a: mov    rdi,rbp
    0x26d6d0d: mov    esi,eax
    0x26d6d0f: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x26d6d14: mov    rbx,rsp
    0x26d6d17: mov    rdi,rbx
    0x26d6d1a: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26d6d1f: mov    r13,rax
    0x26d6d22: mov    rdi,rbx
    0x26d6d25: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26d6d2a: mov    r12,rax
    0x26d6d2d: cmp    r13,r12
    0x26d6d30: je     26d6da9
    0x26d6d32: mov    ebp,0x1
    0x26d6d37: nop    WORD PTR [rax+rax*1+0x0]
    0x26d6d40: mov    ebx,DWORD PTR [r13+0x0]
    0x26d6d44: mov    rdi,r15
    0x26d6d47: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26d6d4c: mov    rdi,rax
    0x26d6d4f: mov    esi,ebx
    0x26d6d51: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26d6d56: mov    rbx,rax
    0x26d6d59: test   rbx,rbx
    0x26d6d5c: je     26d6da0
    0x26d6d5e: mov    rdi,rbx
    0x26d6d61: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26d6d66: test   al,al
    0x26d6d68: jne    26d6da0
    0x26d6d6a: mov    rdi,rbx
    0x26d6d6d: call   1ef9b20 <GameCore::Unit::Instance::GetGreatPerson() const@plt>
    0x26d6d72: mov    rdi,rax
    0x26d6d75: call   1fb8d78 <GameCore::Unit::GreatPerson::GetClass() const@plt>
    0x26d6d7a: mov    ecx,DWORD PTR [r14+0x10]
    0x26d6d7e: cmp    eax,ecx
    0x26d6d80: je     26d6dae
    0x26d6d82: cmp    ecx,0xffffffff
    0x26d6d85: jne    26d6da0
    0x26d6d87: mov    rdi,rbx
    0x26d6d8a: call   1ef9b20 <GameCore::Unit::Instance::GetGreatPerson() const@plt>
    0x26d6d8f: mov    rdi,rax
    0x26d6d92: call   1fb8d78 <GameCore::Unit::GreatPerson::GetClass() const@plt>
    0x26d6d97: cmp    eax,0xffffffff
    0x26d6d9a: jne    26d6dae
    0x26d6d9c: nop    DWORD PTR [rax+0x0]
    0x26d6da0: add    r13,0x4
    0x26d6da4: cmp    r12,r13
    0x26d6da7: jne    26d6d40
    0x26d6da9: mov    ebp,0x3
    0x26d6dae: mov    rdi,rsp
    0x26d6db1: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d6db6: mov    eax,ebp
    0x26d6db8: add    rsp,0x18
    0x26d6dbc: pop    rbx
    0x26d6dbd: pop    r12
    0x26d6dbf: pop    r13
    0x26d6dc1: pop    r14
    0x26d6dc3: pop    r15
    0x26d6dc5: pop    rbp
    0x26d6dc6: ret
    0x26d6dc7: jmp    26d6dcb
    0x26d6dc9: jmp    26d6dcb
    0x26d6dcb: mov    rbx,rax
    0x26d6dce: mov    rdi,rsp
    0x26d6dd1: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d6dd6: mov    rdi,rbx
    0x26d6dd9: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26d6c70);
}

// XP2 pending 0x26d6de0
const char * HasGreatPersonNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26d6de0: push   r15
    0x26d6de2: push   r14
    0x26d6de4: push   rbx
    0x26d6de5: mov    r14,rcx
    0x26d6de8: mov    rbx,rdi
    0x26d6deb: cmp    esi,0x1
    0x26d6dee: lea    rax,[rip+0x758a9d]        # 2e2f892 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Research, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Research*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Research::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x202>
    0x26d6df5: lea    r15,[rip+0x758a9a]        # 2e2f896 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Research, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Research*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Research::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x206>
    0x26d6dfc: cmove  r15,rax
    0x26d6e00: cmp    DWORD PTR [rbx+0x10],0xffffffff
    0x26d6e04: je     26d6e23
    0x26d6e06: call   1f8abd0 <GameCore::Definitions::GetGreatPersonClassDefinitions()@plt>
    0x26d6e0b: mov    esi,DWORD PTR [rbx+0x10]
    0x26d6e0e: mov    rdi,rax
    0x26d6e11: call   1f58250 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::At(unsigned int) const@plt>
    0x26d6e16: mov    rdi,rax
    0x26d6e19: call   1f37600 <GameCore::Definition::GreatPersonClass::GetGreatPersonClassType() const@plt>
    0x26d6e1e: mov    rcx,rax
    0x26d6e21: jmp    26d6e2a
    0x26d6e23: lea    rcx,[rip+0x82dea5]        # 2f04ccf <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x78f>
    0x26d6e2a: lea    rsi,[rip+0x8b05a3]        # 2f873d4 <typeinfo name for Platform::HeapAllocator<19, 0>+0x64>
    0x26d6e31: xor    eax,eax
    0x26d6e33: mov    rdi,r14
    0x26d6e36: mov    rdx,r15
    0x26d6e39: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26d6e3e: mov    rdi,r14
    0x26d6e41: pop    rbx
    0x26d6e42: pop    r14
    0x26d6e44: pop    r15
    0x26d6e46: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x26d6de0);
}

} // namespace xp2::GameCore::AI::BehaviorTree
