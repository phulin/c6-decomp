#include "xp2/GameCore/AI/ExploreMapEffect.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20d1b90
xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * ExploreMapEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20d1b90: xor    eax,eax
    0x20d1b92: ret
    */
    xp2::unimplemented(0x20d1b90);
}

// XP2 pending 0x20d1ba0
bool ExploreMapEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20d1ba0: push   r15
    0x20d1ba2: push   r14
    0x20d1ba4: push   r12
    0x20d1ba6: push   rbx
    0x20d1ba7: sub    rsp,0x28
    0x20d1bab: mov    rbx,rsi
    0x20d1bae: mov    rdi,QWORD PTR [rbx+0x80]
    0x20d1bb5: test   rdi,rdi
    0x20d1bb8: je     20d1c7e
    0x20d1bbe: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x20d1bc3: mov    rdi,rax
    0x20d1bc6: call   1ea3910 <GameCore::AI::Targets::NumUnrevealedTiles() const@plt>
    0x20d1bcb: lea    r14,[rsp+0x20]
    0x20d1bd0: mov    rdi,r14
    0x20d1bd3: mov    esi,eax
    0x20d1bd5: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d1bda: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20d1be2: lea    r15,[rsp+0x18]
    0x20d1be7: mov    rdi,r15
    0x20d1bea: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20d1bef: mov    ecx,DWORD PTR [rbx+0xb4]
    0x20d1bf5: mov    r12,rsp
    0x20d1bf8: mov    rdi,r12
    0x20d1bfb: mov    rsi,r14
    0x20d1bfe: mov    rdx,r15
    0x20d1c01: call   1e6abf0 <GameCore::AI::ValueManager::DiscountFixedAmount(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20d1c06: mov    rdi,r12
    0x20d1c09: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d1c0e: add    DWORD PTR [rbx+0xc0],eax
    0x20d1c14: mov    rdi,QWORD PTR [rbx+0x80]
    0x20d1c1b: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x20d1c20: mov    rdi,rax
    0x20d1c23: call   1f91ce0 <GameCore::AI::Targets::NumNotVisibleTiles() const@plt>
    0x20d1c28: xorps  xmm0,xmm0
    0x20d1c2b: cvtsi2ss xmm0,eax
    0x20d1c2f: mulss  xmm0,DWORD PTR [rip+0xd2a71d]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x20d1c37: lea    r14,[rsp+0x10]
    0x20d1c3c: mov    rdi,r14
    0x20d1c3f: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20d1c44: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20d1c4c: lea    r15,[rsp+0x8]
    0x20d1c51: mov    rdi,r15
    0x20d1c54: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20d1c59: mov    ecx,DWORD PTR [rbx+0xb4]
    0x20d1c5f: mov    r12,rsp
    0x20d1c62: mov    rdi,r12
    0x20d1c65: mov    rsi,r14
    0x20d1c68: mov    rdx,r15
    0x20d1c6b: call   1e6abf0 <GameCore::AI::ValueManager::DiscountFixedAmount(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20d1c70: mov    rdi,r12
    0x20d1c73: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d1c78: add    DWORD PTR [rbx+0xc0],eax
    0x20d1c7e: mov    al,0x1
    0x20d1c80: add    rsp,0x28
    0x20d1c84: pop    rbx
    0x20d1c85: pop    r12
    0x20d1c87: pop    r14
    0x20d1c89: pop    r15
    0x20d1c8b: ret
    */
    xp2::unimplemented(0x20d1ba0);
}

} // namespace xp2::GameCore::AI
