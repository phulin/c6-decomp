#include "xp2/GameCore/AI/PlotResourceVisibleRequirement.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20f1b10
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> PlotResourceVisibleRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20f1b10: xor    eax,eax
    0x20f1b12: ret
    */
    xp2::unimplemented(0x20f1b10);
}

// XP2 pending 0x20f1b20
bool PlotResourceVisibleRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20f1b20: push   rbp
    0x20f1b21: push   r14
    0x20f1b23: push   rbx
    0x20f1b24: mov    rbx,rsi
    0x20f1b27: cmp    QWORD PTR [rbx+0x88],0x0
    0x20f1b2f: je     20f1b78
    0x20f1b31: cmp    QWORD PTR [rbx+0x80],0x0
    0x20f1b39: je     20f1b78
    0x20f1b3b: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x20f1b40: mov    rdi,rax
    0x20f1b43: call   1f4b3b0 <GameCore::Map::Instance::GetPlayerVisibility() const@plt>
    0x20f1b48: mov    r14,rax
    0x20f1b4b: mov    rdi,QWORD PTR [rbx+0x80]
    0x20f1b52: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20f1b57: mov    ebp,eax
    0x20f1b59: mov    rdi,QWORD PTR [rbx+0x88]
    0x20f1b60: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x20f1b65: mov    rdi,r14
    0x20f1b68: mov    esi,ebp
    0x20f1b6a: mov    edx,eax
    0x20f1b6c: call   1ea1080 <GameCore::Map::Player::Visibility::Manager::GetRevealedResourceType(GameCore::PlayerTypes, int) const@plt>
    0x20f1b71: test   eax,eax
    0x20f1b73: setne  al
    0x20f1b76: jmp    20f1b7a
    0x20f1b78: xor    eax,eax
    0x20f1b7a: pop    rbx
    0x20f1b7b: pop    r14
    0x20f1b7d: pop    rbp
    0x20f1b7e: ret
    */
    xp2::unimplemented(0x20f1b20);
}

} // namespace xp2::GameCore::AI
