#include "xp2/GameCore/AI/AdjustImprovementAmenityEffect.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20c6a30
xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * AdjustImprovementAmenityEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20c6a30: xor    eax,eax
    0x20c6a32: ret
    */
    xp2::unimplemented(0x20c6a30);
}

// XP2 pending 0x20c6a40
bool AdjustImprovementAmenityEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20c6a40: push   r15
    0x20c6a42: push   r14
    0x20c6a44: push   r13
    0x20c6a46: push   r12
    0x20c6a48: push   rbx
    0x20c6a49: sub    rsp,0x20
    0x20c6a4d: mov    rbx,rsi
    0x20c6a50: mov    r14,QWORD PTR [rbx+0x80]
    0x20c6a57: test   r14,r14
    0x20c6a5a: je     20c6ab7
    0x20c6a5c: mov    r15,QWORD PTR [rbx+0x70]
    0x20c6a60: test   r15,r15
    0x20c6a63: je     20c6ab7
    0x20c6a65: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20c6a6d: lea    r12,[rsp+0x10]
    0x20c6a72: mov    rdi,r12
    0x20c6a75: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c6a7a: mov    r9d,DWORD PTR [rbx+0xb4]
    0x20c6a81: mov    eax,DWORD PTR [rbx+0xb8]
    0x20c6a87: mov    DWORD PTR [rsp],eax
    0x20c6a8a: lea    r13,[rsp+0x18]
    0x20c6a8f: mov    ecx,0x1
    0x20c6a94: mov    rsi,r14
    0x20c6a97: mov    rdi,r13
    0x20c6a9a: mov    rdx,r15
    0x20c6a9d: mov    r8,r12
    0x20c6aa0: call   1f55800 <GameCore::AI::ValueManager::AmenityValue(GameCore::Player::Instance const&, GameCore::City::Instance const&, int, FixedPointT<8u>, int, int)@plt>
    0x20c6aa5: mov    rdi,r13
    0x20c6aa8: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c6aad: add    DWORD PTR [rbx+0xc0],eax
    0x20c6ab3: mov    al,0x1
    0x20c6ab5: jmp    20c6ab9
    0x20c6ab7: xor    eax,eax
    0x20c6ab9: add    rsp,0x20
    0x20c6abd: pop    rbx
    0x20c6abe: pop    r12
    0x20c6ac0: pop    r13
    0x20c6ac2: pop    r14
    0x20c6ac4: pop    r15
    0x20c6ac6: ret
    */
    xp2::unimplemented(0x20c6a40);
}

} // namespace xp2::GameCore::AI
