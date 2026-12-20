#include "GameCore/AI/KeepPromiseDontSettleTooNearEvaluator.hpp"

#include "GameCore/AI/DiploActions/Functions.hpp"
#include "GameCore/AI/GlobalAi.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x208c1f0
GameCore::FixedPoint KeepPromiseDontSettleTooNearEvaluator::Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    const auto action = GlobalAi::Get().indices.diplomacy.DIPLOACTION_KEEP_PROMISE_DONT_SETTLE_TOO_NEAR;
    auto cost = DiploActions::GetActionCost(owner, other, diplo, action);
    cost -= DiploActions::GetThreatValue(owner, other, diplo, action, DiploActions::ActionScaling::MINOR, false);
    cost -= DiploActions::GetTrustValue(owner, other, diplo, action, DiploActions::ActionScaling::MAJOR, true);
    return cost;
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

// Linux XP2 RVA 0x2093590
GameCore::FixedPoint KeepPromiseDontSettleTooNearEvaluator::Desirability(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *) {
    return FixedPoint{0};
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

} // namespace GameCore::AI
