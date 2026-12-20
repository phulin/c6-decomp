#include "GameCore/AI/KeepPromiseDontDigArtifactsEvaluator.hpp"

#include "GameCore/AI/DiploActions/Functions.hpp"
#include "GameCore/AI/GlobalAi.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x208c0f0
GameCore::FixedPoint KeepPromiseDontDigArtifactsEvaluator::Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    const auto action = GlobalAi::Get().indices.diplomacy.DIPLOACTION_KEEP_PROMISE_DONT_DIG_ARTIFACTS;
    auto cost = DiploActions::GetActionCost(owner, other, diplo, action);
    cost -= DiploActions::GetThreatValue(owner, other, diplo, action, DiploActions::ActionScaling::MINOR, false);
    cost -= DiploActions::GetTrustValue(owner, other, diplo, action, DiploActions::ActionScaling::MAJOR, true);
    return cost;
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

// Linux XP2 RVA 0x2093560
GameCore::FixedPoint KeepPromiseDontDigArtifactsEvaluator::Desirability(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *) {
    return FixedPoint{0};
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

} // namespace GameCore::AI
