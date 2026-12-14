#include "xp2/GameCore/AI/KeepPromiseDontSettleTooNearEvaluator.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x208c1f0
GameCore::FixedPoint KeepPromiseDontSettleTooNearEvaluator::Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    /* XP2 assembly
    0x208c1f0: push   r15
    0x208c1f2: push   r14
    0x208c1f4: push   r13
    0x208c1f6: push   r12
    0x208c1f8: push   rbx
    0x208c1f9: sub    rsp,0x20
    0x208c1fd: mov    r14,rcx
    0x208c200: mov    r15,rdx
    0x208c203: mov    rbx,rdi
    0x208c206: mov    r13,QWORD PTR [rip+0x1a8b23b]        # 3b17448 <GameCore::AI::INDEX_DIPLOACTION_KEEP_PROMISE_DONT_SETTLE_TOO_NEAR-0xe95d4>
    0x208c20d: mov    r8d,DWORD PTR [r13+0x0]
    0x208c211: call   1ec45b0 <GameCore::AI::DiploActions::GetActionCost(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions)@plt>
    0x208c216: mov    r8d,DWORD PTR [r13+0x0]
    0x208c21a: mov    DWORD PTR [rsp],0x0
    0x208c221: lea    r12,[rsp+0x18]
    0x208c226: xor    r9d,r9d
    0x208c229: mov    rdi,r12
    0x208c22c: mov    rdx,r15
    0x208c22f: mov    rcx,r14
    0x208c232: call   1f46f80 <GameCore::AI::DiploActions::GetThreatValue(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions, GameCore::AI::DiploActions::ActionScaling, bool)@plt>
    0x208c237: mov    rdi,rbx
    0x208c23a: mov    rsi,r12
    0x208c23d: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x208c242: mov    r8d,DWORD PTR [r13+0x0]
    0x208c246: mov    DWORD PTR [rsp],0x1
    0x208c24d: lea    r12,[rsp+0x10]
    0x208c252: mov    r9d,0x2
    0x208c258: mov    rdi,r12
    0x208c25b: mov    rdx,r15
    0x208c25e: mov    rcx,r14
    0x208c261: call   1f866a0 <GameCore::AI::DiploActions::GetTrustValue(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions, GameCore::AI::DiploActions::ActionScaling, bool)@plt>
    0x208c266: mov    rdi,rbx
    0x208c269: mov    rsi,r12
    0x208c26c: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x208c271: mov    rax,rbx
    0x208c274: add    rsp,0x20
    0x208c278: pop    rbx
    0x208c279: pop    r12
    0x208c27b: pop    r13
    0x208c27d: pop    r14
    0x208c27f: pop    r15
    0x208c281: ret
    */
    xp2::unimplemented(0x208c1f0);
}

// XP2 pending 0x208c290
bool KeepPromiseDontSettleTooNearEvaluator::IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool) {
    /* XP2 assembly
    0x208c290: push   r14
    0x208c292: push   rbx
    0x208c293: push   rax
    0x208c294: mov    rbx,rdi
    0x208c297: mov    DWORD PTR [rsp+0x4],0xffffffff
    0x208c29f: mov    rdi,rsi
    0x208c2a2: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x208c2a7: mov    r14,rax
    0x208c2aa: mov    rdi,rbx
    0x208c2ad: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208c2b2: lea    rcx,[rsp+0x4]
    0x208c2b7: mov    edx,0xfadf5055
    0x208c2bc: xor    r8d,r8d
    0x208c2bf: xor    r9d,r9d
    0x208c2c2: mov    rdi,r14
    0x208c2c5: mov    esi,eax
    0x208c2c7: call   1eef7c0 <GameCore::Player::Diplomacy::IsPromiseMade(GameCore::PlayerTypes, GameCore::PromiseTypes, int*, bool*, bool*) const@plt>
    0x208c2cc: xor    al,0x1
    0x208c2ce: add    rsp,0x8
    0x208c2d2: pop    rbx
    0x208c2d3: pop    r14
    0x208c2d5: ret
    */
    xp2::unimplemented(0x208c290);
}

// XP2 pending 0x208c2e0
void KeepPromiseDontSettleTooNearEvaluator::TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    /* XP2 assembly
    0x208c2e0: ret
    */
    xp2::unimplemented(0x208c2e0);
}

// XP2 pending 0x2093590
GameCore::FixedPoint KeepPromiseDontSettleTooNearEvaluator::Desirability(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *) {
    /* XP2 assembly
    0x2093590: push   rbx
    0x2093591: mov    rbx,rdi
    0x2093594: xor    esi,esi
    0x2093596: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x209359b: mov    rax,rbx
    0x209359e: pop    rbx
    0x209359f: ret
    */
    xp2::unimplemented(0x2093590);
}

// XP2 pending 0x20935a0
void KeepPromiseDontSettleTooNearEvaluator::PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &) {
    /* XP2 assembly
    0x20935a0: ret
    */
    xp2::unimplemented(0x20935a0);
}

// XP2 pending 0x20935b0
GameCore::FixedPoint KeepPromiseDontSettleTooNearEvaluator::EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, unsigned int & secondData, GameCore::AI::DealDirection direction) {
    /* XP2 assembly
    0x20935b0: push   rbx
    0x20935b1: mov    rbx,rdi
    0x20935b4: xor    esi,esi
    0x20935b6: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20935bb: mov    rax,rbx
    0x20935be: pop    rbx
    0x20935bf: ret
    */
    xp2::unimplemented(0x20935b0);
}

} // namespace xp2::GameCore::AI
