#include "GameCore/AI/KeepPromiseDontConvertEvaluator.hpp"

#include "GameCore/AI/DiploActions/Functions.hpp"
#include "GameCore/AI/GlobalAi.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x208bff0
GameCore::FixedPoint KeepPromiseDontConvertEvaluator::Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    const auto action = GlobalAi::Get().indices.diplomacy.DIPLOACTION_KEEP_PROMISE_DONT_CONVERT;
    auto cost = DiploActions::GetActionCost(owner, other, diplo, action);
    cost -= DiploActions::GetThreatValue(owner, other, diplo, action, DiploActions::ActionScaling::MINOR, false);
    cost -= DiploActions::GetTrustValue(owner, other, diplo, action, DiploActions::ActionScaling::MAJOR, true);
    return cost;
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

// Linux XP2 RVA 0x2093530
GameCore::FixedPoint KeepPromiseDontConvertEvaluator::Desirability(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *) {
    return FixedPoint{0};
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

} // namespace GameCore::AI
