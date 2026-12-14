#include "xp2/GameCore/AI/AdjustUnitTerrainEffect.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20ce260
xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * AdjustUnitTerrainEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20ce260: push   rbx
    0x20ce261: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20ce266: lea    rdx,[rip+0xd3cb7b]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20ce26d: mov    edi,0x8
    0x20ce272: mov    ecx,0x1380
    0x20ce277: mov    r8d,0x33
    0x20ce27d: xor    r9d,r9d
    0x20ce280: mov    esi,eax
    0x20ce282: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20ce287: mov    rbx,rax
    0x20ce28a: mov    rdi,rbx
    0x20ce28d: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20ce292: mov    rax,rbx
    0x20ce295: pop    rbx
    0x20ce296: ret
    */
    xp2::unimplemented(0x20ce260);
}

// XP2 pending 0x20ce2a0
bool AdjustUnitTerrainEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20ce2a0: push   r15
    0x20ce2a2: push   r14
    0x20ce2a4: push   rbx
    0x20ce2a5: sub    rsp,0x20
    0x20ce2a9: mov    rbx,rsi
    0x20ce2ac: mov    rdi,QWORD PTR [rbx+0x90]
    0x20ce2b3: test   rdi,rdi
    0x20ce2b6: je     20ce3a2
    0x20ce2bc: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x20ce2c1: test   al,al
    0x20ce2c3: jne    20ce3a2
    0x20ce2c9: mov    rdi,QWORD PTR [rbx+0x90]
    0x20ce2d0: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x20ce2d5: test   rax,rax
    0x20ce2d8: je     20ce3a2
    0x20ce2de: mov    rdi,QWORD PTR [rbx+0x80]
    0x20ce2e5: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x20ce2ea: mov    r14,rax
    0x20ce2ed: mov    rdi,QWORD PTR [rbx+0x90]
    0x20ce2f4: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x20ce2f9: mov    rdi,r14
    0x20ce2fc: mov    esi,eax
    0x20ce2fe: call   1e30680 <GameCore::Player::Units::GetCost(GameCore::UnitTypes) const@plt>
    0x20ce303: cvtsi2ss xmm0,eax
    0x20ce307: mulss  xmm0,DWORD PTR [rip+0xd3cac5]        # 2e0add4 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x34>
    0x20ce30f: lea    r14,[rsp+0x18]
    0x20ce314: mov    rdi,r14
    0x20ce317: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20ce31c: lea    r15,[rsp+0x8]
    0x20ce321: mov    rdi,r15
    0x20ce324: mov    rsi,r14
    0x20ce327: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20ce32c: mov    rax,QWORD PTR [rip+0x1a3e525]        # 3b0c858 <GameCore::YIELD_PRODUCTION-0xfb0a8>
    0x20ce333: mov    edx,DWORD PTR [rax]
    0x20ce335: lea    r14,[rsp+0x10]
    0x20ce33a: xor    ecx,ecx
    0x20ce33c: mov    rdi,r14
    0x20ce33f: mov    rsi,r15
    0x20ce342: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20ce347: mov    rdi,r14
    0x20ce34a: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20ce34f: add    DWORD PTR [rbx+0xc0],eax
    0x20ce355: mov    rdi,QWORD PTR [rbx+0x80]
    0x20ce35c: test   rdi,rdi
    0x20ce35f: je     20ce3a2
    0x20ce361: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x20ce366: mov    r14,rax
    0x20ce369: mov    rdi,QWORD PTR [rbx+0x90]
    0x20ce370: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x20ce375: mov    rdi,rax
    0x20ce378: call   1f3a0b0 <GameCore::Map::Plot::Instance::GetArea() const@plt>
    0x20ce37d: mov    rdi,rax
    0x20ce380: call   1f7c790 <GameCore::Map::Area::Instance::GetID() const@plt>
    0x20ce385: mov    rdi,r14
    0x20ce388: mov    esi,eax
    0x20ce38a: call   1eb54f0 <GameCore::AI::Targets::GetAreaPercentRevealed(unsigned int) const@plt>
    0x20ce38f: movss  xmm1,DWORD PTR [rip+0xd2c8cd]        # 2dfac64 <_fini+0xc90>
    0x20ce397: ucomiss xmm1,xmm0
    0x20ce39a: jb     20ce3a2
    0x20ce39c: shl    DWORD PTR [rbx+0xc0],1
    0x20ce3a2: mov    al,0x1
    0x20ce3a4: add    rsp,0x20
    0x20ce3a8: pop    rbx
    0x20ce3a9: pop    r14
    0x20ce3ab: pop    r15
    0x20ce3ad: ret
    */
    xp2::unimplemented(0x20ce2a0);
}

} // namespace xp2::GameCore::AI
