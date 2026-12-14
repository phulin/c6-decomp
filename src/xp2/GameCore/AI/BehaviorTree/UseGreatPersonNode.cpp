#include "xp2/GameCore/AI/BehaviorTree/UseGreatPersonNode.hpp"

namespace xp2::GameCore::AI::BehaviorTree {

// XP2 pending 0x26d6e50
GameCore::AI::BehaviorTree::ACTION_STATE UseGreatPersonNode::Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26d6e50: mov    DWORD PTR [rdi],0xffffffff
    0x26d6e56: mov    eax,0x1
    0x26d6e5b: ret
    */
    xp2::unimplemented(0x26d6e50);
}

// XP2 pending 0x26d6e60
void UseGreatPersonNode::Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x26d6e60: push   rbp
    0x26d6e61: push   r15
    0x26d6e63: push   r14
    0x26d6e65: push   r13
    0x26d6e67: push   r12
    0x26d6e69: push   rbx
    0x26d6e6a: sub    rsp,0x58
    0x26d6e6e: mov    r15,rcx
    0x26d6e71: mov    rbx,rsi
    0x26d6e74: mov    r14,rdi
    0x26d6e77: mov    rdi,r15
    0x26d6e7a: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x26d6e7f: test   al,al
    0x26d6e81: jne    26d6fe5
    0x26d6e87: mov    rdi,rsp
    0x26d6e8a: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26d6e8f: mov    rdi,r15
    0x26d6e92: call   1f0aff0 <GameCore::Player::Instance::GetAiControlManager()@plt>
    0x26d6e97: mov    rbp,rax
    0x26d6e9a: mov    rdi,rbx
    0x26d6e9d: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26d6ea2: mov    rdx,rsp
    0x26d6ea5: mov    rdi,rbp
    0x26d6ea8: mov    esi,eax
    0x26d6eaa: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x26d6eaf: mov    rbp,rsp
    0x26d6eb2: mov    rdi,rbp
    0x26d6eb5: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26d6eba: mov    rbx,rax
    0x26d6ebd: mov    rdi,rbp
    0x26d6ec0: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26d6ec5: mov    r12,rax
    0x26d6ec8: cmp    rbx,r12
    0x26d6ecb: je     26d6fdd
    0x26d6ed1: lea    r13,[rsp+0x38]
    0x26d6ed6: cs nop WORD PTR [rax+rax*1+0x0]
    0x26d6ee0: mov    ebp,DWORD PTR [rbx]
    0x26d6ee2: mov    rdi,r15
    0x26d6ee5: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26d6eea: mov    rdi,rax
    0x26d6eed: mov    esi,ebp
    0x26d6eef: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26d6ef4: mov    rbp,rax
    0x26d6ef7: test   rbp,rbp
    0x26d6efa: je     26d6fd0
    0x26d6f00: mov    rdi,rbp
    0x26d6f03: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26d6f08: test   al,al
    0x26d6f0a: jne    26d6fd0
    0x26d6f10: mov    rdi,rbp
    0x26d6f13: call   1f06700 <GameCore::Unit::Instance::IsGreatPerson() const@plt>
    0x26d6f18: test   al,al
    0x26d6f1a: je     26d6fd0
    0x26d6f20: mov    rdi,rbp
    0x26d6f23: call   1ef9b20 <GameCore::Unit::Instance::GetGreatPerson() const@plt>
    0x26d6f28: mov    rdi,rax
    0x26d6f2b: call   1fb8d78 <GameCore::Unit::GreatPerson::GetClass() const@plt>
    0x26d6f30: mov    DWORD PTR [r14],eax
    0x26d6f33: mov    rdi,r13
    0x26d6f36: call   1e918f0 <GameCore::Unit::Commands::ActivateGreatPerson::MakeRequest()@plt>
    0x26d6f3b: lea    rdi,[rsp+0x18]
    0x26d6f40: call   1f82650 <GameCore::Unit::Operations::FoundReligion::MakeRequest()@plt>
    0x26d6f45: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x26d6f4a: mov    r9,QWORD PTR [rax]
    0x26d6f4d: xor    ecx,ecx
    0x26d6f4f: xor    r8d,r8d
    0x26d6f52: mov    rdi,rax
    0x26d6f55: mov    rsi,rbp
    0x26d6f58: mov    rdx,r13
    0x26d6f5b: call   QWORD PTR [r9+0x50]
    0x26d6f5f: test   al,al
    0x26d6f61: je     26d6f79
    0x26d6f63: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x26d6f68: mov    rcx,QWORD PTR [rax]
    0x26d6f6b: mov    rdi,rax
    0x26d6f6e: mov    rsi,rbp
    0x26d6f71: mov    rdx,r13
    0x26d6f74: call   QWORD PTR [rcx+0x60]
    0x26d6f77: jmp    26d6fb5
    0x26d6f79: call   1f37a00 <GameCore::Unit::Operations::Manager::Get()@plt>
    0x26d6f7e: mov    r10,QWORD PTR [rax]
    0x26d6f81: xor    ecx,ecx
    0x26d6f83: xor    r8d,r8d
    0x26d6f86: xor    r9d,r9d
    0x26d6f89: mov    rdi,rax
    0x26d6f8c: mov    rsi,rbp
    0x26d6f8f: lea    rdx,[rsp+0x18]
    0x26d6f94: call   QWORD PTR [r10+0x50]
    0x26d6f98: test   al,al
    0x26d6f9a: je     26d6fb5
    0x26d6f9c: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26d6fa1: mov    r8,QWORD PTR [rax]
    0x26d6fa4: xor    ecx,ecx
    0x26d6fa6: mov    rdi,rax
    0x26d6fa9: mov    rsi,rbp
    0x26d6fac: lea    rdx,[rsp+0x18]
    0x26d6fb1: call   QWORD PTR [r8+0x68]
    0x26d6fb5: lea    rdi,[rsp+0x18]
    0x26d6fba: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26d6fbf: mov    rdi,r13
    0x26d6fc2: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x26d6fc7: nop    WORD PTR [rax+rax*1+0x0]
    0x26d6fd0: add    rbx,0x4
    0x26d6fd4: cmp    r12,rbx
    0x26d6fd7: jne    26d6ee0
    0x26d6fdd: mov    rdi,rsp
    0x26d6fe0: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d6fe5: add    rsp,0x58
    0x26d6fe9: pop    rbx
    0x26d6fea: pop    r12
    0x26d6fec: pop    r13
    0x26d6fee: pop    r14
    0x26d6ff0: pop    r15
    0x26d6ff2: pop    rbp
    0x26d6ff3: ret
    0x26d6ff4: jmp    26d7018
    0x26d6ff6: mov    rbx,rax
    0x26d6ff9: jmp    26d700a
    0x26d6ffb: jmp    26d7018
    0x26d6ffd: mov    rbx,rax
    0x26d7000: lea    rdi,[rsp+0x18]
    0x26d7005: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26d700a: lea    rdi,[rsp+0x38]
    0x26d700f: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x26d7014: jmp    26d701b
    0x26d7016: jmp    26d7018
    0x26d7018: mov    rbx,rax
    0x26d701b: mov    rdi,rsp
    0x26d701e: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d7023: mov    rdi,rbx
    0x26d7026: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26d6e60);
}

// XP2 pending 0x26d7030
const char * UseGreatPersonNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26d7030: cmp    DWORD PTR [rdi],0xffffffff
    0x26d7033: lea    rcx,[rip+0x82dcb8]        # 2f04cf2 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x7b2>
    0x26d703a: lea    rax,[rip+0x82dc9f]        # 2f04ce0 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x7a0>
    0x26d7041: cmove  rax,rcx
    0x26d7045: ret
    */
    xp2::unimplemented(0x26d7030);
}

} // namespace xp2::GameCore::AI::BehaviorTree
