#include "xp2/GameCore/AI/OpenBordersEvaluator.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x208a200
GameCore::FixedPoint OpenBordersEvaluator::Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    /* XP2 assembly
    0x208a200: push   r15
    0x208a202: push   r14
    0x208a204: push   r13
    0x208a206: push   r12
    0x208a208: push   rbx
    0x208a209: sub    rsp,0x20
    0x208a20d: mov    r14,rcx
    0x208a210: mov    r15,rdx
    0x208a213: mov    rbx,rdi
    0x208a216: mov    r13,QWORD PTR [rip+0x1a92b73]        # 3b1cd90 <GameCore::AI::INDEX_DIPLOACTION_OPEN_BORDERS-0xe3c14>
    0x208a21d: mov    r8d,DWORD PTR [r13+0x0]
    0x208a221: call   1ec45b0 <GameCore::AI::DiploActions::GetActionCost(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions)@plt>
    0x208a226: mov    r8d,DWORD PTR [r13+0x0]
    0x208a22a: mov    DWORD PTR [rsp],0x0
    0x208a231: lea    r12,[rsp+0x18]
    0x208a236: mov    r9d,0x1
    0x208a23c: mov    rdi,r12
    0x208a23f: mov    rdx,r15
    0x208a242: mov    rcx,r14
    0x208a245: call   1f46f80 <GameCore::AI::DiploActions::GetThreatValue(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions, GameCore::AI::DiploActions::ActionScaling, bool)@plt>
    0x208a24a: mov    rdi,rbx
    0x208a24d: mov    rsi,r12
    0x208a250: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x208a255: mov    r8d,DWORD PTR [r13+0x0]
    0x208a259: mov    DWORD PTR [rsp],0x1
    0x208a260: lea    r12,[rsp+0x10]
    0x208a265: xor    r9d,r9d
    0x208a268: mov    rdi,r12
    0x208a26b: mov    rdx,r15
    0x208a26e: mov    rcx,r14
    0x208a271: call   1f866a0 <GameCore::AI::DiploActions::GetTrustValue(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions, GameCore::AI::DiploActions::ActionScaling, bool)@plt>
    0x208a276: mov    rdi,rbx
    0x208a279: mov    rsi,r12
    0x208a27c: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x208a281: mov    rax,rbx
    0x208a284: add    rsp,0x20
    0x208a288: pop    rbx
    0x208a289: pop    r12
    0x208a28b: pop    r13
    0x208a28d: pop    r14
    0x208a28f: pop    r15
    0x208a291: ret
    */
    xp2::unimplemented(0x208a200);
}

// XP2 pending 0x208a2a0
GameCore::FixedPoint OpenBordersEvaluator::Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    /* XP2 assembly
    0x208a2a0: push   rbp
    0x208a2a1: push   r15
    0x208a2a3: push   r14
    0x208a2a5: push   r13
    0x208a2a7: push   r12
    0x208a2a9: push   rbx
    0x208a2aa: sub    rsp,0x68
    0x208a2ae: mov    rbp,rcx
    0x208a2b1: mov    r12,rdx
    0x208a2b4: mov    r13,rsi
    0x208a2b7: mov    r15,rdi
    0x208a2ba: mov    rbx,QWORD PTR [rip+0x1a92acf]        # 3b1cd90 <GameCore::AI::INDEX_DIPLOACTION_OPEN_BORDERS-0xe3c14>
    0x208a2c1: mov    r8d,DWORD PTR [rbx]
    0x208a2c4: lea    r14,[rsp+0x10]
    0x208a2c9: mov    rdi,r14
    0x208a2cc: call   1f69890 <GameCore::AI::DiploActions::GetActionWorth(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions)@plt>
    0x208a2d1: mov    r8d,DWORD PTR [rbx]
    0x208a2d4: mov    DWORD PTR [rsp],0x0
    0x208a2db: lea    rbx,[rsp+0x18]
    0x208a2e0: mov    r9d,0x1
    0x208a2e6: mov    rdi,rbx
    0x208a2e9: mov    rdx,r12
    0x208a2ec: mov    rcx,rbp
    0x208a2ef: call   1f46f80 <GameCore::AI::DiploActions::GetThreatValue(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions, GameCore::AI::DiploActions::ActionScaling, bool)@plt>
    0x208a2f4: mov    rdi,r14
    0x208a2f7: mov    rsi,rbx
    0x208a2fa: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x208a2ff: mov    rax,QWORD PTR [rip+0x1a933c2]        # 3b1d6c8 <GameCore::AI::ms_bForceOpenBordersWithHuman-0xe32ab>
    0x208a306: cmp    BYTE PTR [rax],0x0
    0x208a309: je     208a373
    0x208a30b: mov    rdi,r13
    0x208a30e: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x208a313: test   al,al
    0x208a315: jne    208a373
    0x208a317: mov    rdi,r12
    0x208a31a: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x208a31f: test   al,al
    0x208a321: je     208a373
    0x208a323: lea    rbp,[rsp+0x28]
    0x208a328: mov    esi,0x14
    0x208a32d: mov    rdi,rbp
    0x208a330: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208a335: lea    rsi,[rsp+0x10]
    0x208a33a: mov    rdi,rbx
    0x208a33d: mov    rdx,rbp
    0x208a340: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x208a345: lea    rbp,[rsp+0x60]
    0x208a34a: mov    esi,0x14
    0x208a34f: mov    rdi,rbp
    0x208a352: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208a357: mov    rdi,rbx
    0x208a35a: mov    rsi,rbp
    0x208a35d: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x208a362: test   al,al
    0x208a364: cmovne rbx,rbp
    0x208a368: mov    rdi,r15
    0x208a36b: mov    rsi,rbx
    0x208a36e: jmp    208a551
    0x208a373: mov    QWORD PTR [rsp+0x38],rbp
    0x208a378: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x208a37d: mov    QWORD PTR [rsp+0x40],rax
    0x208a382: mov    rdi,r13
    0x208a385: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x208a38a: mov    rdi,rax
    0x208a38d: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x208a392: mov    rdi,rax
    0x208a395: call   1e99320 <GameCore::AI::CivKnowledge::GetKnownCities() const@plt>
    0x208a39a: mov    r14,rax
    0x208a39d: mov    rdi,r14
    0x208a3a0: call   1f70f00 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x208a3a5: mov    rbx,rax
    0x208a3a8: mov    rdi,r14
    0x208a3ab: call   1e71510 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x208a3b0: mov    r14,rax
    0x208a3b3: cmp    rbx,r14
    0x208a3b6: je     208a50a
    0x208a3bc: mov    QWORD PTR [rsp+0x50],r13
    0x208a3c1: mov    QWORD PTR [rsp+0x30],r15
    0x208a3c6: mov    r13d,0xffffffff
    0x208a3cc: lea    r15,[rsp+0x18]
    0x208a3d1: lea    rbp,[rsp+0x28]
    0x208a3d6: mov    QWORD PTR [rsp+0x20],r12
    0x208a3db: mov    QWORD PTR [rsp+0x48],r14
    0x208a3e0: mov    r12,rbp
    0x208a3e3: mov    rdi,rbx
    0x208a3e6: call   1ecc860 <GameCore::AI::CityKnowledge::GetOwner() const@plt>
    0x208a3eb: mov    ebp,eax
    0x208a3ed: mov    rdi,QWORD PTR [rsp+0x20]
    0x208a3f2: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208a3f7: cmp    ebp,eax
    0x208a3f9: jne    208a4c0
    0x208a3ff: mov    QWORD PTR [rsp+0x58],rbx
    0x208a404: mov    rdi,rbx
    0x208a407: call   1edc700 <GameCore::AI::CityKnowledge::GetLocation() const@plt>
    0x208a40c: mov    r14,rax
    0x208a40f: mov    rdi,QWORD PTR [rsp+0x50]
    0x208a414: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x208a419: mov    rbp,rax
    0x208a41c: mov    rdi,rbp
    0x208a41f: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x208a424: mov    QWORD PTR [rsp+0x18],rax
    0x208a429: mov    rdi,rbp
    0x208a42c: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x208a431: mov    QWORD PTR [rsp+0x28],rax
    0x208a436: mov    rdi,r15
    0x208a439: mov    rbp,r12
    0x208a43c: mov    rsi,rbp
    0x208a43f: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x208a444: test   al,al
    0x208a446: je     208a4ab
    0x208a448: mov    rbx,QWORD PTR [rsp+0x40]
    0x208a44d: nop    DWORD PTR [rax]
    0x208a450: mov    rdi,r15
    0x208a453: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x208a458: mov    r12,rax
    0x208a45b: test   r13d,r13d
    0x208a45e: js     208a47b
    0x208a460: mov    rdi,r12
    0x208a463: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x208a468: mov    rdi,rbx
    0x208a46b: mov    rsi,r14
    0x208a46e: mov    rdx,rax
    0x208a471: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x208a476: cmp    eax,r13d
    0x208a479: jge    208a494
    0x208a47b: mov    rdi,r12
    0x208a47e: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x208a483: mov    rdi,rbx
    0x208a486: mov    rsi,r14
    0x208a489: mov    rdx,rax
    0x208a48c: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x208a491: mov    r13d,eax
    0x208a494: mov    rdi,r15
    0x208a497: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x208a49c: mov    rdi,r15
    0x208a49f: mov    rsi,rbp
    0x208a4a2: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x208a4a7: test   al,al
    0x208a4a9: jne    208a450
    0x208a4ab: mov    rbx,QWORD PTR [rsp+0x58]
    0x208a4b0: mov    r14,QWORD PTR [rsp+0x48]
    0x208a4b5: jmp    208a4c3
    0x208a4b7: nop    WORD PTR [rax+rax*1+0x0]
    0x208a4c0: mov    rbp,r12
    0x208a4c3: add    rbx,0xe0
    0x208a4ca: cmp    rbx,r14
    0x208a4cd: jne    208a3e0
    0x208a4d3: lea    eax,[r13-0x1]
    0x208a4d7: cmp    eax,0x27
    0x208a4da: mov    r15,QWORD PTR [rsp+0x30]
    0x208a4df: mov    r12,QWORD PTR [rsp+0x20]
    0x208a4e4: jae    208a50a
    0x208a4e6: mov    esi,0x28
    0x208a4eb: sub    esi,r13d
    0x208a4ee: sar    esi,1
    0x208a4f0: lea    rbx,[rsp+0x18]
    0x208a4f5: mov    rdi,rbx
    0x208a4f8: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208a4fd: lea    rdi,[rsp+0x10]
    0x208a502: mov    rsi,rbx
    0x208a505: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x208a50a: mov    rbp,QWORD PTR [rsp+0x38]
    0x208a50f: mov    rax,QWORD PTR [rbp+0x0]
    0x208a513: mov    rbx,QWORD PTR [rax+0x38]
    0x208a517: mov    rdi,r12
    0x208a51a: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208a51f: mov    rdi,rbp
    0x208a522: mov    esi,eax
    0x208a524: call   rbx
    0x208a526: test   al,al
    0x208a528: je     208a549
    0x208a52a: lea    rbx,[rsp+0x18]
    0x208a52f: mov    esi,0xa
    0x208a534: mov    rdi,rbx
    0x208a537: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208a53c: lea    rdi,[rsp+0x10]
    0x208a541: mov    rsi,rbx
    0x208a544: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x208a549: lea    rsi,[rsp+0x10]
    0x208a54e: mov    rdi,r15
    0x208a551: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x208a556: mov    rax,r15
    0x208a559: add    rsp,0x68
    0x208a55d: pop    rbx
    0x208a55e: pop    r12
    0x208a560: pop    r13
    0x208a562: pop    r14
    0x208a564: pop    r15
    0x208a566: pop    rbp
    0x208a567: ret
    */
    xp2::unimplemented(0x208a2a0);
}

// XP2 pending 0x208a570
bool OpenBordersEvaluator::IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool) {
    /* XP2 assembly
    0x208a570: xor    eax,eax
    0x208a572: ret
    */
    xp2::unimplemented(0x208a570);
}

// XP2 pending 0x208a580
void OpenBordersEvaluator::TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    /* XP2 assembly
    0x208a580: ret
    */
    xp2::unimplemented(0x208a580);
}

// XP2 pending 0x20922b0
void OpenBordersEvaluator::PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &) {
    /* XP2 assembly
    0x20922b0: ret
    */
    xp2::unimplemented(0x20922b0);
}

// XP2 pending 0x20922c0
GameCore::FixedPoint OpenBordersEvaluator::EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, unsigned int & secondData, GameCore::AI::DealDirection direction) {
    /* XP2 assembly
    0x20922c0: push   rbx
    0x20922c1: mov    rbx,rdi
    0x20922c4: xor    esi,esi
    0x20922c6: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20922cb: mov    rax,rbx
    0x20922ce: pop    rbx
    0x20922cf: ret
    */
    xp2::unimplemented(0x20922c0);
}

} // namespace xp2::GameCore::AI
