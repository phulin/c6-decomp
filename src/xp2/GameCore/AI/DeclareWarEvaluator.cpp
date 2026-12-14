#include "xp2/GameCore/AI/DeclareWarEvaluator.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x2086900
GameCore::FixedPoint DeclareWarEvaluator::Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo, GameCore::WarTypes warType) {
    /* XP2 assembly
    0x2086900: push   rbp
    0x2086901: push   r15
    0x2086903: push   r14
    0x2086905: push   r13
    0x2086907: push   r12
    0x2086909: push   rbx
    0x208690a: sub    rsp,0x28
    0x208690e: mov    r15d,r8d
    0x2086911: mov    r13,rcx
    0x2086914: mov    r12,rdx
    0x2086917: mov    rbp,rsi
    0x208691a: mov    rbx,rdi
    0x208691d: mov    rax,QWORD PTR [rip+0x1a886c4]        # 3b0efe8 <GameCore::AI::ms_bForceDeclarWarWithHuman-0xf1988>
    0x2086924: cmp    BYTE PTR [rax],0x0
    0x2086927: je     2086953
    0x2086929: mov    rdi,rbp
    0x208692c: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x2086931: test   al,al
    0x2086933: jne    2086953
    0x2086935: mov    rdi,r12
    0x2086938: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x208693d: test   al,al
    0x208693f: je     2086953
    0x2086941: mov    esi,0x14
    0x2086946: mov    rdi,rbx
    0x2086949: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208694e: jmp    2086b89
    0x2086953: mov    QWORD PTR [rsp+0x18],rbx
    0x2086958: mov    ebx,0xffffffff
    0x208695d: cmp    r15d,0x21d37fe7
    0x2086964: jg     20869a2
    0x2086966: cmp    r15d,0xfff75c0d
    0x208696d: jle    20869cf
    0x208696f: cmp    r15d,0xfff75c0e
    0x2086976: je     2086a05
    0x208697c: cmp    r15d,0x9e5f2ae
    0x2086983: je     2086a0e
    0x2086989: cmp    r15d,0x114b1c94
    0x2086990: jne    2086a3b
    0x2086996: mov    rax,QWORD PTR [rip+0x1a92a33]        # 3b193d0 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_PROTECTORATE_WAR-0xe7610>
    0x208699d: jmp    2086a39
    0x20869a2: cmp    r15d,0x4599ae3e
    0x20869a9: jle    20869ea
    0x20869ab: cmp    r15d,0x4599ae3f
    0x20869b2: je     2086a17
    0x20869b4: cmp    r15d,0x75729ccc
    0x20869bb: je     2086a20
    0x20869bd: cmp    r15d,0x73b8c966
    0x20869c4: jne    2086a3b
    0x20869c6: mov    rax,QWORD PTR [rip+0x1a8d88b]        # 3b14258 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_FORMAL_WAR-0xec77c>
    0x20869cd: jmp    2086a39
    0x20869cf: cmp    r15d,0xab59e8ec
    0x20869d6: je     2086a29
    0x20869d8: cmp    r15d,0xd75800ed
    0x20869df: jne    2086a3b
    0x20869e1: mov    rax,QWORD PTR [rip+0x1a802b8]        # 3b06ca0 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_GOLDEN_AGE_WAR-0xf9d4c>
    0x20869e8: jmp    2086a39
    0x20869ea: cmp    r15d,0x21d37fe8
    0x20869f1: je     2086a32
    0x20869f3: cmp    r15d,0x38eb3cec
    0x20869fa: jne    2086a3b
    0x20869fc: mov    rax,QWORD PTR [rip+0x1a9a79d]        # 3b211a0 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_WAR_OF_RETRIBUTION-0xdf850>
    0x2086a03: jmp    2086a39
    0x2086a05: mov    rax,QWORD PTR [rip+0x1a9b464]        # 3b21e70 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_LIBERATION_WAR-0xdeb6c>
    0x2086a0c: jmp    2086a39
    0x2086a0e: mov    rax,QWORD PTR [rip+0x1a890db]        # 3b0faf0 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_HOLY_WAR-0xf0ee8>
    0x2086a15: jmp    2086a39
    0x2086a17: mov    rax,QWORD PTR [rip+0x1a8a1da]        # 3b10bf8 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_TERRITORIAL_WAR-0xefdf0>
    0x2086a1e: jmp    2086a39
    0x2086a20: mov    rax,QWORD PTR [rip+0x1a84391]        # 3b0adb8 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_RECONQUEST_WAR-0xf5c2c>
    0x2086a27: jmp    2086a39
    0x2086a29: mov    rax,QWORD PTR [rip+0x1a95b30]        # 3b1c560 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_IDEOLOGICAL_WAR-0xe4494>
    0x2086a30: jmp    2086a39
    0x2086a32: mov    rax,QWORD PTR [rip+0x1a8cdd7]        # 3b13810 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_COLONIAL_WAR-0xed1c0>
    0x2086a39: mov    ebx,DWORD PTR [rax]
    0x2086a3b: mov    rdi,r13
    0x2086a3e: mov    esi,ebx
    0x2086a40: call   1f26950 <GameCore::AI::Diplomatic::GetActionDesirability(GameCore::AI::DiplomaticActions) const@plt>
    0x2086a45: mov    r14d,eax
    0x2086a48: test   r14d,r14d
    0x2086a4b: je     2086ae6
    0x2086a51: cmp    r14d,0xffffffff
    0x2086a55: je     2086b07
    0x2086a5b: mov    rdi,r13
    0x2086a5e: call   1e08e50 <GameCore::AI::Diplomatic::GetDiploActionEvaluators() const@plt>
    0x2086a63: mov    rbx,rax
    0x2086a66: mov    rdi,r12
    0x2086a69: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2086a6e: mov    rdi,rbx
    0x2086a71: mov    esi,eax
    0x2086a73: call   1e00e80 <GameCore::AI::ActionEvalVector::operator[](int) const@plt>
    0x2086a78: mov    rdi,rsp
    0x2086a7b: mov    rsi,rax
    0x2086a7e: call   1f47f70 <GameCore::AI::DiplomaticActionHandler::GetWarValue() const@plt>
    0x2086a83: mov    rdi,r13
    0x2086a86: call   1e08e50 <GameCore::AI::Diplomatic::GetDiploActionEvaluators() const@plt>
    0x2086a8b: mov    rbx,rax
    0x2086a8e: mov    rdi,r12
    0x2086a91: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2086a96: mov    rdi,rbx
    0x2086a99: mov    esi,eax
    0x2086a9b: call   1e00e80 <GameCore::AI::ActionEvalVector::operator[](int) const@plt>
    0x2086aa0: lea    rbx,[rsp+0x10]
    0x2086aa5: mov    rdi,rbx
    0x2086aa8: mov    rsi,rax
    0x2086aab: call   1e45410 <GameCore::AI::DiplomaticActionHandler::GetWarCost() const@plt>
    0x2086ab0: cmp    r14d,0x1
    0x2086ab4: jne    2086b10
    0x2086ab6: lea    rbp,[rsp+0x8]
    0x2086abb: xor    esi,esi
    0x2086abd: mov    rdi,rbp
    0x2086ac0: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2086ac5: mov    rdi,rbx
    0x2086ac8: mov    rsi,rbp
    0x2086acb: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x2086ad0: test   al,al
    0x2086ad2: cmove  rbp,rbx
    0x2086ad6: mov    rdi,rbx
    0x2086ad9: mov    rsi,rbp
    0x2086adc: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2086ae1: jmp    2086b6e
    0x2086ae6: mov    rdi,r12
    0x2086ae9: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2086aee: mov    rdi,r13
    0x2086af1: mov    esi,eax
    0x2086af3: mov    edx,ebx
    0x2086af5: call   1e6c880 <GameCore::AI::Diplomatic::GetPartnerActionPreference(GameCore::PlayerTypes, GameCore::AI::DiplomaticActions) const@plt>
    0x2086afa: mov    r14d,eax
    0x2086afd: cmp    r14d,0xffffffff
    0x2086b01: jne    2086a5b
    0x2086b07: mov    rsi,QWORD PTR [rip+0x1a8587a]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x2086b0e: jmp    2086b7c
    0x2086b10: mov    rdi,rsp
    0x2086b13: lea    rsi,[rsp+0x10]
    0x2086b18: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2086b1d: mov    rdi,r12
    0x2086b20: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2086b25: mov    rdi,r13
    0x2086b28: mov    esi,eax
    0x2086b2a: call   1ea4cf0 <GameCore::AI::Diplomatic::IsMajorThreat(GameCore::PlayerTypes) const@plt>
    0x2086b2f: test   al,al
    0x2086b31: jne    2086b79
    0x2086b33: mov    rdi,rbp
    0x2086b36: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x2086b3b: lea    r14,[rsp+0x20]
    0x2086b40: mov    rdi,r14
    0x2086b43: mov    rsi,rax
    0x2086b46: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x2086b4b: mov    rdi,r12
    0x2086b4e: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2086b53: lea    rbx,[rsp+0x8]
    0x2086b58: xor    ecx,ecx
    0x2086b5a: mov    rdi,rbx
    0x2086b5d: mov    esi,r15d
    0x2086b60: mov    rdx,r14
    0x2086b63: mov    r8,rbp
    0x2086b66: mov    r9d,eax
    0x2086b69: call   1f221d0 <GameCore::AI::ValueManager::WarmongerCost(GameCore::WarTypes, FixedPointT<8u>, int, GameCore::Player::Instance const&, GameCore::PlayerTypes)@plt>
    0x2086b6e: mov    rdi,rsp
    0x2086b71: mov    rsi,rbx
    0x2086b74: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2086b79: mov    rsi,rsp
    0x2086b7c: mov    rbx,QWORD PTR [rsp+0x18]
    0x2086b81: mov    rdi,rbx
    0x2086b84: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2086b89: mov    rax,rbx
    0x2086b8c: add    rsp,0x28
    0x2086b90: pop    rbx
    0x2086b91: pop    r12
    0x2086b93: pop    r13
    0x2086b95: pop    r14
    0x2086b97: pop    r15
    0x2086b99: pop    rbp
    0x2086b9a: ret
    */
    xp2::unimplemented(0x2086900);
}

// XP2 pending 0x2086ba0
bool DeclareWarEvaluator::IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool isPrepped, GameCore::WarTypes warType) {
    /* XP2 assembly
    0x2086ba0: push   rbp
    0x2086ba1: push   r15
    0x2086ba3: push   r14
    0x2086ba5: push   r12
    0x2086ba7: push   rbx
    0x2086ba8: sub    rsp,0x10
    0x2086bac: mov    r12d,ecx
    0x2086baf: mov    r15d,edx
    0x2086bb2: mov    r14,rsi
    0x2086bb5: mov    rbx,rdi
    0x2086bb8: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2086bbd: mov    rbp,rax
    0x2086bc0: mov    rdi,r14
    0x2086bc3: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2086bc8: mov    QWORD PTR [rsp],0x0
    0x2086bd0: xor    ecx,ecx
    0x2086bd2: xor    r8d,r8d
    0x2086bd5: mov    r9d,0xffffffff
    0x2086bdb: mov    rdi,rbp
    0x2086bde: mov    esi,eax
    0x2086be0: mov    edx,r12d
    0x2086be3: call   1eabcc0 <GameCore::Player::Diplomacy::CanDeclareWarOn(GameCore::PlayerTypes, GameCore::WarTypes, bool, bool, int, Data::TypedVariantMap*) const@plt>
    0x2086be8: test   al,al
    0x2086bea: je     2086c27
    0x2086bec: test   r15b,r15b
    0x2086bef: je     2086c27
    0x2086bf1: mov    rdi,rbx
    0x2086bf4: call   1e9f9c0 <GameCore::Player::Instance::GetMilitaryAI() const@plt>
    0x2086bf9: mov    rbx,rax
    0x2086bfc: mov    rdi,r14
    0x2086bff: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2086c04: mov    edx,0x1
    0x2086c09: xor    ecx,ecx
    0x2086c0b: mov    r8d,0xffffffff
    0x2086c11: mov    rdi,rbx
    0x2086c14: mov    esi,eax
    0x2086c16: add    rsp,0x10
    0x2086c1a: pop    rbx
    0x2086c1b: pop    r12
    0x2086c1d: pop    r14
    0x2086c1f: pop    r15
    0x2086c21: pop    rbp
    0x2086c22: jmp    1fb8d90 <GameCore::AI::Military::HasOperationAgainst(GameCore::PlayerTypes, bool, int, GameCore::AI::Operation::OPERATION_POINTS) const@plt>
    0x2086c27: add    rsp,0x10
    0x2086c2b: pop    rbx
    0x2086c2c: pop    r12
    0x2086c2e: pop    r14
    0x2086c30: pop    r15
    0x2086c32: pop    rbp
    0x2086c33: ret
    */
    xp2::unimplemented(0x2086ba0);
}

// XP2 pending 0x2086c40
void DeclareWarEvaluator::PrepareAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    /* XP2 assembly
    0x2086c40: push   rbp
    0x2086c41: push   r15
    0x2086c43: push   r14
    0x2086c45: push   r13
    0x2086c47: push   r12
    0x2086c49: push   rbx
    0x2086c4a: push   rax
    0x2086c4b: mov    QWORD PTR [rsp],rsi
    0x2086c4f: mov    r12,rdi
    0x2086c52: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2086c57: mov    rdi,rax
    0x2086c5a: call   1fb9790 <GameCore::Player::Manager::GetAliveMajorsCount() const@plt>
    0x2086c5f: mov    r15d,eax
    0x2086c62: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2086c67: mov    rdi,rax
    0x2086c6a: call   1f67580 <GameCore::Player::Manager::GetAliveMajorIDs() const@plt>
    0x2086c6f: mov    rbx,rax
    0x2086c72: mov    rdi,rbx
    0x2086c75: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2086c7a: mov    rbp,rax
    0x2086c7d: mov    rdi,rbx
    0x2086c80: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2086c85: mov    r13,rax
    0x2086c88: xor    r14d,r14d
    0x2086c8b: cmp    rbp,r13
    0x2086c8e: je     2086cd8
    0x2086c90: mov    ebx,DWORD PTR [rbp+0x0]
    0x2086c93: mov    rdi,r12
    0x2086c96: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2086c9b: cmp    ebx,eax
    0x2086c9d: je     2086ccf
    0x2086c9f: mov    rdi,r12
    0x2086ca2: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2086ca7: mov    rdi,rax
    0x2086caa: mov    esi,ebx
    0x2086cac: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x2086cb1: test   al,al
    0x2086cb3: jne    2086ccb
    0x2086cb5: mov    rdi,r12
    0x2086cb8: call   1e126b0 <GameCore::Player::Instance::GetMilitaryAI()@plt>
    0x2086cbd: mov    rdi,rax
    0x2086cc0: mov    esi,ebx
    0x2086cc2: call   1e6c090 <GameCore::AI::Military::IsPreparingForWarWith(GameCore::PlayerTypes) const@plt>
    0x2086cc7: test   al,al
    0x2086cc9: je     2086ccf
    0x2086ccb: add    r14d,0x1
    0x2086ccf: add    rbp,0x4
    0x2086cd3: cmp    r13,rbp
    0x2086cd6: jne    2086c90
    0x2086cd8: sar    r15d,1
    0x2086cdb: cmp    r14d,r15d
    0x2086cde: jg     2086d24
    0x2086ce0: mov    rdi,r12
    0x2086ce3: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2086ce8: mov    rbx,rax
    0x2086ceb: mov    rdi,QWORD PTR [rsp]
    0x2086cef: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2086cf4: mov    rdi,rbx
    0x2086cf7: mov    esi,eax
    0x2086cf9: call   1fb96e8 <GameCore::Player::Diplomacy::HasDeclaredFriendship(GameCore::PlayerTypes) const@plt>
    0x2086cfe: test   al,al
    0x2086d00: jne    2086d24
    0x2086d02: mov    rdi,r12
    0x2086d05: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2086d0a: mov    rbx,rax
    0x2086d0d: mov    rdi,QWORD PTR [rsp]
    0x2086d11: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2086d16: mov    rdi,rbx
    0x2086d19: mov    esi,eax
    0x2086d1b: call   1fb9230 <GameCore::Player::Diplomacy::HasAllied(GameCore::PlayerTypes) const@plt>
    0x2086d20: test   al,al
    0x2086d22: je     2086d33
    0x2086d24: add    rsp,0x8
    0x2086d28: pop    rbx
    0x2086d29: pop    r12
    0x2086d2b: pop    r13
    0x2086d2d: pop    r14
    0x2086d2f: pop    r15
    0x2086d31: pop    rbp
    0x2086d32: ret
    0x2086d33: mov    rdi,r12
    0x2086d36: call   1e126b0 <GameCore::Player::Instance::GetMilitaryAI()@plt>
    0x2086d3b: mov    rbx,rax
    0x2086d3e: mov    rdi,QWORD PTR [rsp]
    0x2086d42: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2086d47: mov    edx,0x1
    0x2086d4c: mov    rdi,rbx
    0x2086d4f: mov    esi,eax
    0x2086d51: add    rsp,0x8
    0x2086d55: pop    rbx
    0x2086d56: pop    r12
    0x2086d58: pop    r13
    0x2086d5a: pop    r14
    0x2086d5c: pop    r15
    0x2086d5e: pop    rbp
    0x2086d5f: jmp    1fb9560 <GameCore::AI::Military::PrepareForWarWith(GameCore::PlayerTypes, bool)@plt>
    */
    xp2::unimplemented(0x2086c40);
}

// XP2 pending 0x2086d70
void DeclareWarEvaluator::TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent, GameCore::WarTypes warType) {
    /* XP2 assembly
    0x2086d70: push   rbp
    0x2086d71: push   r14
    0x2086d73: push   rbx
    0x2086d74: mov    r14d,edx
    0x2086d77: mov    rbx,rsi
    0x2086d7a: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2086d7f: mov    ebp,eax
    0x2086d81: mov    rdi,rbx
    0x2086d84: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2086d89: xor    ecx,ecx
    0x2086d8b: mov    edi,ebp
    0x2086d8d: mov    esi,eax
    0x2086d8f: mov    edx,r14d
    0x2086d92: call   1e5d950 <GameCore::Diplomacy::Action::SetWarState::Create(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::WarTypes, bool)@plt>
    0x2086d97: mov    rdi,rax
    0x2086d9a: pop    rbx
    0x2086d9b: pop    r14
    0x2086d9d: pop    rbp
    0x2086d9e: jmp    1f3a160 <GameCore::Diplomacy::Manager::SendAction(GameCore::Diplomacy::Action::Instance*)@plt>
    */
    xp2::unimplemented(0x2086d70);
}

// XP2 pending 0x2092a30
GameCore::FixedPoint DeclareWarEvaluator::EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, unsigned int & secondData, GameCore::AI::DealDirection direction) {
    /* XP2 assembly
    0x2092a30: push   rbx
    0x2092a31: mov    rbx,rdi
    0x2092a34: xor    esi,esi
    0x2092a36: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2092a3b: mov    rax,rbx
    0x2092a3e: pop    rbx
    0x2092a3f: ret
    */
    xp2::unimplemented(0x2092a30);
}

// XP2 pending 0x2092b70
GameCore::FixedPoint DeclareWarEvaluator::Cost(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *, GameCore::WarTypes) {
    /* XP2 assembly
    0x2092b70: push   rbx
    0x2092b71: mov    rbx,rdi
    0x2092b74: xor    esi,esi
    0x2092b76: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2092b7b: mov    rax,rbx
    0x2092b7e: pop    rbx
    0x2092b7f: ret
    */
    xp2::unimplemented(0x2092b70);
}

} // namespace xp2::GameCore::AI
