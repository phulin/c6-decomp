#include "xp2/GameCore/AI/AdjustSeeThroughEffect.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20ce8f0
xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * AdjustSeeThroughEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20ce8f0: push   rbx
    0x20ce8f1: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20ce8f6: lea    rdx,[rip+0xd3c4eb]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20ce8fd: mov    edi,0x8
    0x20ce902: mov    ecx,0x13dc
    0x20ce907: mov    r8d,0x33
    0x20ce90d: xor    r9d,r9d
    0x20ce910: mov    esi,eax
    0x20ce912: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20ce917: mov    rbx,rax
    0x20ce91a: mov    rdi,rbx
    0x20ce91d: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20ce922: mov    rax,rbx
    0x20ce925: pop    rbx
    0x20ce926: ret
    */
    xp2::unimplemented(0x20ce8f0);
}

// XP2 pending 0x20ce930
bool AdjustSeeThroughEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20ce930: push   r15
    0x20ce932: push   r14
    0x20ce934: push   rbx
    0x20ce935: sub    rsp,0x20
    0x20ce939: mov    rbx,rsi
    0x20ce93c: cmp    QWORD PTR [rbx+0x90],0x0
    0x20ce944: je     20cea0a
    0x20ce94a: mov    rdi,QWORD PTR [rbx+0x80]
    0x20ce951: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x20ce956: mov    r14,rax
    0x20ce959: mov    rdi,QWORD PTR [rbx+0x90]
    0x20ce960: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x20ce965: mov    rdi,r14
    0x20ce968: mov    esi,eax
    0x20ce96a: call   1e30680 <GameCore::Player::Units::GetCost(GameCore::UnitTypes) const@plt>
    0x20ce96f: cvtsi2ss xmm0,eax
    0x20ce973: mulss  xmm0,DWORD PTR [rip+0xd2c2e9]        # 2dfac64 <_fini+0xc90>
    0x20ce97b: lea    r14,[rsp+0x18]
    0x20ce980: mov    rdi,r14
    0x20ce983: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20ce988: lea    r15,[rsp+0x8]
    0x20ce98d: mov    rdi,r15
    0x20ce990: mov    rsi,r14
    0x20ce993: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20ce998: mov    rax,QWORD PTR [rip+0x1a3deb9]        # 3b0c858 <GameCore::YIELD_PRODUCTION-0xfb0a8>
    0x20ce99f: mov    edx,DWORD PTR [rax]
    0x20ce9a1: lea    r14,[rsp+0x10]
    0x20ce9a6: xor    ecx,ecx
    0x20ce9a8: mov    rdi,r14
    0x20ce9ab: mov    rsi,r15
    0x20ce9ae: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20ce9b3: mov    rdi,r14
    0x20ce9b6: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20ce9bb: add    DWORD PTR [rbx+0xc0],eax
    0x20ce9c1: mov    rdi,QWORD PTR [rbx+0x80]
    0x20ce9c8: test   rdi,rdi
    0x20ce9cb: je     20cea0a
    0x20ce9cd: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x20ce9d2: mov    r14,rax
    0x20ce9d5: mov    rdi,QWORD PTR [rbx+0x90]
    0x20ce9dc: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x20ce9e1: mov    rdi,rax
    0x20ce9e4: call   1f3a0b0 <GameCore::Map::Plot::Instance::GetArea() const@plt>
    0x20ce9e9: mov    rdi,rax
    0x20ce9ec: call   1f7c790 <GameCore::Map::Area::Instance::GetID() const@plt>
    0x20ce9f1: mov    rdi,r14
    0x20ce9f4: mov    esi,eax
    0x20ce9f6: call   1eb54f0 <GameCore::AI::Targets::GetAreaPercentRevealed(unsigned int) const@plt>
    0x20ce9fb: ucomiss xmm0,DWORD PTR [rip+0xd3c3d6]        # 2e0add8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x38>
    0x20cea02: jbe    20cea0a
    0x20cea04: shl    DWORD PTR [rbx+0xc0],1
    0x20cea0a: mov    al,0x1
    0x20cea0c: add    rsp,0x20
    0x20cea10: pop    rbx
    0x20cea11: pop    r14
    0x20cea13: pop    r15
    0x20cea15: ret
    */
    xp2::unimplemented(0x20ce930);
}

} // namespace xp2::GameCore::AI
