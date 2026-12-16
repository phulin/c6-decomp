#include "GameCore/AI/AdjustDiplomaticPointsEffect.hpp"

#include "Simulation/YieldAnalysis.hpp"

#include <stdexcept>

namespace GameCore::AI {

// Linux XP2 RVA 0x20c7870
GameEffectAnalysis::AnalysisData* AdjustDiplomaticPointsEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    auto data = std::make_unique<DiploPointsData>();
    const GameEffects::ArgumentProcessor processor(arguments, {});
    data->m_amount = FixedPoint::FromRaw(processor.GetNumericValue("Amount", 0)).AsInt();
    return data.release();
}

// Linux XP2 RVA 0x20c7960
bool AdjustDiplomaticPointsEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    /* XP2 assembly
    0x20c7960: push   rbp
    0x20c7961: push   r15
    0x20c7963: push   r14
    0x20c7965: push   r13
    0x20c7967: push   r12
    0x20c7969: push   rbx
    0x20c796a: sub    rsp,0x68
    0x20c796e: mov    rbp,rdx
    0x20c7971: mov    r13,rsi
    0x20c7974: test   rbp,rbp
    0x20c7977: je     20c7af8
    0x20c797d: mov    r15b,0x1
    0x20c7980: cmp    QWORD PTR [r13+0x80],0x0
    0x20c7988: je     20c7afb
    0x20c798e: cmp    DWORD PTR [r13+0x40],0xffffffff
    0x20c7993: je     20c7afb
    0x20c7999: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x20c799e: mov    rdi,rax
    0x20c79a1: call   1e364d0 <GameCore::Game::Instance::GetParameters()@plt>
    0x20c79a6: mov    rdi,rax
    0x20c79a9: call   1f3d8b0 <GameCore::Game::GlobalParameters::DIPLOMATIC_VICTORY_POINTS_REQUIRED() const@plt>
    0x20c79ae: mov    r12d,eax
    0x20c79b1: lea    rbx,[rsp+0x60]
    0x20c79b6: mov    esi,0x1
    0x20c79bb: mov    rdi,rbx
    0x20c79be: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c79c3: mov    rax,QWORD PTR [rip+0x1a4611e]        # 3b0dae8 <GameCore::PSEUDOYIELD_DIPLOMATIC_VICTORY_POINT-0xf2be0>
    0x20c79ca: mov    edx,DWORD PTR [rax]
    0x20c79cc: mov    rcx,QWORD PTR [r13+0x80]
    0x20c79d3: lea    rdi,[rsp+0x10]
    0x20c79d8: mov    r8d,0xffffffff
    0x20c79de: mov    rsi,rbx
    0x20c79e1: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x20c79e6: mov    rdi,QWORD PTR [r13+0x80]
    0x20c79ed: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20c79f2: mov    ecx,DWORD PTR [rbp+0x8]
    0x20c79f5: cmp    eax,DWORD PTR [r13+0x40]
    0x20c79f9: jne    20c7b0d
    0x20c79ff: test   ecx,ecx
    0x20c7a01: jle    20c7afb
    0x20c7a07: lea    rbx,[rsp+0x8]
    0x20c7a0c: mov    esi,0x2
    0x20c7a11: mov    rdi,rbx
    0x20c7a14: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c7a19: lea    rdi,[rsp+0x30]
    0x20c7a1e: lea    rsi,[rsp+0x10]
    0x20c7a23: mov    rdx,rbx
    0x20c7a26: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20c7a2b: mov    esi,DWORD PTR [rbp+0x8]
    0x20c7a2e: lea    rbx,[rsp+0x18]
    0x20c7a33: mov    rdi,rbx
    0x20c7a36: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c7a3b: lea    r14,[rsp+0x40]
    0x20c7a40: mov    rdi,r14
    0x20c7a43: lea    rsi,[rsp+0x30]
    0x20c7a48: mov    rdx,rbx
    0x20c7a4b: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20c7a50: mov    rdi,r14
    0x20c7a53: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c7a58: add    DWORD PTR [r13+0xc0],eax
    0x20c7a5f: mov    rdi,QWORD PTR [r13+0x80]
    0x20c7a66: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x20c7a6b: mov    rdi,rax
    0x20c7a6e: call   1e40e40 <GameCore::Player::Stats::GetDiplomaticVictoryPoints() const@plt>
    0x20c7a73: lea    rbx,[rsp+0x40]
    0x20c7a78: mov    rdi,rbx
    0x20c7a7b: mov    rsi,rax
    0x20c7a7e: call   1e59960 <TrackedValue::Value() const@plt>
    0x20c7a83: mov    rdi,rbx
    0x20c7a86: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c7a8b: mov    ecx,r12d
    0x20c7a8e: sub    ecx,eax
    0x20c7a90: sub    ecx,DWORD PTR [rbp+0x8]
    0x20c7a93: test   ecx,ecx
    0x20c7a95: mov    ebx,0x1
    0x20c7a9a: cmovg  ebx,ecx
    0x20c7a9d: lea    rbp,[rsp+0x8]
    0x20c7aa2: mov    rdi,rbp
    0x20c7aa5: mov    esi,r12d
    0x20c7aa8: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c7aad: lea    r14,[rsp+0x58]
    0x20c7ab2: mov    rdi,r14
    0x20c7ab5: lea    rsi,[rsp+0x10]
    0x20c7aba: mov    rdx,rbp
    0x20c7abd: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20c7ac2: imul   ebx,ebx
    0x20c7ac5: lea    rbp,[rsp+0x18]
    0x20c7aca: mov    rdi,rbp
    0x20c7acd: mov    esi,ebx
    0x20c7acf: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c7ad4: lea    rbx,[rsp+0x40]
    0x20c7ad9: mov    rdi,rbx
    0x20c7adc: mov    rsi,r14
    0x20c7adf: mov    rdx,rbp
    0x20c7ae2: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x20c7ae7: mov    rdi,rbx
    0x20c7aea: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c7aef: add    DWORD PTR [r13+0xc0],eax
    0x20c7af6: jmp    20c7afb
    0x20c7af8: xor    r15d,r15d
    0x20c7afb: mov    eax,r15d
    0x20c7afe: add    rsp,0x68
    0x20c7b02: pop    rbx
    0x20c7b03: pop    r12
    0x20c7b05: pop    r13
    0x20c7b07: pop    r14
    0x20c7b09: pop    r15
    0x20c7b0b: pop    rbp
    0x20c7b0c: ret
    0x20c7b0d: test   ecx,ecx
    0x20c7b0f: jns    20c7afb
    0x20c7b11: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20c7b16: mov    esi,DWORD PTR [r13+0x40]
    0x20c7b1a: mov    rdi,rax
    0x20c7b1d: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x20c7b22: mov    rdi,rax
    0x20c7b25: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x20c7b2a: mov    rdi,rax
    0x20c7b2d: call   1e40e40 <GameCore::Player::Stats::GetDiplomaticVictoryPoints() const@plt>
    0x20c7b32: lea    rbx,[rsp+0x40]
    0x20c7b37: mov    rdi,rbx
    0x20c7b3a: mov    rsi,rax
    0x20c7b3d: call   1e59960 <TrackedValue::Value() const@plt>
    0x20c7b42: mov    rdi,rbx
    0x20c7b45: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c7b4a: mov    r14d,r12d
    0x20c7b4d: mov    DWORD PTR [rsp+0x3c],eax
    0x20c7b51: mov    esi,DWORD PTR [rbp+0x8]
    0x20c7b54: lea    r12,[rsp+0x8]
    0x20c7b59: mov    rdi,r12
    0x20c7b5c: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c7b61: lea    rbx,[rsp+0x40]
    0x20c7b66: lea    rsi,[rsp+0x10]
    0x20c7b6b: mov    rdi,rbx
    0x20c7b6e: mov    rdx,r12
    0x20c7b71: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20c7b76: mov    rdi,rbx
    0x20c7b79: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c7b7e: sub    DWORD PTR [r13+0xc0],eax
    0x20c7b85: mov    DWORD PTR [rsp+0x38],r14d
    0x20c7b8a: sub    r14d,DWORD PTR [rsp+0x3c]
    0x20c7b8f: add    r14d,DWORD PTR [rbp+0x8]
    0x20c7b93: test   r14d,r14d
    0x20c7b96: mov    ebp,0x1
    0x20c7b9b: cmovg  ebp,r14d
    0x20c7b9f: lea    rdi,[rsp+0x40]
    0x20c7ba4: call   1ed1080 <Types::Vector<GameCore::Emergency::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x20c7ba9: call   1e202e0 <GameCore::Emergency::Manager::Get()@plt>
    0x20c7bae: lea    rsi,[rsp+0x40]
    0x20c7bb3: mov    rdi,rax
    0x20c7bb6: call   1f2e810 <GameCore::Emergency::Manager::GetCurrentEmergencies(Types::Vector<GameCore::Emergency::Instance const*, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x20c7bbb: lea    r14,[rsp+0x40]
    0x20c7bc0: mov    rdi,r14
    0x20c7bc3: call   1f020b0 <Types::Vector<GameCore::Emergency::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x20c7bc8: mov    rbx,rax
    0x20c7bcb: mov    rdi,r14
    0x20c7bce: call   1f06490 <Types::Vector<GameCore::Emergency::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x20c7bd3: mov    r12,rax
    0x20c7bd6: cmp    rbx,r12
    0x20c7bd9: je     20c7c12
    0x20c7bdb: mov    r14d,0x1
    0x20c7be1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20c7bf0: mov    rdi,QWORD PTR [rbx]
    0x20c7bf3: mov    esi,DWORD PTR [r13+0x40]
    0x20c7bf7: call   1e680c0 <GameCore::Emergency::Instance::IsPlayerInTopScoreBracket(GameCore::PlayerTypes) const@plt>
    0x20c7bfc: test   al,al
    0x20c7bfe: je     20c7c09
    0x20c7c00: add    ebp,0xffffffff
    0x20c7c03: test   ebp,ebp
    0x20c7c05: cmovle ebp,r14d
    0x20c7c09: add    rbx,0x8
    0x20c7c0d: cmp    r12,rbx
    0x20c7c10: jne    20c7bf0
    0x20c7c12: lea    rdi,[rsp+0x18]
    0x20c7c17: mov    esi,DWORD PTR [rsp+0x38]
    0x20c7c1b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c7c20: lea    rdi,[rsp+0x28]
    0x20c7c25: lea    rsi,[rsp+0x10]
    0x20c7c2a: lea    rdx,[rsp+0x18]
    0x20c7c2f: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20c7c34: imul   ebp,ebp
    0x20c7c37: lea    rdi,[rsp+0x20]
    0x20c7c3c: mov    esi,ebp
    0x20c7c3e: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c7c43: lea    rdi,[rsp+0x8]
    0x20c7c48: lea    rsi,[rsp+0x28]
    0x20c7c4d: lea    rdx,[rsp+0x20]
    0x20c7c52: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x20c7c57: lea    rdi,[rsp+0x8]
    0x20c7c5c: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c7c61: add    DWORD PTR [r13+0xc0],eax
    0x20c7c68: lea    rdi,[rsp+0x40]
    0x20c7c6d: call   1fac630 <Types::Vector<GameCore::Emergency::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20c7c72: jmp    20c7afb
    0x20c7c77: jmp    20c7c7d
    0x20c7c79: jmp    20c7c7d
    0x20c7c7b: jmp    20c7c7d
    0x20c7c7d: mov    rbx,rax
    0x20c7c80: lea    rdi,[rsp+0x40]
    0x20c7c85: call   1fac630 <Types::Vector<GameCore::Emergency::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20c7c8a: mov    rdi,rbx
    0x20c7c8d: call   1f76d40 <_Unwind_Resume@plt>
    */
    const auto* data = static_cast<const DiploPointsData*>(baseData);
    if (!data) return false;
    if (!analysis.Player || analysis.Opponent == PlayerTypes{-1}) return true;
    throw std::logic_error("diplomatic victory points with an explicit opponent");
}

// Linux XP2 RVA 0x20de930
AdjustDiplomaticPointsEffect::DiploPointsData::DiploPointsData() = default;

// Linux XP2 RVA 0x20e15d0
AdjustDiplomaticPointsEffect::DiploPointsData::~DiploPointsData() = default;

} // namespace GameCore::AI
