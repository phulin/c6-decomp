#include "xp2/GameCore/AI/AdjustUnitCannotAttackEffect.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20cd3a0
xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * AdjustUnitCannotAttackEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20cd3a0: xor    eax,eax
    0x20cd3a2: ret
    */
    xp2::unimplemented(0x20cd3a0);
}

// XP2 pending 0x20cd3b0
bool AdjustUnitCannotAttackEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20cd3b0: push   rbp
    0x20cd3b1: push   r15
    0x20cd3b3: push   r14
    0x20cd3b5: push   r13
    0x20cd3b7: push   r12
    0x20cd3b9: push   rbx
    0x20cd3ba: sub    rsp,0x48
    0x20cd3be: mov    r15,rsi
    0x20cd3c1: cmp    QWORD PTR [r15+0x90],0x0
    0x20cd3c9: jne    20cd3d6
    0x20cd3cb: cmp    DWORD PTR [r15+0x5c],0xffffffff
    0x20cd3d0: je     20cd529
    0x20cd3d6: mov    rdi,QWORD PTR [r15+0x80]
    0x20cd3dd: test   rdi,rdi
    0x20cd3e0: je     20cd529
    0x20cd3e6: call   1ec86f0 <GameCore::Player::Instance::GetReligiousAI() const@plt>
    0x20cd3eb: mov    rdi,rax
    0x20cd3ee: call   1f6a4b0 <GameCore::AI::Religious::GetFavoredReligion() const@plt>
    0x20cd3f3: mov    r12d,eax
    0x20cd3f6: mov    r14b,0x1
    0x20cd3f9: cmp    r12d,0xffffffff
    0x20cd3fd: je     20cd52c
    0x20cd403: mov    rdi,QWORD PTR [r15+0x80]
    0x20cd40a: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x20cd40f: mov    rdi,rax
    0x20cd412: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x20cd417: mov    rdi,rax
    0x20cd41a: call   1e99320 <GameCore::AI::CivKnowledge::GetKnownCities() const@plt>
    0x20cd41f: mov    rbp,rax
    0x20cd422: mov    rdi,rbp
    0x20cd425: call   1f70f00 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x20cd42a: mov    rbx,rax
    0x20cd42d: mov    rdi,rbp
    0x20cd430: call   1e71510 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x20cd435: mov    rbp,rax
    0x20cd438: xor    r13d,r13d
    0x20cd43b: cmp    rbx,rbp
    0x20cd43e: je     20cd46c
    0x20cd440: mov    rdi,rbx
    0x20cd443: call   1e57ff0 <GameCore::AI::CityKnowledge::TimeSinceSeen() const@plt>
    0x20cd448: cmp    eax,0x2
    0x20cd44b: jg     20cd460
    0x20cd44d: mov    rdi,rbx
    0x20cd450: call   1ea0be0 <GameCore::AI::CityKnowledge::GetReligion() const@plt>
    0x20cd455: xor    ecx,ecx
    0x20cd457: cmp    eax,r12d
    0x20cd45a: setne  cl
    0x20cd45d: add    r13d,ecx
    0x20cd460: add    rbx,0xe0
    0x20cd467: cmp    rbp,rbx
    0x20cd46a: jne    20cd440
    0x20cd46c: mov    rdi,QWORD PTR [r15+0x80]
    0x20cd473: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x20cd478: mov    rdi,rax
    0x20cd47b: call   1f7cf30 <GameCore::AI::Targets::GetTargetList() const@plt>
    0x20cd480: lea    rbx,[rsp+0x28]
    0x20cd485: mov    rdi,rbx
    0x20cd488: mov    rsi,rax
    0x20cd48b: call   20cd560 <GameCore::AI::TargetList GameCore::AI::TargetList::Filter<GameCore::AI::AdjustUnitCannotAttackEffect::Analyze(GameCore::AI::GameModifierAnalysis&, GameCore::AI::GameEffectAnalysis::AnalysisData const*, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&) const::$_0>(GameCore::AI::AdjustUnitCannotAttackEffect::Analyze(GameCore::AI::GameModifierAnalysis&, GameCore::AI::GameEffectAnalysis::AnalysisData const*, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&) const::$_0) const>
    0x20cd490: mov    rdi,rbx
    0x20cd493: call   1facfd0 <GameCore::AI::TargetList::size() const@plt>
    0x20cd498: mov    ecx,r13d
    0x20cd49b: shr    ecx,1
    0x20cd49d: cmp    eax,ecx
    0x20cd49f: jb     20cd51d
    0x20cd4a1: lea    rdi,[rsp+0x28]
    0x20cd4a6: call   1facfd0 <GameCore::AI::TargetList::size() const@plt>
    0x20cd4ab: mov    eax,eax
    0x20cd4ad: cvtsi2ss xmm0,rax
    0x20cd4b2: mov    eax,r13d
    0x20cd4b5: cvtsi2ss xmm1,rax
    0x20cd4ba: divss  xmm0,xmm1
    0x20cd4be: lea    rdi,[rsp+0x20]
    0x20cd4c3: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20cd4c8: lea    rdi,[rsp+0x10]
    0x20cd4cd: lea    rsi,[rsp+0x20]
    0x20cd4d2: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20cd4d7: movss  xmm0,DWORD PTR [r15+0xbc]
    0x20cd4e0: lea    rdi,[rsp+0x8]
    0x20cd4e5: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20cd4ea: mov    ecx,DWORD PTR [r15+0xb4]
    0x20cd4f1: mov    r8d,DWORD PTR [r15+0xb8]
    0x20cd4f8: lea    rdi,[rsp+0x18]
    0x20cd4fd: lea    rsi,[rsp+0x10]
    0x20cd502: lea    rdx,[rsp+0x8]
    0x20cd507: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x20cd50c: lea    rdi,[rsp+0x18]
    0x20cd511: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20cd516: sub    DWORD PTR [r15+0xc0],eax
    0x20cd51d: lea    rdi,[rsp+0x28]
    0x20cd522: call   1f8df90 <GameCore::AI::TargetList::~TargetList()@plt>
    0x20cd527: jmp    20cd52c
    0x20cd529: xor    r14d,r14d
    0x20cd52c: mov    eax,r14d
    0x20cd52f: add    rsp,0x48
    0x20cd533: pop    rbx
    0x20cd534: pop    r12
    0x20cd536: pop    r13
    0x20cd538: pop    r14
    0x20cd53a: pop    r15
    0x20cd53c: pop    rbp
    0x20cd53d: ret
    0x20cd53e: jmp    20cd542
    0x20cd540: jmp    20cd542
    0x20cd542: mov    rbx,rax
    0x20cd545: lea    rdi,[rsp+0x28]
    0x20cd54a: call   1f8df90 <GameCore::AI::TargetList::~TargetList()@plt>
    0x20cd54f: mov    rdi,rbx
    0x20cd552: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20cd3b0);
}

} // namespace xp2::GameCore::AI
