#include "xp2/GameCore/AI/AdjustTradeRouteImmunityEffect.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20cc6f0
xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * AdjustTradeRouteImmunityEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20cc6f0: xor    eax,eax
    0x20cc6f2: ret
    */
    xp2::unimplemented(0x20cc6f0);
}

// XP2 pending 0x20cc700
bool AdjustTradeRouteImmunityEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20cc700: push   rbp
    0x20cc701: push   r15
    0x20cc703: push   r14
    0x20cc705: push   rbx
    0x20cc706: sub    rsp,0x28
    0x20cc70a: mov    rbx,rsi
    0x20cc70d: mov    rdi,QWORD PTR [rbx+0x80]
    0x20cc714: test   rdi,rdi
    0x20cc717: je     20cc7c9
    0x20cc71d: cmp    DWORD PTR [rbx+0x5c],0xffffffff
    0x20cc721: je     20cc7c9
    0x20cc727: call   1f6db60 <GameCore::Player::Instance::GetTrade() const@plt>
    0x20cc72c: mov    rdi,rax
    0x20cc72f: call   1fb9048 <GameCore::Player::Trade::GetOutgoingRouteCapacity() const@plt>
    0x20cc734: mov    ebp,eax
    0x20cc736: mov    rdi,QWORD PTR [rbx+0x80]
    0x20cc73d: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x20cc742: mov    esi,DWORD PTR [rbx+0x5c]
    0x20cc745: mov    rdi,rax
    0x20cc748: call   1e04780 <GameCore::Player::Units::GetNumUnitsOfType(GameCore::UnitTypes) const@plt>
    0x20cc74d: cmp    ebp,eax
    0x20cc74f: jle    20cc7c9
    0x20cc751: mov    rbp,QWORD PTR [rbx+0x80]
    0x20cc758: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20cc760: lea    r14,[rsp+0x18]
    0x20cc765: mov    rdi,r14
    0x20cc768: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20cc76d: mov    ecx,DWORD PTR [rbx+0xb4]
    0x20cc773: mov    r8d,DWORD PTR [rbx+0xb8]
    0x20cc77a: lea    r15,[rsp+0x10]
    0x20cc77f: mov    r9d,0x1
    0x20cc785: mov    rdi,r15
    0x20cc788: mov    rsi,rbp
    0x20cc78b: mov    rdx,r14
    0x20cc78e: call   1e306e0 <GameCore::AI::ValueManager::TradeRouteValue(GameCore::Player::Instance const*, FixedPointT<8u>, int, int, int)@plt>
    0x20cc793: lea    r14,[rsp+0x8]
    0x20cc798: movss  xmm0,DWORD PTR [rip+0xd313e4]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x20cc7a0: mov    rdi,r14
    0x20cc7a3: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20cc7a8: lea    rbp,[rsp+0x20]
    0x20cc7ad: mov    rdi,rbp
    0x20cc7b0: mov    rsi,r15
    0x20cc7b3: mov    rdx,r14
    0x20cc7b6: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20cc7bb: mov    rdi,rbp
    0x20cc7be: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20cc7c3: add    DWORD PTR [rbx+0xc0],eax
    0x20cc7c9: mov    al,0x1
    0x20cc7cb: add    rsp,0x28
    0x20cc7cf: pop    rbx
    0x20cc7d0: pop    r14
    0x20cc7d2: pop    r15
    0x20cc7d4: pop    rbp
    0x20cc7d5: ret
    */
    xp2::unimplemented(0x20cc700);
}

} // namespace xp2::GameCore::AI
