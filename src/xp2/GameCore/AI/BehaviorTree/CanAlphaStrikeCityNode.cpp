#include "xp2/GameCore/AI/BehaviorTree/CanAlphaStrikeCityNode.hpp"

namespace xp2::GameCore::AI::BehaviorTree {

// XP2 pending 0x26f4bc0
GameCore::AI::BehaviorTree::ACTION_STATE CanAlphaStrikeCityNode::Update(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE currentState, bool runFromDeferred, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26f4bc0: push   rbp
    0x26f4bc1: push   r15
    0x26f4bc3: push   r14
    0x26f4bc5: push   r13
    0x26f4bc7: push   r12
    0x26f4bc9: push   rbx
    0x26f4bca: sub    rsp,0x68
    0x26f4bce: mov    r14,rcx
    0x26f4bd1: mov    rdi,r8
    0x26f4bd4: call   1e0f690 <GameCore::AI::BehaviorTree::BehaviorTree::GetOperation() const@plt>
    0x26f4bd9: mov    rbp,rax
    0x26f4bdc: mov    ebx,0x3
    0x26f4be1: test   rbp,rbp
    0x26f4be4: je     26f4e6c
    0x26f4bea: mov    rdi,rbp
    0x26f4bed: call   1ed10e0 <GameCore::AI::Operation::Operation::IsFinished() const@plt>
    0x26f4bf2: test   al,al
    0x26f4bf4: jne    26f4e6c
    0x26f4bfa: mov    rdi,rbp
    0x26f4bfd: call   1efd1a0 <GameCore::AI::Operation::Operation::GetTargetPoint() const@plt>
    0x26f4c02: lea    rbx,[rsp+0x38]
    0x26f4c07: mov    rdi,rbx
    0x26f4c0a: mov    rsi,rax
    0x26f4c0d: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26f4c12: mov    rdi,rbx
    0x26f4c15: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x26f4c1a: mov    ebx,0x3
    0x26f4c1f: test   al,al
    0x26f4c21: je     26f4e6c
    0x26f4c27: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x26f4c2c: mov    rcx,QWORD PTR [rax]
    0x26f4c2f: lea    rsi,[rsp+0x38]
    0x26f4c34: mov    rdi,rax
    0x26f4c37: call   QWORD PTR [rcx+0x78]
    0x26f4c3a: mov    rcx,QWORD PTR [rax]
    0x26f4c3d: mov    rdi,rax
    0x26f4c40: call   QWORD PTR [rcx+0x38]
    0x26f4c43: lea    rbx,[rsp+0x60]
    0x26f4c48: mov    rdi,rbx
    0x26f4c4b: mov    rsi,rax
    0x26f4c4e: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x26f4c53: mov    rdi,rbx
    0x26f4c56: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x26f4c5b: test   rax,rax
    0x26f4c5e: je     26f4e67
    0x26f4c64: mov    QWORD PTR [rsp+0x20],rax
    0x26f4c69: mov    rdi,rax
    0x26f4c6c: call   1e3de70 <GameCore::City::Instance::GetDistrict() const@plt>
    0x26f4c71: lea    rdi,[rsp+0x30]
    0x26f4c76: mov    rsi,rax
    0x26f4c79: call   1eb1070 <GameCore::District::Instance::GetComponentID() const@plt>
    0x26f4c7e: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x26f4c83: mov    rdi,rbp
    0x26f4c86: call   1e00fd0 <GameCore::AI::Operation::Operation::begin() const@plt>
    0x26f4c8b: mov    rbx,rax
    0x26f4c8e: mov    rdi,rbp
    0x26f4c91: call   1f57870 <GameCore::AI::Operation::Operation::end() const@plt>
    0x26f4c96: mov    QWORD PTR [rsp+0x10],rax
    0x26f4c9b: xor    r15d,r15d
    0x26f4c9e: cmp    rbx,rax
    0x26f4ca1: je     26f4e04
    0x26f4ca7: lea    rbp,[rsp+0x40]
    0x26f4cac: mov    rdi,rbp
    0x26f4caf: call   1f691f0 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26f4cb4: mov    rdi,rbx
    0x26f4cb7: call   1e542c0 <GameCore::AI::Operation::OperationTeam::size() const@plt>
    0x26f4cbc: mov    esi,eax
    0x26f4cbe: mov    rdi,rbp
    0x26f4cc1: call   1e1ce10 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x26f4cc6: mov    rdi,rbx
    0x26f4cc9: call   1e68370 <GameCore::AI::Operation::OperationTeam::begin() const@plt>
    0x26f4cce: mov    rbp,rax
    0x26f4cd1: mov    rdi,rbx
    0x26f4cd4: call   1e05da0 <GameCore::AI::Operation::OperationTeam::end() const@plt>
    0x26f4cd9: mov    r13,rax
    0x26f4cdc: jmp    26f4ce4
    0x26f4cde: xchg   ax,ax
    0x26f4ce0: add    rbp,0x4
    0x26f4ce4: cmp    rbp,r13
    0x26f4ce7: je     26f4de5
    0x26f4ced: mov    rdi,r14
    0x26f4cf0: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26f4cf5: mov    esi,DWORD PTR [rbp+0x0]
    0x26f4cf8: mov    rdi,rax
    0x26f4cfb: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26f4d00: mov    r12,rax
    0x26f4d03: test   r12,r12
    0x26f4d06: je     26f4ce0
    0x26f4d08: mov    rdi,r12
    0x26f4d0b: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26f4d10: test   al,al
    0x26f4d12: jne    26f4ce0
    0x26f4d14: mov    rdi,r12
    0x26f4d17: call   1f16830 <GameCore::Unit::Instance::CanMove() const@plt>
    0x26f4d1c: test   al,al
    0x26f4d1e: je     26f4ce0
    0x26f4d20: mov    rdi,r12
    0x26f4d23: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26f4d28: test   rax,rax
    0x26f4d2b: je     26f4dcc
    0x26f4d31: mov    DWORD PTR [rsp+0xc],r15d
    0x26f4d36: mov    r15,rbx
    0x26f4d39: mov    rdi,r12
    0x26f4d3c: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26f4d41: mov    QWORD PTR [rsp+0x18],rax
    0x26f4d46: lea    rbx,[rsp+0x58]
    0x26f4d4b: mov    rdi,rbx
    0x26f4d4e: lea    rsi,[rsp+0x30]
    0x26f4d53: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x26f4d58: mov    rax,QWORD PTR [rip+0x141f3b9]        # 3b14118 <GameCore::AI::TARGET_ENEMY_COMBAT_DISTRICT-0xec784>
    0x26f4d5f: mov    edx,DWORD PTR [rax]
    0x26f4d61: mov    rdi,QWORD PTR [rsp+0x18]
    0x26f4d66: mov    rsi,rbx
    0x26f4d69: call   1f99d80 <GameCore::AI::Planning::Instance::TargetInfo(GameCore::Player::ComponentID, GameCore::AI::AiTargetType) const@plt>
    0x26f4d6e: test   rax,rax
    0x26f4d71: je     26f4d92
    0x26f4d73: movsxd rcx,DWORD PTR [rax+0x18]
    0x26f4d77: test   rcx,rcx
    0x26f4d7a: jle    26f4d92
    0x26f4d7c: lea    rdx,[rax+0x64]
    0x26f4d80: cmp    ecx,0x1
    0x26f4d83: mov    rbx,r15
    0x26f4d86: jne    26f4d9c
    0x26f4d88: mov    rsi,rdx
    0x26f4d8b: mov    r15d,DWORD PTR [rsp+0xc]
    0x26f4d90: jmp    26f4dc9
    0x26f4d92: mov    rbx,r15
    0x26f4d95: mov    r15d,DWORD PTR [rsp+0xc]
    0x26f4d9a: jmp    26f4dcc
    0x26f4d9c: add    rax,0x68
    0x26f4da0: lea    rcx,[rcx*4-0x4]
    0x26f4da8: mov    r15d,DWORD PTR [rsp+0xc]
    0x26f4dad: nop    DWORD PTR [rax]
    0x26f4db0: mov    edi,DWORD PTR [rdx]
    0x26f4db2: mov    rsi,rax
    0x26f4db5: cmp    edi,DWORD PTR [rax]
    0x26f4db7: jl     26f4dbc
    0x26f4db9: mov    rsi,rdx
    0x26f4dbc: add    rax,0x4
    0x26f4dc0: mov    rdx,rsi
    0x26f4dc3: add    rcx,0xfffffffffffffffc
    0x26f4dc7: jne    26f4db0
    0x26f4dc9: add    r15d,DWORD PTR [rsi]
    0x26f4dcc: mov    QWORD PTR [rsp+0x28],r12
    0x26f4dd1: lea    rdi,[rsp+0x40]
    0x26f4dd6: lea    rsi,[rsp+0x28]
    0x26f4ddb: call   1f25cc0 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance const*&&)@plt>
    0x26f4de0: jmp    26f4ce0
    0x26f4de5: lea    rbp,[rsp+0x40]
    0x26f4dea: mov    rdi,rbp
    0x26f4ded: call   1e76280 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26f4df2: add    rbx,0x118
    0x26f4df9: cmp    rbx,QWORD PTR [rsp+0x10]
    0x26f4dfe: jne    26f4cac
    0x26f4e04: cvtsi2ss xmm0,r15d
    0x26f4e09: movss  DWORD PTR [rsp+0x10],xmm0
    0x26f4e0f: mov    rbx,QWORD PTR [rsp+0x20]
    0x26f4e14: mov    rdi,rbx
    0x26f4e17: call   1e3de70 <GameCore::City::Instance::GetDistrict() const@plt>
    0x26f4e1c: mov    esi,0x5e97d629
    0x26f4e21: mov    rdi,rax
    0x26f4e24: call   1fb8d38 <GameCore::District::Instance::GetMaxDamage(GameCore::DefenseTypes) const@plt>
    0x26f4e29: mov    ebp,eax
    0x26f4e2b: mov    rdi,rbx
    0x26f4e2e: call   1e3de70 <GameCore::City::Instance::GetDistrict() const@plt>
    0x26f4e33: mov    esi,0x5e97d629
    0x26f4e38: mov    rdi,rax
    0x26f4e3b: call   1fb9488 <GameCore::District::Instance::GetDamage(GameCore::DefenseTypes) const@plt>
    0x26f4e40: sub    ebp,eax
    0x26f4e42: xorps  xmm0,xmm0
    0x26f4e45: cvtsi2ss xmm0,ebp
    0x26f4e49: mulss  xmm0,DWORD PTR [rip+0x707503]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x26f4e51: xor    eax,eax
    0x26f4e53: movss  xmm1,DWORD PTR [rsp+0x10]
    0x26f4e59: ucomiss xmm1,xmm0
    0x26f4e5c: setb   al
    0x26f4e5f: lea    ebx,[rax+rax*1]
    0x26f4e62: add    ebx,0x1
    0x26f4e65: jmp    26f4e6c
    0x26f4e67: mov    ebx,0x3
    0x26f4e6c: mov    eax,ebx
    0x26f4e6e: add    rsp,0x68
    0x26f4e72: pop    rbx
    0x26f4e73: pop    r12
    0x26f4e75: pop    r13
    0x26f4e77: pop    r14
    0x26f4e79: pop    r15
    0x26f4e7b: pop    rbp
    0x26f4e7c: ret
    0x26f4e7d: jmp    26f4e89
    0x26f4e7f: jmp    26f4e89
    0x26f4e81: jmp    26f4e89
    0x26f4e83: jmp    26f4e89
    0x26f4e85: jmp    26f4e89
    0x26f4e87: jmp    26f4e89
    0x26f4e89: mov    rbx,rax
    0x26f4e8c: lea    rdi,[rsp+0x40]
    0x26f4e91: call   1e76280 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26f4e96: mov    rdi,rbx
    0x26f4e99: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26f4bc0);
}

// XP2 pending 0x26f4ea0
const char * CanAlphaStrikeCityNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26f4ea0: cmp    esi,0x1
    0x26f4ea3: lea    rcx,[rip+0x8115be]        # 2f06468 <typeinfo name for GameCore::AI::BehaviorTree::LaunchNukesNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_0+0x388>
    0x26f4eaa: lea    rax,[rip+0x8115c8]        # 2f06479 <typeinfo name for GameCore::AI::BehaviorTree::LaunchNukesNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_0+0x399>
    0x26f4eb1: cmove  rax,rcx
    0x26f4eb5: ret
    */
    xp2::unimplemented(0x26f4ea0);
}

} // namespace xp2::GameCore::AI::BehaviorTree
