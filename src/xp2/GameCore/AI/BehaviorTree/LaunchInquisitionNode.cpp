#include "xp2/GameCore/AI/BehaviorTree/LaunchInquisitionNode.hpp"

namespace xp2::GameCore::AI::BehaviorTree {

// XP2 pending 0x26d6930
GameCore::AI::BehaviorTree::ACTION_STATE LaunchInquisitionNode::Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26d6930: push   rbp
    0x26d6931: push   r15
    0x26d6933: push   r14
    0x26d6935: push   r12
    0x26d6937: push   rbx
    0x26d6938: sub    rsp,0x20
    0x26d693c: mov    rbp,rdx
    0x26d693f: mov    r15,rsi
    0x26d6942: mov    rbx,rdi
    0x26d6945: lea    rdi,[rsp+0x8]
    0x26d694a: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26d694f: mov    rdi,rbx
    0x26d6952: call   1fab960 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26d6957: test   rax,rax
    0x26d695a: je     26d69c6
    0x26d695c: mov    rdi,rbx
    0x26d695f: call   1fab960 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26d6964: mov    rdi,rax
    0x26d6967: call   1e1b200 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26d696c: mov    esi,eax
    0x26d696e: lea    rdi,[rsp+0x8]
    0x26d6973: call   1e239d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x26d6978: mov    rdi,rbx
    0x26d697b: call   1fab960 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26d6980: mov    rbp,rax
    0x26d6983: mov    rdi,rbp
    0x26d6986: call   1e04080 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x26d698b: mov    rbx,rax
    0x26d698e: mov    rdi,rbp
    0x26d6991: call   1f88cf0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x26d6996: mov    rbp,rax
    0x26d6999: cmp    rbx,rbp
    0x26d699c: je     26d69e8
    0x26d699e: lea    r14,[rsp+0x8]
    0x26d69a3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26d69b0: mov    rdi,r14
    0x26d69b3: mov    rsi,rbx
    0x26d69b6: call   1edbc90 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::push_back(unsigned int const&)@plt>
    0x26d69bb: add    rbx,0xc
    0x26d69bf: cmp    rbp,rbx
    0x26d69c2: jne    26d69b0
    0x26d69c4: jmp    26d69e8
    0x26d69c6: mov    rdi,r15
    0x26d69c9: call   1ef48e0 <GameCore::Player::Instance::GetAiControlManager() const@plt>
    0x26d69ce: mov    rbx,rax
    0x26d69d1: mov    rdi,rbp
    0x26d69d4: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26d69d9: lea    rdx,[rsp+0x8]
    0x26d69de: mov    rdi,rbx
    0x26d69e1: mov    esi,eax
    0x26d69e3: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x26d69e8: lea    rbx,[rsp+0x8]
    0x26d69ed: mov    rdi,rbx
    0x26d69f0: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26d69f5: mov    rbp,rax
    0x26d69f8: mov    rdi,rbx
    0x26d69fb: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26d6a00: mov    r12,rax
    0x26d6a03: mov    r14d,0x3
    0x26d6a09: cmp    rbp,r12
    0x26d6a0c: je     26d6a6a
    0x26d6a0e: xchg   ax,ax
    0x26d6a10: mov    rdi,r15
    0x26d6a13: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26d6a18: mov    esi,DWORD PTR [rbp+0x0]
    0x26d6a1b: mov    rdi,rax
    0x26d6a1e: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26d6a23: mov    rbx,rax
    0x26d6a26: test   rbx,rbx
    0x26d6a29: je     26d6a4b
    0x26d6a2b: mov    rdi,rbx
    0x26d6a2e: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26d6a33: test   al,al
    0x26d6a35: jne    26d6a4b
    0x26d6a37: mov    rdi,rbx
    0x26d6a3a: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x26d6a3f: mov    rdi,rax
    0x26d6a42: call   1f44ef0 <GameCore::Definition::Unit::IsLaunchInquisition() const@plt>
    0x26d6a47: test   al,al
    0x26d6a49: jne    26d6a56
    0x26d6a4b: add    rbp,0x4
    0x26d6a4f: cmp    r12,rbp
    0x26d6a52: jne    26d6a10
    0x26d6a54: jmp    26d6a6a
    0x26d6a56: mov    rdi,rbx
    0x26d6a59: call   1f16830 <GameCore::Unit::Instance::CanMove() const@plt>
    0x26d6a5e: movzx  eax,al
    0x26d6a61: mov    r14d,0x2
    0x26d6a67: sub    r14d,eax
    0x26d6a6a: lea    rdi,[rsp+0x8]
    0x26d6a6f: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d6a74: mov    eax,r14d
    0x26d6a77: add    rsp,0x20
    0x26d6a7b: pop    rbx
    0x26d6a7c: pop    r12
    0x26d6a7e: pop    r14
    0x26d6a80: pop    r15
    0x26d6a82: pop    rbp
    0x26d6a83: ret
    0x26d6a84: jmp    26d6a8e
    0x26d6a86: jmp    26d6a8e
    0x26d6a88: jmp    26d6a8e
    0x26d6a8a: jmp    26d6a8e
    0x26d6a8c: jmp    26d6a8e
    0x26d6a8e: mov    rbx,rax
    0x26d6a91: lea    rdi,[rsp+0x8]
    0x26d6a96: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d6a9b: mov    rdi,rbx
    0x26d6a9e: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26d6930);
}

// XP2 pending 0x26d6ab0
void LaunchInquisitionNode::Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x26d6ab0: push   r15
    0x26d6ab2: push   r14
    0x26d6ab4: push   r12
    0x26d6ab6: push   rbx
    0x26d6ab7: sub    rsp,0x38
    0x26d6abb: mov    r14,rcx
    0x26d6abe: mov    r15,rsi
    0x26d6ac1: mov    rbx,rdi
    0x26d6ac4: mov    rdi,r14
    0x26d6ac7: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x26d6acc: test   al,al
    0x26d6ace: jne    26d6c0a
    0x26d6ad4: mov    rdi,rsp
    0x26d6ad7: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26d6adc: mov    rdi,rbx
    0x26d6adf: call   1fab960 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26d6ae4: test   rax,rax
    0x26d6ae7: je     26d6b46
    0x26d6ae9: mov    rdi,rbx
    0x26d6aec: call   1fab960 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26d6af1: mov    rdi,rax
    0x26d6af4: call   1e1b200 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26d6af9: mov    esi,eax
    0x26d6afb: mov    rdi,rsp
    0x26d6afe: call   1e239d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x26d6b03: mov    rdi,rbx
    0x26d6b06: call   1fab960 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26d6b0b: mov    r15,rax
    0x26d6b0e: mov    rdi,r15
    0x26d6b11: call   1e04080 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x26d6b16: mov    rbx,rax
    0x26d6b19: mov    rdi,r15
    0x26d6b1c: call   1f88cf0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x26d6b21: mov    r15,rax
    0x26d6b24: cmp    rbx,r15
    0x26d6b27: je     26d6b66
    0x26d6b29: mov    r12,rsp
    0x26d6b2c: nop    DWORD PTR [rax+0x0]
    0x26d6b30: mov    rdi,r12
    0x26d6b33: mov    rsi,rbx
    0x26d6b36: call   1edbc90 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::push_back(unsigned int const&)@plt>
    0x26d6b3b: add    rbx,0xc
    0x26d6b3f: cmp    r15,rbx
    0x26d6b42: jne    26d6b30
    0x26d6b44: jmp    26d6b66
    0x26d6b46: mov    rdi,r14
    0x26d6b49: call   1f0aff0 <GameCore::Player::Instance::GetAiControlManager()@plt>
    0x26d6b4e: mov    rbx,rax
    0x26d6b51: mov    rdi,r15
    0x26d6b54: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26d6b59: mov    rdx,rsp
    0x26d6b5c: mov    rdi,rbx
    0x26d6b5f: mov    esi,eax
    0x26d6b61: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x26d6b66: mov    r15,rsp
    0x26d6b69: mov    rdi,r15
    0x26d6b6c: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26d6b71: mov    rbx,rax
    0x26d6b74: mov    rdi,r15
    0x26d6b77: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26d6b7c: mov    r12,rax
    0x26d6b7f: cmp    rbx,r12
    0x26d6b82: je     26d6c02
    0x26d6b84: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26d6b90: mov    rdi,r14
    0x26d6b93: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26d6b98: mov    esi,DWORD PTR [rbx]
    0x26d6b9a: mov    rdi,rax
    0x26d6b9d: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26d6ba2: mov    r15,rax
    0x26d6ba5: test   r15,r15
    0x26d6ba8: je     26d6bc2
    0x26d6baa: mov    rdi,r15
    0x26d6bad: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26d6bb2: test   al,al
    0x26d6bb4: jne    26d6bc2
    0x26d6bb6: mov    rdi,r15
    0x26d6bb9: call   1f16830 <GameCore::Unit::Instance::CanMove() const@plt>
    0x26d6bbe: test   al,al
    0x26d6bc0: jne    26d6bcd
    0x26d6bc2: add    rbx,0x4
    0x26d6bc6: cmp    r12,rbx
    0x26d6bc9: jne    26d6b90
    0x26d6bcb: jmp    26d6c02
    0x26d6bcd: lea    rdi,[rsp+0x18]
    0x26d6bd2: call   1eb4ce0 <GameCore::Unit::Operations::Request::Request()@plt>
    0x26d6bd7: call   1f2d340 <GameCore::Unit::Operations::LaunchInquisition::GetOperationType()@plt>
    0x26d6bdc: mov    DWORD PTR [rsp+0x18],eax
    0x26d6be0: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26d6be5: mov    rbx,QWORD PTR [rax]
    0x26d6be8: lea    rdx,[rsp+0x18]
    0x26d6bed: xor    ecx,ecx
    0x26d6bef: mov    rdi,rax
    0x26d6bf2: mov    rsi,r15
    0x26d6bf5: call   QWORD PTR [rbx+0x68]
    0x26d6bf8: lea    rdi,[rsp+0x18]
    0x26d6bfd: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26d6c02: mov    rdi,rsp
    0x26d6c05: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d6c0a: add    rsp,0x38
    0x26d6c0e: pop    rbx
    0x26d6c0f: pop    r12
    0x26d6c11: pop    r14
    0x26d6c13: pop    r15
    0x26d6c15: ret
    0x26d6c16: jmp    26d6c2f
    0x26d6c18: mov    rbx,rax
    0x26d6c1b: lea    rdi,[rsp+0x18]
    0x26d6c20: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26d6c25: jmp    26d6c32
    0x26d6c27: jmp    26d6c2f
    0x26d6c29: jmp    26d6c2f
    0x26d6c2b: jmp    26d6c2f
    0x26d6c2d: jmp    26d6c2f
    0x26d6c2f: mov    rbx,rax
    0x26d6c32: mov    rdi,rsp
    0x26d6c35: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d6c3a: mov    rdi,rbx
    0x26d6c3d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26d6ab0);
}

// XP2 pending 0x26d6c50
const char * LaunchInquisitionNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26d6c50: cmp    esi,0x1
    0x26d6c53: lea    rcx,[rip+0x82e045]        # 2f04c9f <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x75f>
    0x26d6c5a: lea    rax,[rip+0x82e054]        # 2f04cb5 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x775>
    0x26d6c61: cmove  rax,rcx
    0x26d6c65: ret
    */
    xp2::unimplemented(0x26d6c50);
}

} // namespace xp2::GameCore::AI::BehaviorTree
