#include "xp2/GameCore/AI/KeepPromiseDontConvertEvaluator.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x208bff0
GameCore::FixedPoint KeepPromiseDontConvertEvaluator::Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    /* XP2 assembly
    0x208bff0: push   r15
    0x208bff2: push   r14
    0x208bff4: push   r13
    0x208bff6: push   r12
    0x208bff8: push   rbx
    0x208bff9: sub    rsp,0x20
    0x208bffd: mov    r14,rcx
    0x208c000: mov    r15,rdx
    0x208c003: mov    rbx,rdi
    0x208c006: mov    r13,QWORD PTR [rip+0x1a8013b]        # 3b0c148 <GameCore::AI::INDEX_DIPLOACTION_KEEP_PROMISE_DONT_CONVERT-0xf48cc>
    0x208c00d: mov    r8d,DWORD PTR [r13+0x0]
    0x208c011: call   1ec45b0 <GameCore::AI::DiploActions::GetActionCost(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions)@plt>
    0x208c016: mov    r8d,DWORD PTR [r13+0x0]
    0x208c01a: mov    DWORD PTR [rsp],0x0
    0x208c021: lea    r12,[rsp+0x18]
    0x208c026: xor    r9d,r9d
    0x208c029: mov    rdi,r12
    0x208c02c: mov    rdx,r15
    0x208c02f: mov    rcx,r14
    0x208c032: call   1f46f80 <GameCore::AI::DiploActions::GetThreatValue(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions, GameCore::AI::DiploActions::ActionScaling, bool)@plt>
    0x208c037: mov    rdi,rbx
    0x208c03a: mov    rsi,r12
    0x208c03d: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x208c042: mov    r8d,DWORD PTR [r13+0x0]
    0x208c046: mov    DWORD PTR [rsp],0x1
    0x208c04d: lea    r12,[rsp+0x10]
    0x208c052: mov    r9d,0x2
    0x208c058: mov    rdi,r12
    0x208c05b: mov    rdx,r15
    0x208c05e: mov    rcx,r14
    0x208c061: call   1f866a0 <GameCore::AI::DiploActions::GetTrustValue(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions, GameCore::AI::DiploActions::ActionScaling, bool)@plt>
    0x208c066: mov    rdi,rbx
    0x208c069: mov    rsi,r12
    0x208c06c: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x208c071: mov    rax,rbx
    0x208c074: add    rsp,0x20
    0x208c078: pop    rbx
    0x208c079: pop    r12
    0x208c07b: pop    r13
    0x208c07d: pop    r14
    0x208c07f: pop    r15
    0x208c081: ret
    */
    xp2::unimplemented(0x208bff0);
}

// XP2 pending 0x208c090
bool KeepPromiseDontConvertEvaluator::IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool) {
    /* XP2 assembly
    0x208c090: push   r14
    0x208c092: push   rbx
    0x208c093: push   rax
    0x208c094: mov    rbx,rdi
    0x208c097: mov    DWORD PTR [rsp+0x4],0xffffffff
    0x208c09f: mov    rdi,rsi
    0x208c0a2: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x208c0a7: mov    r14,rax
    0x208c0aa: mov    rdi,rbx
    0x208c0ad: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208c0b2: lea    rcx,[rsp+0x4]
    0x208c0b7: mov    edx,0xef5ea8c1
    0x208c0bc: xor    r8d,r8d
    0x208c0bf: xor    r9d,r9d
    0x208c0c2: mov    rdi,r14
    0x208c0c5: mov    esi,eax
    0x208c0c7: call   1eef7c0 <GameCore::Player::Diplomacy::IsPromiseMade(GameCore::PlayerTypes, GameCore::PromiseTypes, int*, bool*, bool*) const@plt>
    0x208c0cc: xor    al,0x1
    0x208c0ce: add    rsp,0x8
    0x208c0d2: pop    rbx
    0x208c0d3: pop    r14
    0x208c0d5: ret
    */
    xp2::unimplemented(0x208c090);
}

// XP2 pending 0x208c0e0
void KeepPromiseDontConvertEvaluator::TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    /* XP2 assembly
    0x208c0e0: ret
    */
    xp2::unimplemented(0x208c0e0);
}

// XP2 pending 0x2093530
GameCore::FixedPoint KeepPromiseDontConvertEvaluator::Desirability(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *) {
    /* XP2 assembly
    0x2093530: push   rbx
    0x2093531: mov    rbx,rdi
    0x2093534: xor    esi,esi
    0x2093536: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x209353b: mov    rax,rbx
    0x209353e: pop    rbx
    0x209353f: ret
    */
    xp2::unimplemented(0x2093530);
}

// XP2 pending 0x2093540
void KeepPromiseDontConvertEvaluator::PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &) {
    /* XP2 assembly
    0x2093540: ret
    */
    xp2::unimplemented(0x2093540);
}

// XP2 pending 0x2093550
GameCore::FixedPoint KeepPromiseDontConvertEvaluator::EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, unsigned int & secondData, GameCore::AI::DealDirection direction) {
    /* XP2 assembly
    0x2093550: push   rbx
    0x2093551: mov    rbx,rdi
    0x2093554: xor    esi,esi
    0x2093556: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x209355b: mov    rax,rbx
    0x209355e: pop    rbx
    0x209355f: ret
    */
    xp2::unimplemented(0x2093550);
}

} // namespace xp2::GameCore::AI
