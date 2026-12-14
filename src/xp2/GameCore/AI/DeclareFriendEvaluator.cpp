#include "xp2/GameCore/AI/DeclareFriendEvaluator.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x2086450
GameCore::FixedPoint DeclareFriendEvaluator::Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    /* XP2 assembly
    0x2086450: push   rbp
    0x2086451: push   r15
    0x2086453: push   r14
    0x2086455: push   r13
    0x2086457: push   r12
    0x2086459: push   rbx
    0x208645a: sub    rsp,0x28
    0x208645e: mov    r12,rcx
    0x2086461: mov    r15,rdx
    0x2086464: mov    r14,rsi
    0x2086467: mov    rbx,rdi
    0x208646a: mov    rdi,r15
    0x208646d: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2086472: mov    rdi,r12
    0x2086475: mov    esi,eax
    0x2086477: call   1ea4cf0 <GameCore::AI::Diplomatic::IsMajorThreat(GameCore::PlayerTypes) const@plt>
    0x208647c: test   al,al
    0x208647e: je     2086494
    0x2086480: mov    rsi,QWORD PTR [rip+0x1a85f01]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x2086487: mov    rdi,rbx
    0x208648a: call   1e27920 <FixedPointT<8u>::operator-() const@plt>
    0x208648f: jmp    2086629
    0x2086494: mov    QWORD PTR [rsp+0x20],rbx
    0x2086499: mov    rbp,QWORD PTR [rip+0x1a951f8]        # 3b1b698 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_FRIENDSHIP-0xe52e0>
    0x20864a0: mov    r8d,DWORD PTR [rbp+0x0]
    0x20864a4: lea    r13,[rsp+0x18]
    0x20864a9: mov    rdi,r13
    0x20864ac: mov    rsi,r14
    0x20864af: mov    rdx,r15
    0x20864b2: mov    rcx,r12
    0x20864b5: call   1ec45b0 <GameCore::AI::DiploActions::GetActionCost(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions)@plt>
    0x20864ba: mov    r8d,DWORD PTR [rbp+0x0]
    0x20864be: mov    DWORD PTR [rsp],0x0
    0x20864c5: lea    rbx,[rsp+0x10]
    0x20864ca: mov    r9d,0x1
    0x20864d0: mov    rdi,rbx
    0x20864d3: mov    rdx,r15
    0x20864d6: mov    rcx,r12
    0x20864d9: call   1f46f80 <GameCore::AI::DiploActions::GetThreatValue(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions, GameCore::AI::DiploActions::ActionScaling, bool)@plt>
    0x20864de: mov    rdi,r13
    0x20864e1: mov    rsi,rbx
    0x20864e4: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x20864e9: mov    r8d,DWORD PTR [rbp+0x0]
    0x20864ed: mov    DWORD PTR [rsp],0x1
    0x20864f4: lea    rbx,[rsp+0x10]
    0x20864f9: mov    r9d,0x1
    0x20864ff: mov    rdi,rbx
    0x2086502: mov    rdx,r15
    0x2086505: mov    rcx,r12
    0x2086508: call   1f866a0 <GameCore::AI::DiploActions::GetTrustValue(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions, GameCore::AI::DiploActions::ActionScaling, bool)@plt>
    0x208650d: mov    rdi,r13
    0x2086510: mov    rsi,rbx
    0x2086513: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x2086518: mov    rax,QWORD PTR [r12]
    0x208651c: mov    rbx,QWORD PTR [rax+0x38]
    0x2086520: mov    rdi,r15
    0x2086523: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2086528: mov    rdi,r12
    0x208652b: mov    esi,eax
    0x208652d: call   rbx
    0x208652f: xor    ecx,ecx
    0x2086531: test   al,al
    0x2086533: mov    esi,0x14
    0x2086538: cmove  esi,ecx
    0x208653b: lea    rbx,[rsp+0x10]
    0x2086540: mov    rdi,rbx
    0x2086543: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2086548: mov    rdi,r13
    0x208654b: mov    rsi,rbx
    0x208654e: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x2086553: mov    rdi,r14
    0x2086556: call   1e9f9c0 <GameCore::Player::Instance::GetMilitaryAI() const@plt>
    0x208655b: mov    rbx,rax
    0x208655e: mov    rdi,r15
    0x2086561: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2086566: xor    edx,edx
    0x2086568: xor    ecx,ecx
    0x208656a: mov    r8d,0xffffffff
    0x2086570: mov    rdi,rbx
    0x2086573: mov    esi,eax
    0x2086575: call   1fb8d90 <GameCore::AI::Military::HasOperationAgainst(GameCore::PlayerTypes, bool, int, GameCore::AI::Operation::OPERATION_POINTS) const@plt>
    0x208657a: test   al,al
    0x208657c: je     208659d
    0x208657e: lea    rbx,[rsp+0x10]
    0x2086583: mov    esi,0x1e
    0x2086588: mov    rdi,rbx
    0x208658b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2086590: lea    rdi,[rsp+0x18]
    0x2086595: mov    rsi,rbx
    0x2086598: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x208659d: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20865a2: mov    rdi,rax
    0x20865a5: call   1f67580 <GameCore::Player::Manager::GetAliveMajorIDs() const@plt>
    0x20865aa: mov    rbp,rax
    0x20865ad: mov    rdi,rbp
    0x20865b0: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x20865b5: mov    rbx,rax
    0x20865b8: mov    rdi,rbp
    0x20865bb: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x20865c0: mov    rbp,rax
    0x20865c3: cmp    rbx,rbp
    0x20865c6: je     2086617
    0x20865c8: lea    r15,[rsp+0x10]
    0x20865cd: lea    r12,[rsp+0x18]
    0x20865d2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20865e0: mov    rdi,r14
    0x20865e3: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x20865e8: mov    esi,DWORD PTR [rbx]
    0x20865ea: mov    rdi,rax
    0x20865ed: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x20865f2: test   al,al
    0x20865f4: je     208660e
    0x20865f6: mov    esi,0x5
    0x20865fb: mov    rdi,r15
    0x20865fe: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2086603: mov    rdi,r12
    0x2086606: mov    rsi,r15
    0x2086609: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x208660e: add    rbx,0x4
    0x2086612: cmp    rbp,rbx
    0x2086615: jne    20865e0
    0x2086617: lea    rsi,[rsp+0x18]
    0x208661c: mov    rbx,QWORD PTR [rsp+0x20]
    0x2086621: mov    rdi,rbx
    0x2086624: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2086629: mov    rax,rbx
    0x208662c: add    rsp,0x28
    0x2086630: pop    rbx
    0x2086631: pop    r12
    0x2086633: pop    r13
    0x2086635: pop    r14
    0x2086637: pop    r15
    0x2086639: pop    rbp
    0x208663a: ret
    */
    xp2::unimplemented(0x2086450);
}

// XP2 pending 0x2086640
GameCore::FixedPoint DeclareFriendEvaluator::Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    /* XP2 assembly
    0x2086640: push   rbp
    0x2086641: push   r15
    0x2086643: push   r14
    0x2086645: push   r13
    0x2086647: push   r12
    0x2086649: push   rbx
    0x208664a: sub    rsp,0x28
    0x208664e: mov    r15,rcx
    0x2086651: mov    r12,rdx
    0x2086654: mov    r13,rsi
    0x2086657: mov    rbx,rdi
    0x208665a: mov    rdi,r12
    0x208665d: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2086662: mov    rdi,r15
    0x2086665: mov    esi,eax
    0x2086667: call   1ea4cf0 <GameCore::AI::Diplomatic::IsMajorThreat(GameCore::PlayerTypes) const@plt>
    0x208666c: test   al,al
    0x208666e: je     208667f
    0x2086670: xor    esi,esi
    0x2086672: mov    rdi,rbx
    0x2086675: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208667a: jmp    20867b9
    0x208667f: mov    QWORD PTR [rsp+0x20],rbx
    0x2086684: mov    rbx,QWORD PTR [rip+0x1a9500d]        # 3b1b698 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_FRIENDSHIP-0xe52e0>
    0x208668b: mov    r8d,DWORD PTR [rbx]
    0x208668e: lea    r14,[rsp+0x18]
    0x2086693: mov    rdi,r14
    0x2086696: mov    rsi,r13
    0x2086699: mov    rdx,r12
    0x208669c: mov    rcx,r15
    0x208669f: call   1f69890 <GameCore::AI::DiploActions::GetActionWorth(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions)@plt>
    0x20866a4: mov    r8d,DWORD PTR [rbx]
    0x20866a7: mov    DWORD PTR [rsp],0x0
    0x20866ae: lea    rbp,[rsp+0x10]
    0x20866b3: mov    r9d,0x1
    0x20866b9: mov    rdi,rbp
    0x20866bc: mov    rdx,r12
    0x20866bf: mov    rcx,r15
    0x20866c2: call   1f46f80 <GameCore::AI::DiploActions::GetThreatValue(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions, GameCore::AI::DiploActions::ActionScaling, bool)@plt>
    0x20866c7: mov    rdi,r14
    0x20866ca: mov    rsi,rbp
    0x20866cd: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x20866d2: mov    r8d,DWORD PTR [rbx]
    0x20866d5: mov    DWORD PTR [rsp],0x1
    0x20866dc: lea    rbp,[rsp+0x10]
    0x20866e1: mov    r9d,0x1
    0x20866e7: mov    rdi,rbp
    0x20866ea: mov    rdx,r12
    0x20866ed: mov    rcx,r15
    0x20866f0: call   1f866a0 <GameCore::AI::DiploActions::GetTrustValue(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions, GameCore::AI::DiploActions::ActionScaling, bool)@plt>
    0x20866f5: mov    rdi,r14
    0x20866f8: mov    rsi,rbp
    0x20866fb: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2086700: mov    rax,QWORD PTR [r15]
    0x2086703: mov    rbx,QWORD PTR [rax+0x38]
    0x2086707: mov    rdi,r12
    0x208670a: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208670f: mov    rdi,r15
    0x2086712: mov    esi,eax
    0x2086714: call   rbx
    0x2086716: xor    ecx,ecx
    0x2086718: test   al,al
    0x208671a: mov    esi,0x14
    0x208671f: cmove  esi,ecx
    0x2086722: lea    rbp,[rsp+0x10]
    0x2086727: mov    rdi,rbp
    0x208672a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208672f: mov    rdi,r14
    0x2086732: mov    rsi,rbp
    0x2086735: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x208673a: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x208673f: mov    rdi,rax
    0x2086742: call   1f67580 <GameCore::Player::Manager::GetAliveMajorIDs() const@plt>
    0x2086747: mov    rbp,rax
    0x208674a: mov    rdi,rbp
    0x208674d: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2086752: mov    rbx,rax
    0x2086755: mov    rdi,rbp
    0x2086758: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x208675d: mov    rbp,rax
    0x2086760: cmp    rbx,rbp
    0x2086763: je     20867a7
    0x2086765: lea    r15,[rsp+0x10]
    0x208676a: lea    r12,[rsp+0x18]
    0x208676f: nop
    0x2086770: mov    rdi,r13
    0x2086773: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2086778: mov    esi,DWORD PTR [rbx]
    0x208677a: mov    rdi,rax
    0x208677d: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x2086782: test   al,al
    0x2086784: je     208679e
    0x2086786: mov    esi,0x14
    0x208678b: mov    rdi,r15
    0x208678e: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2086793: mov    rdi,r12
    0x2086796: mov    rsi,r15
    0x2086799: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x208679e: add    rbx,0x4
    0x20867a2: cmp    rbp,rbx
    0x20867a5: jne    2086770
    0x20867a7: lea    rsi,[rsp+0x18]
    0x20867ac: mov    rbx,QWORD PTR [rsp+0x20]
    0x20867b1: mov    rdi,rbx
    0x20867b4: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20867b9: mov    rax,rbx
    0x20867bc: add    rsp,0x28
    0x20867c0: pop    rbx
    0x20867c1: pop    r12
    0x20867c3: pop    r13
    0x20867c5: pop    r14
    0x20867c7: pop    r15
    0x20867c9: pop    rbp
    0x20867ca: ret
    */
    xp2::unimplemented(0x2086640);
}

// XP2 pending 0x20867d0
bool DeclareFriendEvaluator::IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool isPrepped) {
    /* XP2 assembly
    0x20867d0: push   rbp
    0x20867d1: push   r15
    0x20867d3: push   r14
    0x20867d5: push   r12
    0x20867d7: push   rbx
    0x20867d8: mov    r15,rsi
    0x20867db: mov    r14,rdi
    0x20867de: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x20867e3: mov    rbx,rax
    0x20867e6: mov    rax,QWORD PTR [rip+0x1a94eab]        # 3b1b698 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_FRIENDSHIP-0xe52e0>
    0x20867ed: mov    ebp,DWORD PTR [rax]
    0x20867ef: mov    rdi,r15
    0x20867f2: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20867f7: xor    r12d,r12d
    0x20867fa: mov    ecx,0x0
    0x20867ff: mov    r8d,0x0
    0x2086805: mov    r9d,0x0
    0x208680b: mov    rdi,rbx
    0x208680e: mov    esi,ebp
    0x2086810: mov    edx,eax
    0x2086812: push   0x1
    0x2086814: push   0x0
    0x2086816: call   1f32520 <GameCore::Player::Diplomacy::IsDiplomaticActionValid(GameCore::AI::DiplomaticActions, GameCore::PlayerTypes, bool, bool, bool, Data::TypedVariantMap*, bool) const@plt>
    0x208681b: add    rsp,0x10
    0x208681f: test   al,al
    0x2086821: je     2086878
    0x2086823: mov    rdi,r15
    0x2086826: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x208682b: test   al,al
    0x208682d: je     2086875
    0x208682f: mov    rdi,r14
    0x2086832: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2086837: mov    rbx,rax
    0x208683a: mov    rdi,r15
    0x208683d: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2086842: mov    rdi,rbx
    0x2086845: mov    esi,eax
    0x2086847: call   1f6f310 <GameCore::Player::Diplomacy::GetLastTurnOfferedDeal(GameCore::PlayerTypes) const@plt>
    0x208684c: mov    ebx,eax
    0x208684e: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x2086853: mov    rdi,rax
    0x2086856: call   1f4dc70 <GameCore::Game::GlobalParameters::AI_TURNS_BETWEEN_FRIENDSHIP_OFFERS() const@plt>
    0x208685b: mov    ebp,eax
    0x208685d: add    ebp,ebx
    0x208685f: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2086864: mov    rdi,rax
    0x2086867: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x208686c: cmp    ebp,eax
    0x208686e: jle    2086875
    0x2086870: xor    r12d,r12d
    0x2086873: jmp    2086878
    0x2086875: mov    r12b,0x1
    0x2086878: mov    eax,r12d
    0x208687b: pop    rbx
    0x208687c: pop    r12
    0x208687e: pop    r14
    0x2086880: pop    r15
    0x2086882: pop    rbp
    0x2086883: ret
    */
    xp2::unimplemented(0x20867d0);
}

// XP2 pending 0x2086890
void DeclareFriendEvaluator::TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    /* XP2 assembly
    0x2086890: push   rbp
    0x2086891: push   r14
    0x2086893: push   rbx
    0x2086894: mov    r14,rsi
    0x2086897: mov    rbx,rdi
    0x208689a: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208689f: mov    ebp,eax
    0x20868a1: mov    rdi,r14
    0x20868a4: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20868a9: mov    edx,0x1
    0x20868ae: xor    ecx,ecx
    0x20868b0: mov    edi,ebp
    0x20868b2: mov    esi,eax
    0x20868b4: call   1e50e90 <GameCore::Diplomacy::Action::SetFriend::Create(GameCore::PlayerTypes, GameCore::PlayerTypes, bool, bool)@plt>
    0x20868b9: mov    rdi,rax
    0x20868bc: call   1f3a160 <GameCore::Diplomacy::Manager::SendAction(GameCore::Diplomacy::Action::Instance*)@plt>
    0x20868c1: mov    rdi,rbx
    0x20868c4: call   1e9d610 <GameCore::Player::Instance::EditDiplomacy()@plt>
    0x20868c9: mov    rbx,rax
    0x20868cc: mov    rdi,r14
    0x20868cf: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20868d4: mov    ebp,eax
    0x20868d6: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x20868db: mov    rdi,rax
    0x20868de: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x20868e3: mov    rdi,rbx
    0x20868e6: mov    esi,ebp
    0x20868e8: mov    edx,eax
    0x20868ea: pop    rbx
    0x20868eb: pop    r14
    0x20868ed: pop    rbp
    0x20868ee: jmp    1f53ae0 <GameCore::Player::Diplomacy::SetLastTurnOfferedDeal(GameCore::PlayerTypes, int)@plt>
    */
    xp2::unimplemented(0x2086890);
}

// XP2 pending 0x2092f30
void DeclareFriendEvaluator::PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &) {
    /* XP2 assembly
    0x2092f30: ret
    */
    xp2::unimplemented(0x2092f30);
}

// XP2 pending 0x2092f40
GameCore::FixedPoint DeclareFriendEvaluator::EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, unsigned int & secondData, GameCore::AI::DealDirection direction) {
    /* XP2 assembly
    0x2092f40: push   rbx
    0x2092f41: mov    rbx,rdi
    0x2092f44: xor    esi,esi
    0x2092f46: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2092f4b: mov    rax,rbx
    0x2092f4e: pop    rbx
    0x2092f4f: ret
    */
    xp2::unimplemented(0x2092f40);
}

} // namespace xp2::GameCore::AI
