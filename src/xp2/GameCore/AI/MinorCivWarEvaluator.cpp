#include "xp2/GameCore/AI/MinorCivWarEvaluator.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x208b430
GameCore::FixedPoint MinorCivWarEvaluator::Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    /* XP2 assembly
    0x208b430: push   rbp
    0x208b431: push   r15
    0x208b433: push   r14
    0x208b435: push   r13
    0x208b437: push   r12
    0x208b439: push   rbx
    0x208b43a: sub    rsp,0x38
    0x208b43e: mov    rbp,rcx
    0x208b441: mov    r12,rdx
    0x208b444: mov    r14,rsi
    0x208b447: mov    r13,rdi
    0x208b44a: mov    rbx,QWORD PTR [rip+0x1a7b437]        # 3b06888 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_WAR_MINOR_CIV-0xfa140>
    0x208b451: mov    esi,DWORD PTR [rbx]
    0x208b453: mov    rdi,rbp
    0x208b456: call   1f26950 <GameCore::AI::Diplomatic::GetActionDesirability(GameCore::AI::DiplomaticActions) const@plt>
    0x208b45b: mov    r15d,eax
    0x208b45e: test   r15d,r15d
    0x208b461: je     208b48d
    0x208b463: cmp    r15d,0xffffffff
    0x208b467: je     208b4aa
    0x208b469: mov    rdi,r12
    0x208b46c: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x208b471: test   al,al
    0x208b473: jne    208b481
    0x208b475: mov    rdi,r12
    0x208b478: call   1f6ea20 <GameCore::Player::Instance::IsBarbarian() const@plt>
    0x208b47d: test   al,al
    0x208b47f: je     208b4cb
    0x208b481: xor    esi,esi
    0x208b483: mov    rdi,r13
    0x208b486: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208b48b: jmp    208b4b9
    0x208b48d: mov    rdi,r12
    0x208b490: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208b495: mov    edx,DWORD PTR [rbx]
    0x208b497: mov    rdi,rbp
    0x208b49a: mov    esi,eax
    0x208b49c: call   1e6c880 <GameCore::AI::Diplomatic::GetPartnerActionPreference(GameCore::PlayerTypes, GameCore::AI::DiplomaticActions) const@plt>
    0x208b4a1: mov    r15d,eax
    0x208b4a4: cmp    r15d,0xffffffff
    0x208b4a8: jne    208b469
    0x208b4aa: mov    rsi,QWORD PTR [rip+0x1a80ed7]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x208b4b1: mov    rdi,r13
    0x208b4b4: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x208b4b9: mov    rax,r13
    0x208b4bc: add    rsp,0x38
    0x208b4c0: pop    rbx
    0x208b4c1: pop    r12
    0x208b4c3: pop    r13
    0x208b4c5: pop    r14
    0x208b4c7: pop    r15
    0x208b4c9: pop    rbp
    0x208b4ca: ret
    0x208b4cb: mov    rdi,r12
    0x208b4ce: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x208b4d3: mov    rbx,rax
    0x208b4d6: mov    rdi,r14
    0x208b4d9: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208b4de: mov    QWORD PTR [rsp+0x28],rbx
    0x208b4e3: mov    rdi,rbx
    0x208b4e6: mov    esi,eax
    0x208b4e8: call   1fb9078 <GameCore::Player::Influence::GetTokensReceived(GameCore::PlayerTypes) const@plt>
    0x208b4ed: mov    QWORD PTR [rsp+0x20],rax
    0x208b4f2: mov    rdi,r14
    0x208b4f5: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x208b4fa: lea    rbp,[rsp+0x30]
    0x208b4ff: mov    rdi,rbp
    0x208b502: mov    rsi,rax
    0x208b505: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x208b50a: mov    rdi,r12
    0x208b50d: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208b512: xor    ebx,ebx
    0x208b514: cmp    r15d,0x1
    0x208b518: sete   bl
    0x208b51b: sub    rsp,0x8
    0x208b51f: lea    rdi,[rsp+0x10]
    0x208b524: mov    esi,0x4396d725
    0x208b529: mov    ecx,0x5
    0x208b52e: mov    rdx,rbp
    0x208b531: mov    r8,r14
    0x208b534: mov    r9d,eax
    0x208b537: push   rbx
    0x208b538: call   1ef0190 <GameCore::AI::ValueManager::Value(GameCore::WarTypes, FixedPointT<8u>, int, GameCore::Player::Instance const&, GameCore::PlayerTypes, bool)@plt>
    0x208b53d: add    rsp,0x10
    0x208b541: mov    rdi,rsp
    0x208b544: xor    esi,esi
    0x208b546: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208b54b: cmp    r15d,0x1
    0x208b54f: je     208b642
    0x208b555: mov    rdi,r14
    0x208b558: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x208b55d: lea    rdi,[rsp+0x18]
    0x208b562: mov    rsi,rax
    0x208b565: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x208b56a: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x208b56f: mov    rdi,rax
    0x208b572: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x208b577: mov    esi,0x1
    0x208b57c: mov    rdi,rax
    0x208b57f: call   1fa8750 <GameCore::AI::GlobalAi::GetHorizon(GameCore::AI::ValueHorizon) const@plt>
    0x208b584: mov    ebp,eax
    0x208b586: mov    rdi,r12
    0x208b589: call   1e486c0 <GameCore::Player::Instance::GetDiplomaticAI() const@plt>
    0x208b58e: mov    rdi,rax
    0x208b591: call   1e949b0 <GameCore::AI::Diplomatic::GetInfluenceModifiers() const@plt>
    0x208b596: lea    rbx,[rsp+0x10]
    0x208b59b: mov    ecx,0x5
    0x208b5a0: mov    rdi,rbx
    0x208b5a3: mov    rsi,QWORD PTR [rsp+0x20]
    0x208b5a8: lea    rdx,[rsp+0x18]
    0x208b5ad: mov    r8d,ebp
    0x208b5b0: mov    r9,r14
    0x208b5b3: push   rax
    0x208b5b4: push   r12
    0x208b5b6: call   1e1eb80 <GameCore::AI::ValueManager::InfluenceValue(int, FixedPointT<8u>, int, int, GameCore::Player::Instance const&, GameCore::Player::Instance const&, Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> > const*)@plt>
    0x208b5bb: add    rsp,0x10
    0x208b5bf: mov    rdi,rsp
    0x208b5c2: mov    rsi,rbx
    0x208b5c5: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x208b5ca: mov    rdi,r12
    0x208b5cd: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x208b5d2: mov    rdi,rax
    0x208b5d5: call   1fb8c08 <GameCore::Player::Influence::GetSuzerain() const@plt>
    0x208b5da: mov    ebx,eax
    0x208b5dc: cmp    ebx,0xffffffff
    0x208b5df: je     208b642
    0x208b5e1: mov    rdi,r14
    0x208b5e4: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x208b5e9: mov    rdi,rax
    0x208b5ec: mov    esi,ebx
    0x208b5ee: call   1fb9230 <GameCore::Player::Diplomacy::HasAllied(GameCore::PlayerTypes) const@plt>
    0x208b5f3: test   al,al
    0x208b5f5: je     208b60f
    0x208b5f7: lea    rdi,[rsp+0x8]
    0x208b5fc: xor    esi,esi
    0x208b5fe: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x208b603: lea    rbx,[rsp+0x10]
    0x208b608: mov    esi,0x320
    0x208b60d: jmp    208b62f
    0x208b60f: mov    rdi,r14
    0x208b612: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x208b617: mov    rdi,rax
    0x208b61a: mov    esi,ebx
    0x208b61c: call   1fb96e8 <GameCore::Player::Diplomacy::HasDeclaredFriendship(GameCore::PlayerTypes) const@plt>
    0x208b621: test   al,al
    0x208b623: je     208b642
    0x208b625: lea    rbx,[rsp+0x10]
    0x208b62a: mov    esi,0xc8
    0x208b62f: mov    rdi,rbx
    0x208b632: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208b637: mov    rdi,rsp
    0x208b63a: mov    rsi,rbx
    0x208b63d: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x208b642: mov    rax,QWORD PTR [rsp+0x20]
    0x208b647: cmp    eax,0x2
    0x208b64a: mov    rbp,rax
    0x208b64d: jl     208b67e
    0x208b64f: xor    ebx,ebx
    0x208b651: cmp    r15d,0x1
    0x208b655: setne  bl
    0x208b658: mov    rdi,QWORD PTR [rsp+0x28]
    0x208b65d: call   1fb95b0 <GameCore::Player::Influence::GetMostTokensReceived() const@plt>
    0x208b662: lea    ecx,[rbp+rbx*2+0x0]
    0x208b666: cmp    eax,ecx
    0x208b668: jle    208b481
    0x208b66e: cmp    r15d,0x1
    0x208b672: jne    208b693
    0x208b674: lea    rsi,[rsp+0x8]
    0x208b679: jmp    208b4b1
    0x208b67e: lea    rsi,[rsp+0x8]
    0x208b683: mov    rdx,rsp
    0x208b686: mov    rdi,r13
    0x208b689: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x208b68e: jmp    208b4b9
    0x208b693: mov    rdi,r14
    0x208b696: call   1e486c0 <GameCore::Player::Instance::GetDiplomaticAI() const@plt>
    0x208b69b: mov    r12,rax
    0x208b69e: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x208b6a3: mov    rdi,rax
    0x208b6a6: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x208b6ab: mov    rbx,rax
    0x208b6ae: mov    rdi,rbx
    0x208b6b1: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x208b6b6: mov    rbp,rax
    0x208b6b9: mov    rdi,rbx
    0x208b6bc: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x208b6c1: mov    r15,rax
    0x208b6c4: cmp    rbp,r15
    0x208b6c7: je     208b481
    0x208b6cd: nop    DWORD PTR [rax]
    0x208b6d0: mov    rdi,QWORD PTR [rsp+0x28]
    0x208b6d5: call   1fb8c08 <GameCore::Player::Influence::GetSuzerain() const@plt>
    0x208b6da: mov    ebx,eax
    0x208b6dc: mov    rdi,QWORD PTR [rbp+0x0]
    0x208b6e0: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208b6e5: cmp    ebx,eax
    0x208b6e7: jne    208b730
    0x208b6e9: mov    rax,QWORD PTR [r12]
    0x208b6ed: mov    rbx,QWORD PTR [rax+0x58]
    0x208b6f1: mov    rdi,QWORD PTR [rbp+0x0]
    0x208b6f5: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208b6fa: mov    rdi,r12
    0x208b6fd: mov    esi,eax
    0x208b6ff: call   rbx
    0x208b701: cmp    eax,0xfffffffb
    0x208b704: jl     208b674
    0x208b70a: mov    rdi,r14
    0x208b70d: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x208b712: mov    rbx,rax
    0x208b715: mov    rdi,QWORD PTR [rbp+0x0]
    0x208b719: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208b71e: mov    rdi,rbx
    0x208b721: mov    esi,eax
    0x208b723: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x208b728: test   al,al
    0x208b72a: jne    208b674
    0x208b730: add    rbp,0x8
    0x208b734: cmp    r15,rbp
    0x208b737: jne    208b6d0
    0x208b739: jmp    208b481
    */
    xp2::unimplemented(0x208b430);
}

// XP2 pending 0x208b740
bool MinorCivWarEvaluator::IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool) {
    /* XP2 assembly
    0x208b740: push   r15
    0x208b742: push   r14
    0x208b744: push   rbx
    0x208b745: sub    rsp,0x10
    0x208b749: mov    r14,rsi
    0x208b74c: mov    r15,rdi
    0x208b74f: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x208b754: mov    rbx,rax
    0x208b757: mov    rdi,r14
    0x208b75a: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208b75f: mov    QWORD PTR [rsp],0x0
    0x208b767: mov    edx,0x4396d725
    0x208b76c: xor    ecx,ecx
    0x208b76e: xor    r8d,r8d
    0x208b771: mov    r9d,0xffffffff
    0x208b777: mov    rdi,rbx
    0x208b77a: mov    esi,eax
    0x208b77c: call   1eabcc0 <GameCore::Player::Diplomacy::CanDeclareWarOn(GameCore::PlayerTypes, GameCore::WarTypes, bool, bool, int, Data::TypedVariantMap*) const@plt>
    0x208b781: test   al,al
    0x208b783: je     208b7bb
    0x208b785: mov    rdi,r15
    0x208b788: call   1e9f9c0 <GameCore::Player::Instance::GetMilitaryAI() const@plt>
    0x208b78d: mov    rbx,rax
    0x208b790: mov    rdi,r14
    0x208b793: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208b798: mov    edx,0x1
    0x208b79d: mov    ecx,0x2
    0x208b7a2: mov    r8d,0x5
    0x208b7a8: mov    rdi,rbx
    0x208b7ab: mov    esi,eax
    0x208b7ad: add    rsp,0x10
    0x208b7b1: pop    rbx
    0x208b7b2: pop    r14
    0x208b7b4: pop    r15
    0x208b7b6: jmp    1fb8d90 <GameCore::AI::Military::HasOperationAgainst(GameCore::PlayerTypes, bool, int, GameCore::AI::Operation::OPERATION_POINTS) const@plt>
    0x208b7bb: xor    eax,eax
    0x208b7bd: add    rsp,0x10
    0x208b7c1: pop    rbx
    0x208b7c2: pop    r14
    0x208b7c4: pop    r15
    0x208b7c6: ret
    */
    xp2::unimplemented(0x208b740);
}

// XP2 pending 0x208b7d0
void MinorCivWarEvaluator::PrepareAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    /* XP2 assembly
    0x208b7d0: push   r14
    0x208b7d2: push   rbx
    0x208b7d3: push   rax
    0x208b7d4: mov    rbx,rsi
    0x208b7d7: call   1e126b0 <GameCore::Player::Instance::GetMilitaryAI()@plt>
    0x208b7dc: mov    r14,rax
    0x208b7df: mov    rdi,rbx
    0x208b7e2: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208b7e7: mov    edx,0x1
    0x208b7ec: mov    rdi,r14
    0x208b7ef: mov    esi,eax
    0x208b7f1: add    rsp,0x8
    0x208b7f5: pop    rbx
    0x208b7f6: pop    r14
    0x208b7f8: jmp    1fb9560 <GameCore::AI::Military::PrepareForWarWith(GameCore::PlayerTypes, bool)@plt>
    */
    xp2::unimplemented(0x208b7d0);
}

// XP2 pending 0x208b800
void MinorCivWarEvaluator::TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    /* XP2 assembly
    0x208b800: push   rbp
    0x208b801: push   rbx
    0x208b802: push   rax
    0x208b803: mov    rbx,rsi
    0x208b806: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208b80b: mov    ebp,eax
    0x208b80d: mov    rdi,rbx
    0x208b810: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208b815: mov    edx,0x4396d725
    0x208b81a: xor    ecx,ecx
    0x208b81c: mov    edi,ebp
    0x208b81e: mov    esi,eax
    0x208b820: call   1e5d950 <GameCore::Diplomacy::Action::SetWarState::Create(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::WarTypes, bool)@plt>
    0x208b825: mov    rdi,rax
    0x208b828: add    rsp,0x8
    0x208b82c: pop    rbx
    0x208b82d: pop    rbp
    0x208b82e: jmp    1f3a160 <GameCore::Diplomacy::Manager::SendAction(GameCore::Diplomacy::Action::Instance*)@plt>
    */
    xp2::unimplemented(0x208b800);
}

// XP2 pending 0x20935e0
GameCore::FixedPoint MinorCivWarEvaluator::Cost(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *) {
    /* XP2 assembly
    0x20935e0: push   rbx
    0x20935e1: mov    rbx,rdi
    0x20935e4: xor    esi,esi
    0x20935e6: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20935eb: mov    rax,rbx
    0x20935ee: pop    rbx
    0x20935ef: ret
    */
    xp2::unimplemented(0x20935e0);
}

// XP2 pending 0x20935f0
GameCore::FixedPoint MinorCivWarEvaluator::EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, unsigned int & secondData, GameCore::AI::DealDirection direction) {
    /* XP2 assembly
    0x20935f0: push   rbx
    0x20935f1: mov    rbx,rdi
    0x20935f4: xor    esi,esi
    0x20935f6: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20935fb: mov    rax,rbx
    0x20935fe: pop    rbx
    0x20935ff: ret
    */
    xp2::unimplemented(0x20935f0);
}

} // namespace xp2::GameCore::AI
