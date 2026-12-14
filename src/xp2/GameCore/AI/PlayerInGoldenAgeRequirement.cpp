#include "xp2/GameCore/AI/PlayerInGoldenAgeRequirement.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20f0940
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> PlayerInGoldenAgeRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20f0940: xor    eax,eax
    0x20f0942: ret
    */
    xp2::unimplemented(0x20f0940);
}

// XP2 pending 0x20f0950
bool PlayerInGoldenAgeRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20f0950: push   r14
    0x20f0952: push   rbx
    0x20f0953: push   rax
    0x20f0954: mov    rbx,rsi
    0x20f0957: cmp    QWORD PTR [rbx+0x80],0x0
    0x20f095f: je     20f09a4
    0x20f0961: call   1f652f0 <GameCore::Game::Eras::Get()@plt>
    0x20f0966: mov    r14,rax
    0x20f0969: mov    rdi,QWORD PTR [rbx+0x80]
    0x20f0970: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20f0975: mov    rdi,r14
    0x20f0978: mov    esi,eax
    0x20f097a: call   1f608b0 <GameCore::Game::Eras::HasGoldenAge(GameCore::PlayerTypes) const@plt>
    0x20f097f: mov    ecx,eax
    0x20f0981: mov    al,0x1
    0x20f0983: test   cl,cl
    0x20f0985: jne    20f09a6
    0x20f0987: mov    rdi,QWORD PTR [rbx+0x80]
    0x20f098e: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20f0993: mov    rdi,r14
    0x20f0996: mov    esi,eax
    0x20f0998: add    rsp,0x8
    0x20f099c: pop    rbx
    0x20f099d: pop    r14
    0x20f099f: jmp    1f56b60 <GameCore::Game::Eras::HasHeroicGoldenAge(GameCore::PlayerTypes) const@plt>
    0x20f09a4: xor    eax,eax
    0x20f09a6: add    rsp,0x8
    0x20f09aa: pop    rbx
    0x20f09ab: pop    r14
    0x20f09ad: ret
    */
    xp2::unimplemented(0x20f0950);
}

} // namespace xp2::GameCore::AI
