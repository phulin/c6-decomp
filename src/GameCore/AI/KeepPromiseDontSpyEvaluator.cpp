#include "GameCore/AI/KeepPromiseDontSpyEvaluator.hpp"

#include "GameCore/AI/DiploActions/Functions.hpp"
#include "GameCore/AI/GlobalAi.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x208bef0
GameCore::FixedPoint KeepPromiseDontSpyEvaluator::Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    const auto action = GlobalAi::Get().indices.diplomacy.DIPLOACTION_KEEP_PROMISE_DONT_SPY;
    auto cost = DiploActions::GetActionCost(owner, other, diplo, action);
    cost -= DiploActions::GetThreatValue(owner, other, diplo, action, DiploActions::ActionScaling::MINOR, false);
    cost -= DiploActions::GetTrustValue(owner, other, diplo, action, DiploActions::ActionScaling::MAJOR, true);
    return cost;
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

// Linux XP2 RVA 0x2093500
GameCore::FixedPoint KeepPromiseDontSpyEvaluator::Desirability(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *) {
    return FixedPoint{0};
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

} // namespace GameCore::AI
