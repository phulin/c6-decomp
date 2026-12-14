#include "xp2/GameCore/AI/BehaviorTree/NavalPillageNode.hpp"

namespace xp2::GameCore::AI::BehaviorTree {

// XP2 pending 0x26e9810
GameCore::AI::BehaviorTree::ACTION_STATE NavalPillageNode::Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26e9810: push   rbp
    0x26e9811: push   r15
    0x26e9813: push   r14
    0x26e9815: push   rbx
    0x26e9816: sub    rsp,0x18
    0x26e981a: mov    r15,rdx
    0x26e981d: mov    rbx,rsi
    0x26e9820: mov    rdi,rsp
    0x26e9823: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26e9828: mov    rdi,rbx
    0x26e982b: call   1ef48e0 <GameCore::Player::Instance::GetAiControlManager() const@plt>
    0x26e9830: mov    r14,rax
    0x26e9833: mov    rdi,r15
    0x26e9836: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26e983b: mov    rdx,rsp
    0x26e983e: mov    rdi,r14
    0x26e9841: mov    esi,eax
    0x26e9843: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x26e9848: mov    rbx,rsp
    0x26e984b: mov    rdi,rbx
    0x26e984e: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26e9853: xor    ebp,ebp
    0x26e9855: test   eax,eax
    0x26e9857: sete   bpl
    0x26e985b: or     ebp,0x2
    0x26e985e: mov    rdi,rbx
    0x26e9861: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26e9866: mov    eax,ebp
    0x26e9868: add    rsp,0x18
    0x26e986c: pop    rbx
    0x26e986d: pop    r14
    0x26e986f: pop    r15
    0x26e9871: pop    rbp
    0x26e9872: ret
    0x26e9873: mov    rbx,rax
    0x26e9876: mov    rdi,rsp
    0x26e9879: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26e987e: mov    rdi,rbx
    0x26e9881: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26e9810);
}

// XP2 pending 0x26e9890
const char * NavalPillageNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26e9890: mov    rdi,rcx
    0x26e9893: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x26e9890);
}

// XP2 pending 0x26e98a0
void NavalPillageNode::Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x26e98a0: push   rbp
    0x26e98a1: push   r15
    0x26e98a3: push   r14
    0x26e98a5: push   r13
    0x26e98a7: push   r12
    0x26e98a9: push   rbx
    0x26e98aa: sub    rsp,0x228
    0x26e98b1: mov    r14,rcx
    0x26e98b4: mov    rbp,rsi
    0x26e98b7: lea    rdi,[rsp+0x30]
    0x26e98bc: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26e98c1: mov    rdi,r14
    0x26e98c4: call   1f0aff0 <GameCore::Player::Instance::GetAiControlManager()@plt>
    0x26e98c9: mov    rbx,rax
    0x26e98cc: mov    rdi,rbp
    0x26e98cf: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26e98d4: lea    rdx,[rsp+0x30]
    0x26e98d9: mov    rdi,rbx
    0x26e98dc: mov    esi,eax
    0x26e98de: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x26e98e3: mov    rdi,rsp
    0x26e98e6: call   1f691f0 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26e98eb: lea    rbp,[rsp+0x30]
    0x26e98f0: mov    rdi,rbp
    0x26e98f3: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26e98f8: mov    rbx,rax
    0x26e98fb: mov    rdi,rbp
    0x26e98fe: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26e9903: mov    r13,rax
    0x26e9906: cmp    rbx,r13
    0x26e9909: je     26e9979
    0x26e990b: mov    r15,rsp
    0x26e990e: lea    r12,[rsp+0x68]
    0x26e9913: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26e9920: mov    rdi,r14
    0x26e9923: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26e9928: mov    esi,DWORD PTR [rbx]
    0x26e992a: mov    rdi,rax
    0x26e992d: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26e9932: mov    rbp,rax
    0x26e9935: test   rbp,rbp
    0x26e9938: je     26e9970
    0x26e993a: mov    rdi,rbp
    0x26e993d: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26e9942: test   al,al
    0x26e9944: jne    26e9970
    0x26e9946: mov    rdi,rbp
    0x26e9949: call   1f16830 <GameCore::Unit::Instance::CanMove() const@plt>
    0x26e994e: test   al,al
    0x26e9950: je     26e9970
    0x26e9952: mov    QWORD PTR [rsp+0x68],rbp
    0x26e9957: mov    rdi,r15
    0x26e995a: mov    rsi,r12
    0x26e995d: call   1f25cc0 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance const*&&)@plt>
    0x26e9962: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26e9970: add    rbx,0x4
    0x26e9974: cmp    r13,rbx
    0x26e9977: jne    26e9920
    0x26e9979: lea    rdi,[rsp+0x18]
    0x26e997e: call   1ea6d30 <Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26e9983: mov    rbp,rsp
    0x26e9986: mov    rdi,rbp
    0x26e9989: call   1f0a7a0 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26e998e: mov    rbx,rax
    0x26e9991: mov    rdi,rbp
    0x26e9994: call   1e5ea00 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26e9999: mov    r15,rax
    0x26e999c: cmp    rbx,r15
    0x26e999f: je     26e9bfd
    0x26e99a5: lea    r12,[rsp+0x68]
    0x26e99aa: nop    WORD PTR [rax+rax*1+0x0]
    0x26e99b0: mov    rdi,QWORD PTR [rbx]
    0x26e99b3: test   rdi,rdi
    0x26e99b6: je     26e9bf0
    0x26e99bc: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26e99c1: test   al,al
    0x26e99c3: jne    26e9bf0
    0x26e99c9: mov    rdi,QWORD PTR [rbx]
    0x26e99cc: call   1f16830 <GameCore::Unit::Instance::CanMove() const@plt>
    0x26e99d1: test   al,al
    0x26e99d3: je     26e9bf0
    0x26e99d9: mov    rdi,QWORD PTR [rbx]
    0x26e99dc: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26e99e1: test   rax,rax
    0x26e99e4: je     26e9bf0
    0x26e99ea: mov    rdi,QWORD PTR [rbx]
    0x26e99ed: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26e99f2: mov    rdi,rax
    0x26e99f5: call   1e9f320 <GameCore::AI::Planning::Instance::GetPotentialTargets() const@plt>
    0x26e99fa: mov    r13,rax
    0x26e99fd: mov    rdi,r13
    0x26e9a00: call   1e06d60 <Types::Vector<GameCore::AI::Planning::Instance::TargetInformation, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x26e9a05: mov    rbp,rax
    0x26e9a08: mov    rdi,r13
    0x26e9a0b: call   1e0aba0 <Types::Vector<GameCore::AI::Planning::Instance::TargetInformation, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x26e9a10: cmp    rbp,rax
    0x26e9a13: je     26e9a3b
    0x26e9a15: mov    rcx,QWORD PTR [rip+0x142a6fc]        # 3b14118 <GameCore::AI::TARGET_ENEMY_COMBAT_DISTRICT-0xec784>
    0x26e9a1c: mov    ecx,DWORD PTR [rcx]
    0x26e9a1e: xchg   ax,ax
    0x26e9a20: cmp    DWORD PTR [rbp+0x0],ecx
    0x26e9a23: jne    26e9a2f
    0x26e9a25: cmp    DWORD PTR [rbp+0x18],0x0
    0x26e9a29: jg     26e9ab1
    0x26e9a2f: add    rbp,0xd0
    0x26e9a36: cmp    rax,rbp
    0x26e9a39: jne    26e9a20
    0x26e9a3b: mov    rdi,QWORD PTR [rbx]
    0x26e9a3e: call   1ec2d60 <GameCore::Unit::Instance::GetRange() const@plt>
    0x26e9a43: test   eax,eax
    0x26e9a45: jle    26e9bf0
    0x26e9a4b: mov    rdi,QWORD PTR [rbx]
    0x26e9a4e: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26e9a53: mov    rdi,rax
    0x26e9a56: call   1e9f320 <GameCore::AI::Planning::Instance::GetPotentialTargets() const@plt>
    0x26e9a5b: mov    rbp,rax
    0x26e9a5e: mov    rdi,rbp
    0x26e9a61: call   1e06d60 <Types::Vector<GameCore::AI::Planning::Instance::TargetInformation, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x26e9a66: mov    r13,rax
    0x26e9a69: mov    rdi,rbp
    0x26e9a6c: call   1e0aba0 <Types::Vector<GameCore::AI::Planning::Instance::TargetInformation, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x26e9a71: cmp    r13,rax
    0x26e9a74: je     26e9bf0
    0x26e9a7a: mov    rcx,QWORD PTR [rip+0x14365f7]        # 3b20078 <GameCore::AI::TARGET_LOW_PRIORITY_UNIT-0xe0844>
    0x26e9a81: mov    ecx,DWORD PTR [rcx]
    0x26e9a83: mov    rdx,QWORD PTR [rip+0x141c8be]        # 3b06348 <GameCore::AI::TARGET_HIGH_PRIORITY_UNIT-0xfa57c>
    0x26e9a8a: mov    edx,DWORD PTR [rdx]
    0x26e9a8c: nop    DWORD PTR [rax+0x0]
    0x26e9a90: mov    esi,DWORD PTR [r13+0x0]
    0x26e9a94: cmp    esi,ecx
    0x26e9a96: jl     26e9aa0
    0x26e9a98: cmp    esi,edx
    0x26e9a9a: jle    26e9b48
    0x26e9aa0: add    r13,0xd0
    0x26e9aa7: cmp    rax,r13
    0x26e9aaa: jne    26e9a90
    0x26e9aac: jmp    26e9bf0
    0x26e9ab1: mov    rdi,r12
    0x26e9ab4: call   1e92b80 <GameCore::AI::TargetList::TargetList()@plt>
    0x26e9ab9: mov    rdi,r14
    0x26e9abc: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x26e9ac1: mov    rdi,rax
    0x26e9ac4: call   1f7cf30 <GameCore::AI::Targets::GetTargetList() const@plt>
    0x26e9ac9: mov    r13,rax
    0x26e9acc: lea    rdi,[rsp+0x158]
    0x26e9ad4: mov    rsi,rbp
    0x26e9ad7: call   1e39e40 <GameCore::AI::Planning::Instance::TargetInformation::TargetInformation(GameCore::AI::Planning::Instance::TargetInformation const&)@plt>
    0x26e9adc: lea    rdi,[rsp+0x48]
    0x26e9ae1: mov    rsi,r13
    0x26e9ae4: lea    rdx,[rsp+0x158]
    0x26e9aec: call   26e9ca0 <GameCore::AI::TargetList GameCore::AI::TargetList::Filter<GameCore::AI::BehaviorTree::NavalPillageNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_1>(GameCore::AI::BehaviorTree::NavalPillageNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_1) const>
    0x26e9af1: mov    rdi,r12
    0x26e9af4: lea    rbp,[rsp+0x48]
    0x26e9af9: mov    rsi,rbp
    0x26e9afc: call   1f2bb00 <GameCore::AI::TargetList::operator=(GameCore::AI::TargetList&&)@plt>
    0x26e9b01: mov    rdi,rbp
    0x26e9b04: call   1f8df90 <GameCore::AI::TargetList::~TargetList()@plt>
    0x26e9b09: mov    rdi,r14
    0x26e9b0c: call   1e2fed0 <GameCore::Player::Instance::GetTacticalAI()@plt>
    0x26e9b11: xor    r8d,r8d
    0x26e9b14: mov    r9d,0x1
    0x26e9b1a: mov    rdi,rax
    0x26e9b1d: mov    rsi,rsp
    0x26e9b20: mov    rdx,r12
    0x26e9b23: lea    rbp,[rsp+0x18]
    0x26e9b28: mov    rcx,rbp
    0x26e9b2b: call   1e06a70 <GameCore::AI::Tactical::PlanCombatMoves(Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> > const&, GameCore::AI::TargetList const&, Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >&, bool, bool)@plt>
    0x26e9b30: mov    rdi,r14
    0x26e9b33: call   1e2fed0 <GameCore::Player::Instance::GetTacticalAI()@plt>
    0x26e9b38: mov    rdi,rax
    0x26e9b3b: mov    rsi,rbp
    0x26e9b3e: call   1e8d030 <GameCore::AI::Tactical::ExecuteAttack(Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26e9b43: jmp    26e9bda
    0x26e9b48: mov    rdi,r12
    0x26e9b4b: call   1e92b80 <GameCore::AI::TargetList::TargetList()@plt>
    0x26e9b50: mov    rdi,r14
    0x26e9b53: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x26e9b58: mov    rdi,rax
    0x26e9b5b: call   1f7cf30 <GameCore::AI::Targets::GetTargetList() const@plt>
    0x26e9b60: mov    rbp,rax
    0x26e9b63: lea    rdi,[rsp+0x88]
    0x26e9b6b: mov    rsi,r13
    0x26e9b6e: call   1e39e40 <GameCore::AI::Planning::Instance::TargetInformation::TargetInformation(GameCore::AI::Planning::Instance::TargetInformation const&)@plt>
    0x26e9b73: lea    rdi,[rsp+0x48]
    0x26e9b78: mov    rsi,rbp
    0x26e9b7b: lea    rdx,[rsp+0x88]
    0x26e9b83: call   26e9d50 <GameCore::AI::TargetList GameCore::AI::TargetList::Filter<GameCore::AI::BehaviorTree::NavalPillageNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_2>(GameCore::AI::BehaviorTree::NavalPillageNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_2) const>
    0x26e9b88: mov    rdi,r12
    0x26e9b8b: lea    rbp,[rsp+0x48]
    0x26e9b90: mov    rsi,rbp
    0x26e9b93: call   1f2bb00 <GameCore::AI::TargetList::operator=(GameCore::AI::TargetList&&)@plt>
    0x26e9b98: mov    rdi,rbp
    0x26e9b9b: call   1f8df90 <GameCore::AI::TargetList::~TargetList()@plt>
    0x26e9ba0: mov    rdi,r14
    0x26e9ba3: call   1e2fed0 <GameCore::Player::Instance::GetTacticalAI()@plt>
    0x26e9ba8: xor    r8d,r8d
    0x26e9bab: mov    r9d,0x1
    0x26e9bb1: mov    rdi,rax
    0x26e9bb4: mov    rsi,rsp
    0x26e9bb7: mov    rdx,r12
    0x26e9bba: lea    rbp,[rsp+0x18]
    0x26e9bbf: mov    rcx,rbp
    0x26e9bc2: call   1e06a70 <GameCore::AI::Tactical::PlanCombatMoves(Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> > const&, GameCore::AI::TargetList const&, Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >&, bool, bool)@plt>
    0x26e9bc7: mov    rdi,r14
    0x26e9bca: call   1e2fed0 <GameCore::Player::Instance::GetTacticalAI()@plt>
    0x26e9bcf: mov    rdi,rax
    0x26e9bd2: mov    rsi,rbp
    0x26e9bd5: call   1e8d030 <GameCore::AI::Tactical::ExecuteAttack(Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26e9bda: mov    rdi,r12
    0x26e9bdd: call   1f8df90 <GameCore::AI::TargetList::~TargetList()@plt>
    0x26e9be2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26e9bf0: add    rbx,0x8
    0x26e9bf4: cmp    rbx,r15
    0x26e9bf7: jne    26e99b0
    0x26e9bfd: lea    rdi,[rsp+0x18]
    0x26e9c02: call   1ee3350 <Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26e9c07: mov    rdi,rsp
    0x26e9c0a: call   1e76280 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26e9c0f: lea    rdi,[rsp+0x30]
    0x26e9c14: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26e9c19: add    rsp,0x228
    0x26e9c20: pop    rbx
    0x26e9c21: pop    r12
    0x26e9c23: pop    r13
    0x26e9c25: pop    r14
    0x26e9c27: pop    r15
    0x26e9c29: pop    rbp
    0x26e9c2a: ret
    0x26e9c2b: jmp    26e9c78
    0x26e9c2d: mov    rbx,rax
    0x26e9c30: jmp    26e9c83
    0x26e9c32: mov    rbx,rax
    0x26e9c35: jmp    26e9c83
    0x26e9c37: jmp    26e9c3b
    0x26e9c39: jmp    26e9c69
    0x26e9c3b: mov    rbx,rax
    0x26e9c3e: lea    rdi,[rsp+0x48]
    0x26e9c43: call   1f8df90 <GameCore::AI::TargetList::~TargetList()@plt>
    0x26e9c48: jmp    26e9c57
    0x26e9c4a: jmp    26e9c69
    0x26e9c4c: jmp    26e9c54
    0x26e9c4e: jmp    26e9c54
    0x26e9c50: jmp    26e9c54
    0x26e9c52: jmp    26e9c69
    0x26e9c54: mov    rbx,rax
    0x26e9c57: lea    rdi,[rsp+0x68]
    0x26e9c5c: call   1f8df90 <GameCore::AI::TargetList::~TargetList()@plt>
    0x26e9c61: jmp    26e9c6c
    0x26e9c63: jmp    26e9c69
    0x26e9c65: jmp    26e9c69
    0x26e9c67: jmp    26e9c78
    0x26e9c69: mov    rbx,rax
    0x26e9c6c: lea    rdi,[rsp+0x18]
    0x26e9c71: call   1ee3350 <Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26e9c76: jmp    26e9c7b
    0x26e9c78: mov    rbx,rax
    0x26e9c7b: mov    rdi,rsp
    0x26e9c7e: call   1e76280 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26e9c83: lea    rdi,[rsp+0x30]
    0x26e9c88: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26e9c8d: mov    rdi,rbx
    0x26e9c90: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26e98a0);
}

} // namespace xp2::GameCore::AI::BehaviorTree
