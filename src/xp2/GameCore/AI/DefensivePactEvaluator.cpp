#include "xp2/GameCore/AI/DefensivePactEvaluator.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x2087d30
GameCore::FixedPoint DefensivePactEvaluator::Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    /* XP2 assembly
    0x2087d30: push   r15
    0x2087d32: push   r14
    0x2087d34: push   r13
    0x2087d36: push   r12
    0x2087d38: push   rbx
    0x2087d39: sub    rsp,0x20
    0x2087d3d: mov    r14,rcx
    0x2087d40: mov    r15,rdx
    0x2087d43: mov    rbx,rdi
    0x2087d46: mov    r13,QWORD PTR [rip+0x1a84873]        # 3b0c5c0 <GameCore::AI::INDEX_DIPLOACTION_DEFENSIVE_PACT-0xf43bc>
    0x2087d4d: mov    r8d,DWORD PTR [r13+0x0]
    0x2087d51: call   1ec45b0 <GameCore::AI::DiploActions::GetActionCost(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions)@plt>
    0x2087d56: mov    r8d,DWORD PTR [r13+0x0]
    0x2087d5a: mov    DWORD PTR [rsp],0x0
    0x2087d61: lea    r12,[rsp+0x18]
    0x2087d66: mov    r9d,0x2
    0x2087d6c: mov    rdi,r12
    0x2087d6f: mov    rdx,r15
    0x2087d72: mov    rcx,r14
    0x2087d75: call   1f46f80 <GameCore::AI::DiploActions::GetThreatValue(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions, GameCore::AI::DiploActions::ActionScaling, bool)@plt>
    0x2087d7a: mov    rdi,rbx
    0x2087d7d: mov    rsi,r12
    0x2087d80: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x2087d85: mov    r8d,DWORD PTR [r13+0x0]
    0x2087d89: mov    DWORD PTR [rsp],0x1
    0x2087d90: lea    r12,[rsp+0x10]
    0x2087d95: xor    r9d,r9d
    0x2087d98: mov    rdi,r12
    0x2087d9b: mov    rdx,r15
    0x2087d9e: mov    rcx,r14
    0x2087da1: call   1f866a0 <GameCore::AI::DiploActions::GetTrustValue(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions, GameCore::AI::DiploActions::ActionScaling, bool)@plt>
    0x2087da6: mov    rdi,rbx
    0x2087da9: mov    rsi,r12
    0x2087dac: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x2087db1: mov    rax,rbx
    0x2087db4: add    rsp,0x20
    0x2087db8: pop    rbx
    0x2087db9: pop    r12
    0x2087dbb: pop    r13
    0x2087dbd: pop    r14
    0x2087dbf: pop    r15
    0x2087dc1: ret
    */
    xp2::unimplemented(0x2087d30);
}

// XP2 pending 0x2087dd0
GameCore::FixedPoint DefensivePactEvaluator::Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    /* XP2 assembly
    0x2087dd0: push   r15
    0x2087dd2: push   r14
    0x2087dd4: push   r13
    0x2087dd6: push   r12
    0x2087dd8: push   rbx
    0x2087dd9: sub    rsp,0x20
    0x2087ddd: mov    r14,rcx
    0x2087de0: mov    r15,rdx
    0x2087de3: mov    rbx,rdi
    0x2087de6: mov    r13,QWORD PTR [rip+0x1a847d3]        # 3b0c5c0 <GameCore::AI::INDEX_DIPLOACTION_DEFENSIVE_PACT-0xf43bc>
    0x2087ded: mov    r8d,DWORD PTR [r13+0x0]
    0x2087df1: call   1f69890 <GameCore::AI::DiploActions::GetActionWorth(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions)@plt>
    0x2087df6: mov    r8d,DWORD PTR [r13+0x0]
    0x2087dfa: mov    DWORD PTR [rsp],0x0
    0x2087e01: lea    r12,[rsp+0x18]
    0x2087e06: mov    r9d,0x2
    0x2087e0c: mov    rdi,r12
    0x2087e0f: mov    rdx,r15
    0x2087e12: mov    rcx,r14
    0x2087e15: call   1f46f80 <GameCore::AI::DiploActions::GetThreatValue(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions, GameCore::AI::DiploActions::ActionScaling, bool)@plt>
    0x2087e1a: mov    rdi,rbx
    0x2087e1d: mov    rsi,r12
    0x2087e20: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2087e25: mov    r8d,DWORD PTR [r13+0x0]
    0x2087e29: mov    DWORD PTR [rsp],0x1
    0x2087e30: lea    r12,[rsp+0x10]
    0x2087e35: xor    r9d,r9d
    0x2087e38: mov    rdi,r12
    0x2087e3b: mov    rdx,r15
    0x2087e3e: mov    rcx,r14
    0x2087e41: call   1f866a0 <GameCore::AI::DiploActions::GetTrustValue(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions, GameCore::AI::DiploActions::ActionScaling, bool)@plt>
    0x2087e46: mov    rdi,rbx
    0x2087e49: mov    rsi,r12
    0x2087e4c: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2087e51: mov    rax,rbx
    0x2087e54: add    rsp,0x20
    0x2087e58: pop    rbx
    0x2087e59: pop    r12
    0x2087e5b: pop    r13
    0x2087e5d: pop    r14
    0x2087e5f: pop    r15
    0x2087e61: ret
    */
    xp2::unimplemented(0x2087dd0);
}

// XP2 pending 0x2087e70
bool DefensivePactEvaluator::IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool) {
    /* XP2 assembly
    0x2087e70: push   rbp
    0x2087e71: push   r14
    0x2087e73: push   rbx
    0x2087e74: mov    rbx,rsi
    0x2087e77: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2087e7c: mov    r14,rax
    0x2087e7f: mov    rax,QWORD PTR [rip+0x1a8473a]        # 3b0c5c0 <GameCore::AI::INDEX_DIPLOACTION_DEFENSIVE_PACT-0xf43bc>
    0x2087e86: mov    ebp,DWORD PTR [rax]
    0x2087e88: mov    rdi,rbx
    0x2087e8b: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2087e90: mov    ecx,0x0
    0x2087e95: mov    r8d,0x0
    0x2087e9b: mov    r9d,0x0
    0x2087ea1: mov    rdi,r14
    0x2087ea4: mov    esi,ebp
    0x2087ea6: mov    edx,eax
    0x2087ea8: push   0x1
    0x2087eaa: push   0x0
    0x2087eac: call   1f32520 <GameCore::Player::Diplomacy::IsDiplomaticActionValid(GameCore::AI::DiplomaticActions, GameCore::PlayerTypes, bool, bool, bool, Data::TypedVariantMap*, bool) const@plt>
    0x2087eb1: add    rsp,0x10
    0x2087eb5: pop    rbx
    0x2087eb6: pop    r14
    0x2087eb8: pop    rbp
    0x2087eb9: ret
    */
    xp2::unimplemented(0x2087e70);
}

// XP2 pending 0x2087ec0
void DefensivePactEvaluator::TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    /* XP2 assembly
    0x2087ec0: ret
    */
    xp2::unimplemented(0x2087ec0);
}

// XP2 pending 0x20922d0
void DefensivePactEvaluator::PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &) {
    /* XP2 assembly
    0x20922d0: ret
    */
    xp2::unimplemented(0x20922d0);
}

// XP2 pending 0x20922e0
GameCore::FixedPoint DefensivePactEvaluator::EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, unsigned int & secondData, GameCore::AI::DealDirection direction) {
    /* XP2 assembly
    0x20922e0: push   rbx
    0x20922e1: mov    rbx,rdi
    0x20922e4: xor    esi,esi
    0x20922e6: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20922eb: mov    rax,rbx
    0x20922ee: pop    rbx
    0x20922ef: ret
    */
    xp2::unimplemented(0x20922e0);
}

} // namespace xp2::GameCore::AI
