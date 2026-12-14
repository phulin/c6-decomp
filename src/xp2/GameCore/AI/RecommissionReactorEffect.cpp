#include "xp2/GameCore/AI/RecommissionReactorEffect.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20d16c0
xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * RecommissionReactorEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20d16c0: xor    eax,eax
    0x20d16c2: ret
    */
    xp2::unimplemented(0x20d16c0);
}

// XP2 pending 0x20d16d0
bool RecommissionReactorEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20d16d0: push   r15
    0x20d16d2: push   r14
    0x20d16d4: push   r12
    0x20d16d6: push   rbx
    0x20d16d7: sub    rsp,0x38
    0x20d16db: mov    rbx,rsi
    0x20d16de: cmp    QWORD PTR [rbx+0x70],0x0
    0x20d16e3: je     20d17dd
    0x20d16e9: cmp    QWORD PTR [rbx+0x80],0x0
    0x20d16f1: je     20d17dd
    0x20d16f7: call   1f055e0 <GameCore::Game::Fallout::Manager::Get()@plt>
    0x20d16fc: mov    rdx,QWORD PTR [rbx+0x70]
    0x20d1700: lea    r14,[rsp+0x28]
    0x20d1705: mov    ecx,0x1
    0x20d170a: mov    rdi,r14
    0x20d170d: mov    rsi,rax
    0x20d1710: call   1f03990 <GameCore::Game::Fallout::Manager::GetChanceOfNuclearAccident(GameCore::City::Instance const*, int) const@plt>
    0x20d1715: mov    r15,rsp
    0x20d1718: movss  xmm0,DWORD PTR [rip+0xd2c464]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x20d1720: mov    rdi,r15
    0x20d1723: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20d1728: lea    rdi,[rsp+0x8]
    0x20d172d: mov    rsi,r14
    0x20d1730: mov    rdx,r15
    0x20d1733: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20d1738: mov    rdi,QWORD PTR [rbx+0x80]
    0x20d173f: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x20d1744: mov    rdi,rax
    0x20d1747: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x20d174c: mov    r14,rax
    0x20d174f: mov    rsi,QWORD PTR [rbx+0x70]
    0x20d1753: lea    r15,[rsp+0x30]
    0x20d1758: mov    rdi,r15
    0x20d175b: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x20d1760: mov    rdi,r14
    0x20d1763: mov    rsi,r15
    0x20d1766: call   1f2e2e0 <GameCore::AI::CivKnowledge::GetKnownCity(GameCore::Player::CityID) const@plt>
    0x20d176b: test   rax,rax
    0x20d176e: je     20d17dd
    0x20d1770: mov    rdx,QWORD PTR [rbx+0x80]
    0x20d1777: mov    r14,rsp
    0x20d177a: mov    rdi,r14
    0x20d177d: mov    rsi,rax
    0x20d1780: call   1e08a70 <GameCore::AI::ValueManager::CityValue(GameCore::AI::CityKnowledge const&, GameCore::Player::Instance const*)@plt>
    0x20d1785: lea    r15,[rsp+0x18]
    0x20d178a: lea    rsi,[rsp+0x8]
    0x20d178f: mov    rdi,r15
    0x20d1792: mov    rdx,r14
    0x20d1795: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20d179a: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20d17a2: lea    r14,[rsp+0x10]
    0x20d17a7: mov    rdi,r14
    0x20d17aa: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20d17af: mov    ecx,DWORD PTR [rbx+0xb4]
    0x20d17b5: mov    r8d,DWORD PTR [rbx+0xb8]
    0x20d17bc: lea    r12,[rsp+0x20]
    0x20d17c1: mov    rdi,r12
    0x20d17c4: mov    rsi,r15
    0x20d17c7: mov    rdx,r14
    0x20d17ca: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x20d17cf: mov    rdi,r12
    0x20d17d2: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d17d7: add    DWORD PTR [rbx+0xc0],eax
    0x20d17dd: mov    al,0x1
    0x20d17df: add    rsp,0x38
    0x20d17e3: pop    rbx
    0x20d17e4: pop    r12
    0x20d17e6: pop    r14
    0x20d17e8: pop    r15
    0x20d17ea: ret
    */
    xp2::unimplemented(0x20d16d0);
}

} // namespace xp2::GameCore::AI
