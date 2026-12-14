#include "xp2/GameCore/AI/KeepPromiseDontSpyEvaluator.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x208bef0
GameCore::FixedPoint KeepPromiseDontSpyEvaluator::Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    /* XP2 assembly
    0x208bef0: push   r15
    0x208bef2: push   r14
    0x208bef4: push   r13
    0x208bef6: push   r12
    0x208bef8: push   rbx
    0x208bef9: sub    rsp,0x20
    0x208befd: mov    r14,rcx
    0x208bf00: mov    r15,rdx
    0x208bf03: mov    rbx,rdi
    0x208bf06: mov    r13,QWORD PTR [rip+0x1a80893]        # 3b0c7a0 <GameCore::AI::INDEX_DIPLOACTION_KEEP_PROMISE_DONT_SPY-0xf4270>
    0x208bf0d: mov    r8d,DWORD PTR [r13+0x0]
    0x208bf11: call   1ec45b0 <GameCore::AI::DiploActions::GetActionCost(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions)@plt>
    0x208bf16: mov    r8d,DWORD PTR [r13+0x0]
    0x208bf1a: mov    DWORD PTR [rsp],0x0
    0x208bf21: lea    r12,[rsp+0x18]
    0x208bf26: xor    r9d,r9d
    0x208bf29: mov    rdi,r12
    0x208bf2c: mov    rdx,r15
    0x208bf2f: mov    rcx,r14
    0x208bf32: call   1f46f80 <GameCore::AI::DiploActions::GetThreatValue(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions, GameCore::AI::DiploActions::ActionScaling, bool)@plt>
    0x208bf37: mov    rdi,rbx
    0x208bf3a: mov    rsi,r12
    0x208bf3d: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x208bf42: mov    r8d,DWORD PTR [r13+0x0]
    0x208bf46: mov    DWORD PTR [rsp],0x1
    0x208bf4d: lea    r12,[rsp+0x10]
    0x208bf52: mov    r9d,0x2
    0x208bf58: mov    rdi,r12
    0x208bf5b: mov    rdx,r15
    0x208bf5e: mov    rcx,r14
    0x208bf61: call   1f866a0 <GameCore::AI::DiploActions::GetTrustValue(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions, GameCore::AI::DiploActions::ActionScaling, bool)@plt>
    0x208bf66: mov    rdi,rbx
    0x208bf69: mov    rsi,r12
    0x208bf6c: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x208bf71: mov    rax,rbx
    0x208bf74: add    rsp,0x20
    0x208bf78: pop    rbx
    0x208bf79: pop    r12
    0x208bf7b: pop    r13
    0x208bf7d: pop    r14
    0x208bf7f: pop    r15
    0x208bf81: ret
    */
    xp2::unimplemented(0x208bef0);
}

// XP2 pending 0x208bf90
bool KeepPromiseDontSpyEvaluator::IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool) {
    /* XP2 assembly
    0x208bf90: push   r14
    0x208bf92: push   rbx
    0x208bf93: push   rax
    0x208bf94: mov    rbx,rdi
    0x208bf97: mov    DWORD PTR [rsp+0x4],0xffffffff
    0x208bf9f: mov    rdi,rsi
    0x208bfa2: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x208bfa7: mov    r14,rax
    0x208bfaa: mov    rdi,rbx
    0x208bfad: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208bfb2: lea    rcx,[rsp+0x4]
    0x208bfb7: mov    edx,0xc298a89c
    0x208bfbc: xor    r8d,r8d
    0x208bfbf: xor    r9d,r9d
    0x208bfc2: mov    rdi,r14
    0x208bfc5: mov    esi,eax
    0x208bfc7: call   1eef7c0 <GameCore::Player::Diplomacy::IsPromiseMade(GameCore::PlayerTypes, GameCore::PromiseTypes, int*, bool*, bool*) const@plt>
    0x208bfcc: add    rsp,0x8
    0x208bfd0: pop    rbx
    0x208bfd1: pop    r14
    0x208bfd3: ret
    */
    xp2::unimplemented(0x208bf90);
}

// XP2 pending 0x208bfe0
void KeepPromiseDontSpyEvaluator::TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    /* XP2 assembly
    0x208bfe0: ret
    */
    xp2::unimplemented(0x208bfe0);
}

// XP2 pending 0x2093500
GameCore::FixedPoint KeepPromiseDontSpyEvaluator::Desirability(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *) {
    /* XP2 assembly
    0x2093500: push   rbx
    0x2093501: mov    rbx,rdi
    0x2093504: xor    esi,esi
    0x2093506: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x209350b: mov    rax,rbx
    0x209350e: pop    rbx
    0x209350f: ret
    */
    xp2::unimplemented(0x2093500);
}

// XP2 pending 0x2093510
void KeepPromiseDontSpyEvaluator::PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &) {
    /* XP2 assembly
    0x2093510: ret
    */
    xp2::unimplemented(0x2093510);
}

// XP2 pending 0x2093520
GameCore::FixedPoint KeepPromiseDontSpyEvaluator::EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, unsigned int & secondData, GameCore::AI::DealDirection direction) {
    /* XP2 assembly
    0x2093520: push   rbx
    0x2093521: mov    rbx,rdi
    0x2093524: xor    esi,esi
    0x2093526: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x209352b: mov    rax,rbx
    0x209352e: pop    rbx
    0x209352f: ret
    */
    xp2::unimplemented(0x2093520);
}

} // namespace xp2::GameCore::AI
