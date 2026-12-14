#include "xp2/GameCore/AI/SurpriseWarEvaluator.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x208b840
GameCore::FixedPoint SurpriseWarEvaluator::Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo, GameCore::WarTypes warType) {
    /* XP2 assembly
    0x208b840: push   rbp
    0x208b841: push   r15
    0x208b843: push   r14
    0x208b845: push   r13
    0x208b847: push   r12
    0x208b849: push   rbx
    0x208b84a: sub    rsp,0x28
    0x208b84e: mov    r15,rcx
    0x208b851: mov    rbx,rdx
    0x208b854: mov    r12,rsi
    0x208b857: mov    r14,rdi
    0x208b85a: mov    rdi,rbx
    0x208b85d: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x208b862: test   al,al
    0x208b864: je     208b88d
    0x208b866: mov    rdi,r12
    0x208b869: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x208b86e: mov    rdi,rax
    0x208b871: call   1e4d620 <GameCore::Player::Diplomacy::NumMajorCivWars() const@plt>
    0x208b876: cmp    eax,0x2
    0x208b879: jl     208b88d
    0x208b87b: mov    esi,0xffffffff
    0x208b880: mov    rdi,r14
    0x208b883: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208b888: jmp    208b9a2
    0x208b88d: mov    r13,QWORD PTR [rip+0x1a80a4c]        # 3b0c2e0 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_SURPRISE_WAR-0xf46ec>
    0x208b894: mov    esi,DWORD PTR [r13+0x0]
    0x208b898: mov    rdi,r15
    0x208b89b: call   1f26950 <GameCore::AI::Diplomatic::GetActionDesirability(GameCore::AI::DiplomaticActions) const@plt>
    0x208b8a0: mov    ebp,eax
    0x208b8a2: test   ebp,ebp
    0x208b8a4: je     208b972
    0x208b8aa: cmp    ebp,0xffffffff
    0x208b8ad: je     208b993
    0x208b8b3: mov    rdi,r12
    0x208b8b6: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x208b8bb: lea    r13,[rsp+0x20]
    0x208b8c0: mov    rdi,r13
    0x208b8c3: mov    rsi,rax
    0x208b8c6: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x208b8cb: mov    rdi,rbx
    0x208b8ce: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208b8d3: xor    ecx,ecx
    0x208b8d5: cmp    ebp,0x1
    0x208b8d8: sete   cl
    0x208b8db: mov    DWORD PTR [rsp],ecx
    0x208b8de: lea    rbp,[rsp+0x10]
    0x208b8e3: mov    esi,0x4396d725
    0x208b8e8: mov    ecx,0x5
    0x208b8ed: mov    rdi,rbp
    0x208b8f0: mov    rdx,r13
    0x208b8f3: mov    r8,r12
    0x208b8f6: mov    r9d,eax
    0x208b8f9: call   1ef0190 <GameCore::AI::ValueManager::Value(GameCore::WarTypes, FixedPointT<8u>, int, GameCore::Player::Instance const&, GameCore::PlayerTypes, bool)@plt>
    0x208b8fe: mov    rdi,rbx
    0x208b901: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208b906: mov    rdi,r15
    0x208b909: mov    esi,eax
    0x208b90b: call   1f1b670 <GameCore::AI::Diplomatic::GetThreatRanking(GameCore::PlayerTypes) const@plt>
    0x208b910: cmp    eax,0x1
    0x208b913: je     208b93d
    0x208b915: cvtsi2ss xmm0,eax
    0x208b919: movss  DWORD PTR [rsp+0x14],xmm0
    0x208b91f: mov    rdi,r15
    0x208b922: call   1f11850 <GameCore::AI::Diplomatic::GetNumMajorsMet() const@plt>
    0x208b927: xorps  xmm0,xmm0
    0x208b92a: cvtsi2ss xmm0,eax
    0x208b92e: mulss  xmm0,DWORD PTR [rip+0xd6f32e]        # 2dfac64 <_fini+0xc90>
    0x208b936: ucomiss xmm0,DWORD PTR [rsp+0x14]
    0x208b93b: jb     208b96b
    0x208b93d: lea    rbx,[rsp+0x18]
    0x208b942: mov    esi,0x5
    0x208b947: mov    rdi,rbx
    0x208b94a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208b94f: mov    rdi,rbp
    0x208b952: mov    rsi,rbx
    0x208b955: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x208b95a: test   al,al
    0x208b95c: cmove  rbx,rbp
    0x208b960: mov    rdi,rbp
    0x208b963: mov    rsi,rbx
    0x208b966: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x208b96b: lea    rsi,[rsp+0x10]
    0x208b970: jmp    208b99a
    0x208b972: mov    rdi,rbx
    0x208b975: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208b97a: mov    edx,DWORD PTR [r13+0x0]
    0x208b97e: mov    rdi,r15
    0x208b981: mov    esi,eax
    0x208b983: call   1e6c880 <GameCore::AI::Diplomatic::GetPartnerActionPreference(GameCore::PlayerTypes, GameCore::AI::DiplomaticActions) const@plt>
    0x208b988: mov    ebp,eax
    0x208b98a: cmp    ebp,0xffffffff
    0x208b98d: jne    208b8b3
    0x208b993: mov    rsi,QWORD PTR [rip+0x1a809ee]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x208b99a: mov    rdi,r14
    0x208b99d: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x208b9a2: mov    rax,r14
    0x208b9a5: add    rsp,0x28
    0x208b9a9: pop    rbx
    0x208b9aa: pop    r12
    0x208b9ac: pop    r13
    0x208b9ae: pop    r14
    0x208b9b0: pop    r15
    0x208b9b2: pop    rbp
    0x208b9b3: ret
    */
    xp2::unimplemented(0x208b840);
}

// XP2 pending 0x208b9c0
bool SurpriseWarEvaluator::IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool isPrepped, GameCore::WarTypes warType) {
    /* XP2 assembly
    0x208b9c0: push   rbp
    0x208b9c1: push   r15
    0x208b9c3: push   r14
    0x208b9c5: push   rbx
    0x208b9c6: push   rax
    0x208b9c7: mov    r15d,edx
    0x208b9ca: mov    r14,rsi
    0x208b9cd: mov    rbx,rdi
    0x208b9d0: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x208b9d5: mov    rbp,rax
    0x208b9d8: mov    rdi,r14
    0x208b9db: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208b9e0: mov    QWORD PTR [rsp],0x0
    0x208b9e8: mov    edx,0x4396d725
    0x208b9ed: xor    ecx,ecx
    0x208b9ef: xor    r8d,r8d
    0x208b9f2: mov    r9d,0xffffffff
    0x208b9f8: mov    rdi,rbp
    0x208b9fb: mov    esi,eax
    0x208b9fd: call   1eabcc0 <GameCore::Player::Diplomacy::CanDeclareWarOn(GameCore::PlayerTypes, GameCore::WarTypes, bool, bool, int, Data::TypedVariantMap*) const@plt>
    0x208ba02: test   al,al
    0x208ba04: je     208ba3f
    0x208ba06: mov    bpl,0x1
    0x208ba09: test   r15b,r15b
    0x208ba0c: je     208ba41
    0x208ba0e: mov    rdi,rbx
    0x208ba11: call   1e9f9c0 <GameCore::Player::Instance::GetMilitaryAI() const@plt>
    0x208ba16: mov    rbx,rax
    0x208ba19: mov    rdi,r14
    0x208ba1c: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208ba21: mov    edx,0x1
    0x208ba26: mov    ecx,0x2
    0x208ba2b: mov    r8d,0x5
    0x208ba31: mov    rdi,rbx
    0x208ba34: mov    esi,eax
    0x208ba36: call   1fb8d90 <GameCore::AI::Military::HasOperationAgainst(GameCore::PlayerTypes, bool, int, GameCore::AI::Operation::OPERATION_POINTS) const@plt>
    0x208ba3b: test   al,al
    0x208ba3d: jne    208ba41
    0x208ba3f: xor    ebp,ebp
    0x208ba41: mov    eax,ebp
    0x208ba43: add    rsp,0x8
    0x208ba47: pop    rbx
    0x208ba48: pop    r14
    0x208ba4a: pop    r15
    0x208ba4c: pop    rbp
    0x208ba4d: ret
    */
    xp2::unimplemented(0x208b9c0);
}

// XP2 pending 0x208ba50
void SurpriseWarEvaluator::PrepareAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    /* XP2 assembly
    0x208ba50: push   rbp
    0x208ba51: push   r15
    0x208ba53: push   r14
    0x208ba55: push   r13
    0x208ba57: push   r12
    0x208ba59: push   rbx
    0x208ba5a: push   rax
    0x208ba5b: mov    QWORD PTR [rsp],rsi
    0x208ba5f: mov    r12,rdi
    0x208ba62: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x208ba67: mov    rdi,rax
    0x208ba6a: call   1fb9790 <GameCore::Player::Manager::GetAliveMajorsCount() const@plt>
    0x208ba6f: mov    r15d,eax
    0x208ba72: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x208ba77: mov    rdi,rax
    0x208ba7a: call   1f67580 <GameCore::Player::Manager::GetAliveMajorIDs() const@plt>
    0x208ba7f: mov    rbx,rax
    0x208ba82: mov    rdi,rbx
    0x208ba85: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x208ba8a: mov    rbp,rax
    0x208ba8d: mov    rdi,rbx
    0x208ba90: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x208ba95: mov    r13,rax
    0x208ba98: xor    r14d,r14d
    0x208ba9b: cmp    rbp,r13
    0x208ba9e: je     208bae8
    0x208baa0: mov    ebx,DWORD PTR [rbp+0x0]
    0x208baa3: mov    rdi,r12
    0x208baa6: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208baab: cmp    ebx,eax
    0x208baad: je     208badf
    0x208baaf: mov    rdi,r12
    0x208bab2: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x208bab7: mov    rdi,rax
    0x208baba: mov    esi,ebx
    0x208babc: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x208bac1: test   al,al
    0x208bac3: jne    208badb
    0x208bac5: mov    rdi,r12
    0x208bac8: call   1e126b0 <GameCore::Player::Instance::GetMilitaryAI()@plt>
    0x208bacd: mov    rdi,rax
    0x208bad0: mov    esi,ebx
    0x208bad2: call   1e6c090 <GameCore::AI::Military::IsPreparingForWarWith(GameCore::PlayerTypes) const@plt>
    0x208bad7: test   al,al
    0x208bad9: je     208badf
    0x208badb: add    r14d,0x1
    0x208badf: add    rbp,0x4
    0x208bae3: cmp    r13,rbp
    0x208bae6: jne    208baa0
    0x208bae8: sar    r15d,1
    0x208baeb: cmp    r14d,r15d
    0x208baee: jg     208bb34
    0x208baf0: mov    rdi,r12
    0x208baf3: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x208baf8: mov    rbx,rax
    0x208bafb: mov    rdi,QWORD PTR [rsp]
    0x208baff: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208bb04: mov    rdi,rbx
    0x208bb07: mov    esi,eax
    0x208bb09: call   1fb96e8 <GameCore::Player::Diplomacy::HasDeclaredFriendship(GameCore::PlayerTypes) const@plt>
    0x208bb0e: test   al,al
    0x208bb10: jne    208bb34
    0x208bb12: mov    rdi,r12
    0x208bb15: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x208bb1a: mov    rbx,rax
    0x208bb1d: mov    rdi,QWORD PTR [rsp]
    0x208bb21: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208bb26: mov    rdi,rbx
    0x208bb29: mov    esi,eax
    0x208bb2b: call   1fb9230 <GameCore::Player::Diplomacy::HasAllied(GameCore::PlayerTypes) const@plt>
    0x208bb30: test   al,al
    0x208bb32: je     208bb43
    0x208bb34: add    rsp,0x8
    0x208bb38: pop    rbx
    0x208bb39: pop    r12
    0x208bb3b: pop    r13
    0x208bb3d: pop    r14
    0x208bb3f: pop    r15
    0x208bb41: pop    rbp
    0x208bb42: ret
    0x208bb43: mov    rdi,r12
    0x208bb46: call   1e126b0 <GameCore::Player::Instance::GetMilitaryAI()@plt>
    0x208bb4b: mov    rbx,rax
    0x208bb4e: mov    rdi,QWORD PTR [rsp]
    0x208bb52: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208bb57: mov    edx,0x1
    0x208bb5c: mov    rdi,rbx
    0x208bb5f: mov    esi,eax
    0x208bb61: add    rsp,0x8
    0x208bb65: pop    rbx
    0x208bb66: pop    r12
    0x208bb68: pop    r13
    0x208bb6a: pop    r14
    0x208bb6c: pop    r15
    0x208bb6e: pop    rbp
    0x208bb6f: jmp    1fb9560 <GameCore::AI::Military::PrepareForWarWith(GameCore::PlayerTypes, bool)@plt>
    */
    xp2::unimplemented(0x208ba50);
}

// XP2 pending 0x208bb80
void SurpriseWarEvaluator::TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent, GameCore::WarTypes warType) {
    /* XP2 assembly
    0x208bb80: push   rbp
    0x208bb81: push   rbx
    0x208bb82: push   rax
    0x208bb83: mov    rbx,rsi
    0x208bb86: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208bb8b: mov    ebp,eax
    0x208bb8d: mov    rdi,rbx
    0x208bb90: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208bb95: mov    edx,0x4396d725
    0x208bb9a: xor    ecx,ecx
    0x208bb9c: mov    edi,ebp
    0x208bb9e: mov    esi,eax
    0x208bba0: call   1e5d950 <GameCore::Diplomacy::Action::SetWarState::Create(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::WarTypes, bool)@plt>
    0x208bba5: mov    rdi,rax
    0x208bba8: add    rsp,0x8
    0x208bbac: pop    rbx
    0x208bbad: pop    rbp
    0x208bbae: jmp    1f3a160 <GameCore::Diplomacy::Manager::SendAction(GameCore::Diplomacy::Action::Instance*)@plt>
    */
    xp2::unimplemented(0x208bb80);
}

// XP2 pending 0x20924b0
GameCore::FixedPoint SurpriseWarEvaluator::EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, unsigned int & secondData, GameCore::AI::DealDirection direction) {
    /* XP2 assembly
    0x20924b0: push   rbx
    0x20924b1: mov    rbx,rdi
    0x20924b4: xor    esi,esi
    0x20924b6: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20924bb: mov    rax,rbx
    0x20924be: pop    rbx
    0x20924bf: ret
    */
    xp2::unimplemented(0x20924b0);
}

// XP2 pending 0x20925f0
GameCore::FixedPoint SurpriseWarEvaluator::Cost(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *, GameCore::WarTypes warType) {
    /* XP2 assembly
    0x20925f0: push   rbx
    0x20925f1: mov    rbx,rdi
    0x20925f4: xor    esi,esi
    0x20925f6: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20925fb: mov    rax,rbx
    0x20925fe: pop    rbx
    0x20925ff: ret
    */
    xp2::unimplemented(0x20925f0);
}

} // namespace xp2::GameCore::AI
