#include "xp2/GameCore/AI/KeepPromiseDontDigArtifactsEvaluator.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x208c0f0
GameCore::FixedPoint KeepPromiseDontDigArtifactsEvaluator::Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    /* XP2 assembly
    0x208c0f0: push   r15
    0x208c0f2: push   r14
    0x208c0f4: push   r13
    0x208c0f6: push   r12
    0x208c0f8: push   rbx
    0x208c0f9: sub    rsp,0x20
    0x208c0fd: mov    r14,rcx
    0x208c100: mov    r15,rdx
    0x208c103: mov    rbx,rdi
    0x208c106: mov    r13,QWORD PTR [rip+0x1a79ddb]        # 3b05ee8 <GameCore::AI::INDEX_DIPLOACTION_KEEP_PROMISE_DONT_DIG_ARTIFACTS-0xfab30>
    0x208c10d: mov    r8d,DWORD PTR [r13+0x0]
    0x208c111: call   1ec45b0 <GameCore::AI::DiploActions::GetActionCost(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions)@plt>
    0x208c116: mov    r8d,DWORD PTR [r13+0x0]
    0x208c11a: mov    DWORD PTR [rsp],0x0
    0x208c121: lea    r12,[rsp+0x18]
    0x208c126: xor    r9d,r9d
    0x208c129: mov    rdi,r12
    0x208c12c: mov    rdx,r15
    0x208c12f: mov    rcx,r14
    0x208c132: call   1f46f80 <GameCore::AI::DiploActions::GetThreatValue(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions, GameCore::AI::DiploActions::ActionScaling, bool)@plt>
    0x208c137: mov    rdi,rbx
    0x208c13a: mov    rsi,r12
    0x208c13d: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x208c142: mov    r8d,DWORD PTR [r13+0x0]
    0x208c146: mov    DWORD PTR [rsp],0x1
    0x208c14d: lea    r12,[rsp+0x10]
    0x208c152: mov    r9d,0x2
    0x208c158: mov    rdi,r12
    0x208c15b: mov    rdx,r15
    0x208c15e: mov    rcx,r14
    0x208c161: call   1f866a0 <GameCore::AI::DiploActions::GetTrustValue(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions, GameCore::AI::DiploActions::ActionScaling, bool)@plt>
    0x208c166: mov    rdi,rbx
    0x208c169: mov    rsi,r12
    0x208c16c: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x208c171: mov    rax,rbx
    0x208c174: add    rsp,0x20
    0x208c178: pop    rbx
    0x208c179: pop    r12
    0x208c17b: pop    r13
    0x208c17d: pop    r14
    0x208c17f: pop    r15
    0x208c181: ret
    */
    xp2::unimplemented(0x208c0f0);
}

// XP2 pending 0x208c190
bool KeepPromiseDontDigArtifactsEvaluator::IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool) {
    /* XP2 assembly
    0x208c190: push   r14
    0x208c192: push   rbx
    0x208c193: push   rax
    0x208c194: mov    rbx,rdi
    0x208c197: mov    DWORD PTR [rsp+0x4],0xffffffff
    0x208c19f: mov    rdi,rsi
    0x208c1a2: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x208c1a7: mov    r14,rax
    0x208c1aa: mov    rdi,rbx
    0x208c1ad: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208c1b2: lea    rcx,[rsp+0x4]
    0x208c1b7: mov    edx,0x1347b09f
    0x208c1bc: xor    r8d,r8d
    0x208c1bf: xor    r9d,r9d
    0x208c1c2: mov    rdi,r14
    0x208c1c5: mov    esi,eax
    0x208c1c7: call   1eef7c0 <GameCore::Player::Diplomacy::IsPromiseMade(GameCore::PlayerTypes, GameCore::PromiseTypes, int*, bool*, bool*) const@plt>
    0x208c1cc: xor    al,0x1
    0x208c1ce: add    rsp,0x8
    0x208c1d2: pop    rbx
    0x208c1d3: pop    r14
    0x208c1d5: ret
    */
    xp2::unimplemented(0x208c190);
}

// XP2 pending 0x208c1e0
void KeepPromiseDontDigArtifactsEvaluator::TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    /* XP2 assembly
    0x208c1e0: ret
    */
    xp2::unimplemented(0x208c1e0);
}

// XP2 pending 0x2093560
GameCore::FixedPoint KeepPromiseDontDigArtifactsEvaluator::Desirability(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *) {
    /* XP2 assembly
    0x2093560: push   rbx
    0x2093561: mov    rbx,rdi
    0x2093564: xor    esi,esi
    0x2093566: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x209356b: mov    rax,rbx
    0x209356e: pop    rbx
    0x209356f: ret
    */
    xp2::unimplemented(0x2093560);
}

// XP2 pending 0x2093570
void KeepPromiseDontDigArtifactsEvaluator::PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &) {
    /* XP2 assembly
    0x2093570: ret
    */
    xp2::unimplemented(0x2093570);
}

// XP2 pending 0x2093580
GameCore::FixedPoint KeepPromiseDontDigArtifactsEvaluator::EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, unsigned int & secondData, GameCore::AI::DealDirection direction) {
    /* XP2 assembly
    0x2093580: push   rbx
    0x2093581: mov    rbx,rdi
    0x2093584: xor    esi,esi
    0x2093586: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x209358b: mov    rax,rbx
    0x209358e: pop    rbx
    0x209358f: ret
    */
    xp2::unimplemented(0x2093580);
}

} // namespace xp2::GameCore::AI
