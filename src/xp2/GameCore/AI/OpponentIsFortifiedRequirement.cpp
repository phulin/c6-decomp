#include "xp2/GameCore/AI/OpponentIsFortifiedRequirement.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20efa90
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> OpponentIsFortifiedRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20efa90: xor    eax,eax
    0x20efa92: ret
    */
    xp2::unimplemented(0x20efa90);
}

// XP2 pending 0x20efaa0
bool OpponentIsFortifiedRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20efaa0: push   rax
    0x20efaa1: mov    rdi,QWORD PTR [rsi+0x90]
    0x20efaa8: test   rdi,rdi
    0x20efaab: je     20efab9
    0x20efaad: call   1f58db0 <GameCore::Unit::Instance::GetFortifyTurns() const@plt>
    0x20efab2: test   eax,eax
    0x20efab4: setg   al
    0x20efab7: jmp    20efabb
    0x20efab9: xor    eax,eax
    0x20efabb: pop    rcx
    0x20efabc: ret
    */
    xp2::unimplemented(0x20efaa0);
}

} // namespace xp2::GameCore::AI
