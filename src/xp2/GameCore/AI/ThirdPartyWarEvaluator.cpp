#include "xp2/GameCore/AI/ThirdPartyWarEvaluator.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20892a0
GameCore::FixedPoint ThirdPartyWarEvaluator::Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic *) {
    /* XP2 assembly
    0x20892a0: push   rbx
    0x20892a1: mov    rbx,rdi
    0x20892a4: xor    esi,esi
    0x20892a6: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20892ab: mov    rax,rbx
    0x20892ae: pop    rbx
    0x20892af: ret
    */
    xp2::unimplemented(0x20892a0);
}

// XP2 pending 0x20892b0
GameCore::FixedPoint ThirdPartyWarEvaluator::Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    /* XP2 assembly
    0x20892b0: push   rbp
    0x20892b1: push   r15
    0x20892b3: push   r14
    0x20892b5: push   r13
    0x20892b7: push   r12
    0x20892b9: push   rbx
    0x20892ba: sub    rsp,0x18
    0x20892be: mov    r14,rcx
    0x20892c1: mov    r15,rdx
    0x20892c4: mov    rbx,rsi
    0x20892c7: mov    r13,rdi
    0x20892ca: mov    rdi,rbx
    0x20892cd: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x20892d2: mov    rdi,rax
    0x20892d5: call   1e4d620 <GameCore::Player::Diplomacy::NumMajorCivWars() const@plt>
    0x20892da: test   eax,eax
    0x20892dc: je     20892ff
    0x20892de: mov    rdi,rbx
    0x20892e1: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x20892e6: mov    r12,rax
    0x20892e9: mov    rdi,r15
    0x20892ec: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20892f1: mov    rdi,r12
    0x20892f4: mov    esi,eax
    0x20892f6: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x20892fb: test   al,al
    0x20892fd: je     208930e
    0x20892ff: mov    rsi,QWORD PTR [rip+0x1a83082]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x2089306: mov    rdi,r13
    0x2089309: jmp    20893be
    0x208930e: mov    rbp,QWORD PTR [rip+0x1a81773]        # 3b0aa88 <GameCore::AI::INDEX_DIPLOACTION_THIRD_PARTY_WAR-0xf5f10>
    0x2089315: mov    r8d,DWORD PTR [rbp+0x0]
    0x2089319: lea    r12,[rsp+0x10]
    0x208931e: mov    rdi,r12
    0x2089321: mov    rsi,rbx
    0x2089324: mov    rdx,r15
    0x2089327: mov    rcx,r14
    0x208932a: call   1f69890 <GameCore::AI::DiploActions::GetActionWorth(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions)@plt>
    0x208932f: mov    rdi,rbx
    0x2089332: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2089337: mov    rdi,rax
    0x208933a: call   1e4d620 <GameCore::Player::Diplomacy::NumMajorCivWars() const@plt>
    0x208933f: imul   esi,eax,0x32
    0x2089342: lea    rbx,[rsp+0x8]
    0x2089347: mov    rdi,rbx
    0x208934a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208934f: mov    rdi,r12
    0x2089352: mov    rsi,rbx
    0x2089355: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x208935a: mov    r8d,DWORD PTR [rbp+0x0]
    0x208935e: mov    DWORD PTR [rsp],0x1
    0x2089365: lea    rbx,[rsp+0x8]
    0x208936a: mov    r9d,0x2
    0x2089370: mov    rdi,rbx
    0x2089373: mov    rdx,r15
    0x2089376: mov    rcx,r14
    0x2089379: call   1f46f80 <GameCore::AI::DiploActions::GetThreatValue(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions, GameCore::AI::DiploActions::ActionScaling, bool)@plt>
    0x208937e: mov    rdi,r12
    0x2089381: mov    rsi,rbx
    0x2089384: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2089389: mov    r8d,DWORD PTR [rbp+0x0]
    0x208938d: mov    DWORD PTR [rsp],0x1
    0x2089394: lea    rbx,[rsp+0x8]
    0x2089399: mov    r9d,0x1
    0x208939f: mov    rdi,rbx
    0x20893a2: mov    rdx,r15
    0x20893a5: mov    rcx,r14
    0x20893a8: call   1f866a0 <GameCore::AI::DiploActions::GetTrustValue(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions, GameCore::AI::DiploActions::ActionScaling, bool)@plt>
    0x20893ad: mov    rdi,r12
    0x20893b0: mov    rsi,rbx
    0x20893b3: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x20893b8: mov    rdi,r13
    0x20893bb: mov    rsi,r12
    0x20893be: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20893c3: mov    rax,r13
    0x20893c6: add    rsp,0x18
    0x20893ca: pop    rbx
    0x20893cb: pop    r12
    0x20893cd: pop    r13
    0x20893cf: pop    r14
    0x20893d1: pop    r15
    0x20893d3: pop    rbp
    0x20893d4: ret
    */
    xp2::unimplemented(0x20892b0);
}

// XP2 pending 0x20893e0
bool ThirdPartyWarEvaluator::IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool) {
    /* XP2 assembly
    0x20893e0: xor    eax,eax
    0x20893e2: ret
    */
    xp2::unimplemented(0x20893e0);
}

// XP2 pending 0x20893f0
void ThirdPartyWarEvaluator::TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    /* XP2 assembly
    0x20893f0: ret
    */
    xp2::unimplemented(0x20893f0);
}

// XP2 pending 0x2089400
GameCore::FixedPoint ThirdPartyWarEvaluator::EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, unsigned int & secondData, GameCore::AI::DealDirection direction) {
    /* XP2 assembly
    0x2089400: push   rbp
    0x2089401: push   r15
    0x2089403: push   r14
    0x2089405: push   r13
    0x2089407: push   r12
    0x2089409: push   rbx
    0x208940a: sub    rsp,0x78
    0x208940e: mov    r12d,r9d
    0x2089411: mov    r13,rsi
    0x2089414: mov    r15,rdi
    0x2089417: mov    ebp,DWORD PTR [rcx]
    0x2089419: cmp    ebp,0xffffffff
    0x208941c: je     20895bb
    0x2089422: mov    eax,DWORD PTR [r8]
    0x2089425: cmp    eax,0xffffffff
    0x2089428: je     20895bb
    0x208942e: mov    DWORD PTR [rsp+0x1c],eax
    0x2089432: mov    rdi,r13
    0x2089435: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x208943a: mov    rdi,rax
    0x208943d: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x2089442: mov    rdi,rax
    0x2089445: call   1e99320 <GameCore::AI::CivKnowledge::GetKnownCities() const@plt>
    0x208944a: mov    r14,rax
    0x208944d: mov    rdi,r14
    0x2089450: call   1f70f00 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2089455: mov    rbx,rax
    0x2089458: mov    rdi,r14
    0x208945b: call   1e71510 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2089460: mov    r14,rax
    0x2089463: cmp    rbx,r14
    0x2089466: je     20894af
    0x2089468: mov    QWORD PTR [rsp+0x30],r15
    0x208946d: add    r14,0xffffffffffffff20
    0x2089474: xor    r15d,r15d
    0x2089477: nop    WORD PTR [rax+rax*1+0x0]
    0x2089480: mov    rdi,rbx
    0x2089483: call   1ecc860 <GameCore::AI::CityKnowledge::GetOwner() const@plt>
    0x2089488: lea    rdx,[rbx+0xe0]
    0x208948f: mov    cl,0x1
    0x2089491: cmp    eax,ebp
    0x2089493: je     2089498
    0x2089495: mov    ecx,r15d
    0x2089498: je     20894a5
    0x208949a: mov    r15d,ecx
    0x208949d: cmp    r14,rbx
    0x20894a0: mov    rbx,rdx
    0x20894a3: jne    2089480
    0x20894a5: test   cl,0x1
    0x20894a8: mov    r15,QWORD PTR [rsp+0x30]
    0x20894ad: jne    20894c9
    0x20894af: mov    rdi,r13
    0x20894b2: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x20894b7: mov    rdi,rax
    0x20894ba: mov    esi,ebp
    0x20894bc: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x20894c1: test   al,al
    0x20894c3: je     20895bb
    0x20894c9: mov    rdi,r13
    0x20894cc: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x20894d1: lea    rbx,[rsp+0x70]
    0x20894d6: mov    rdi,rbx
    0x20894d9: mov    rsi,rax
    0x20894dc: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x20894e1: mov    DWORD PTR [rsp],0x0
    0x20894e8: lea    rdi,[rsp+0x10]
    0x20894ed: mov    esi,0x73b8c966
    0x20894f2: mov    ecx,0x5
    0x20894f7: mov    rdx,rbx
    0x20894fa: mov    r8,r13
    0x20894fd: mov    r9d,ebp
    0x2089500: call   1ef0190 <GameCore::AI::ValueManager::Value(GameCore::WarTypes, FixedPointT<8u>, int, GameCore::Player::Instance const&, GameCore::PlayerTypes, bool)@plt>
    0x2089505: mov    rdi,r13
    0x2089508: test   r12d,r12d
    0x208950b: je     20895fb
    0x2089511: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x2089516: lea    rbx,[rsp+0x40]
    0x208951b: mov    rdi,rbx
    0x208951e: mov    rsi,rax
    0x2089521: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x2089526: mov    DWORD PTR [rsp],0x0
    0x208952d: lea    r12,[rsp+0x18]
    0x2089532: mov    ecx,0x5
    0x2089537: mov    esi,DWORD PTR [rsp+0x1c]
    0x208953b: mov    rdi,r12
    0x208953e: mov    rdx,rbx
    0x2089541: mov    r8,r13
    0x2089544: mov    r9d,ebp
    0x2089547: call   1ef0190 <GameCore::AI::ValueManager::Value(GameCore::WarTypes, FixedPointT<8u>, int, GameCore::Player::Instance const&, GameCore::PlayerTypes, bool)@plt>
    0x208954c: lea    rbx,[rsp+0x28]
    0x2089551: xor    esi,esi
    0x2089553: mov    rdi,rbx
    0x2089556: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208955b: lea    rdi,[rsp+0x10]
    0x2089560: mov    rsi,rbx
    0x2089563: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x2089568: test   al,al
    0x208956a: je     2089662
    0x2089570: lea    r14,[rsp+0x38]
    0x2089575: mov    esi,0x64
    0x208957a: mov    rdi,r14
    0x208957d: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2089582: lea    rbp,[rsp+0x20]
    0x2089587: mov    esi,0xffffffff
    0x208958c: mov    rdi,rbp
    0x208958f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2089594: mov    rdi,rbx
    0x2089597: mov    rsi,r14
    0x208959a: mov    rdx,rbp
    0x208959d: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20895a2: mov    rdi,r12
    0x20895a5: mov    rsi,rbx
    0x20895a8: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x20895ad: test   al,al
    0x20895af: cmovne r12,rbx
    0x20895b3: mov    rdi,r15
    0x20895b6: mov    rsi,r12
    0x20895b9: jmp    20895cb
    0x20895bb: cmp    r12d,0x1
    0x20895bf: jne    20895d5
    0x20895c1: mov    rsi,QWORD PTR [rip+0x1a82dc0]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x20895c8: mov    rdi,r15
    0x20895cb: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20895d0: jmp    2089674
    0x20895d5: lea    rbx,[rsp+0x10]
    0x20895da: mov    esi,0xffffffff
    0x20895df: mov    rdi,rbx
    0x20895e2: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20895e7: mov    rsi,QWORD PTR [rip+0x1a82d9a]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x20895ee: mov    rdi,r15
    0x20895f1: mov    rdx,rbx
    0x20895f4: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20895f9: jmp    2089674
    0x20895fb: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x2089600: lea    rbx,[rsp+0x68]
    0x2089605: mov    rdi,rbx
    0x2089608: mov    rsi,rax
    0x208960b: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x2089610: mov    DWORD PTR [rsp],0x0
    0x2089617: lea    rdi,[rsp+0x18]
    0x208961c: mov    ecx,0x5
    0x2089621: mov    esi,DWORD PTR [rsp+0x1c]
    0x2089625: mov    rdx,rbx
    0x2089628: mov    r8,r13
    0x208962b: mov    r9d,ebp
    0x208962e: call   1ef0190 <GameCore::AI::ValueManager::Value(GameCore::WarTypes, FixedPointT<8u>, int, GameCore::Player::Instance const&, GameCore::PlayerTypes, bool)@plt>
    0x2089633: lea    rbx,[rsp+0x28]
    0x2089638: xor    esi,esi
    0x208963a: mov    rdi,rbx
    0x208963d: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2089642: lea    rdi,[rsp+0x10]
    0x2089647: mov    rsi,rbx
    0x208964a: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x208964f: test   al,al
    0x2089651: je     2089686
    0x2089653: lea    rsi,[rsp+0x18]
    0x2089658: mov    rdi,r15
    0x208965b: call   1e27920 <FixedPointT<8u>::operator-() const@plt>
    0x2089660: jmp    2089674
    0x2089662: lea    rsi,[rsp+0x18]
    0x2089667: lea    rdx,[rsp+0x10]
    0x208966c: mov    rdi,r15
    0x208966f: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x2089674: mov    rax,r15
    0x2089677: add    rsp,0x78
    0x208967b: pop    rbx
    0x208967c: pop    r12
    0x208967e: pop    r13
    0x2089680: pop    r14
    0x2089682: pop    r15
    0x2089684: pop    rbp
    0x2089685: ret
    0x2089686: lea    r14,[rsp+0x20]
    0x208968b: movss  xmm0,DWORD PTR [rip+0xd72cc1]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x2089693: mov    rdi,r14
    0x2089696: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x208969b: lea    rbp,[rsp+0x60]
    0x20896a0: lea    rsi,[rsp+0x10]
    0x20896a5: mov    rdi,rbp
    0x20896a8: mov    rdx,r14
    0x20896ab: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20896b0: lea    rdx,[rsp+0x18]
    0x20896b5: mov    rdi,rbx
    0x20896b8: mov    rsi,rbp
    0x20896bb: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x20896c0: lea    r14,[rsp+0x50]
    0x20896c5: mov    esi,0x64
    0x20896ca: mov    rdi,r14
    0x20896cd: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20896d2: mov    rbp,r15
    0x20896d5: lea    r15,[rsp+0x48]
    0x20896da: mov    esi,0xffffffff
    0x20896df: mov    rdi,r15
    0x20896e2: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20896e7: lea    r12,[rsp+0x58]
    0x20896ec: mov    rdi,r12
    0x20896ef: mov    rsi,r14
    0x20896f2: mov    rdx,r15
    0x20896f5: mov    r15,rbp
    0x20896f8: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20896fd: mov    rdi,rbx
    0x2089700: mov    rsi,r12
    0x2089703: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x2089708: test   al,al
    0x208970a: cmovne rbx,r12
    0x208970e: mov    rdi,r15
    0x2089711: mov    rsi,rbx
    0x2089714: jmp    20895cb
    */
    xp2::unimplemented(0x2089400);
}

// XP2 pending 0x2092300
void ThirdPartyWarEvaluator::PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &) {
    /* XP2 assembly
    0x2092300: ret
    */
    xp2::unimplemented(0x2092300);
}

} // namespace xp2::GameCore::AI
