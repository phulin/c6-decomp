#include "xp2/GameCore/AI/PlayerHasPantheonRequirement.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20f09b0
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> PlayerHasPantheonRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20f09b0: xor    eax,eax
    0x20f09b2: ret
    */
    xp2::unimplemented(0x20f09b0);
}

// XP2 pending 0x20f09c0
bool PlayerHasPantheonRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20f09c0: push   rbx
    0x20f09c1: mov    rbx,rsi
    0x20f09c4: mov    rdi,QWORD PTR [rbx+0x80]
    0x20f09cb: test   rdi,rdi
    0x20f09ce: je     20f09dd
    0x20f09d0: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20f09d5: cmp    eax,DWORD PTR [rbx+0x40]
    0x20f09d8: sete   al
    0x20f09db: jmp    20f09df
    0x20f09dd: xor    eax,eax
    0x20f09df: pop    rbx
    0x20f09e0: ret
    */
    xp2::unimplemented(0x20f09c0);
}

} // namespace xp2::GameCore::AI
