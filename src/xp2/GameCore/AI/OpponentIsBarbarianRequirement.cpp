#include "xp2/GameCore/AI/OpponentIsBarbarianRequirement.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20efa40
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> OpponentIsBarbarianRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20efa40: xor    eax,eax
    0x20efa42: ret
    */
    xp2::unimplemented(0x20efa40);
}

// XP2 pending 0x20efa50
bool OpponentIsBarbarianRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20efa50: push   rax
    0x20efa51: mov    edi,DWORD PTR [rsi+0x40]
    0x20efa54: cmp    edi,0xffffffff
    0x20efa57: je     20efa67
    0x20efa59: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x20efa5e: mov    rdi,rax
    0x20efa61: pop    rax
    0x20efa62: jmp    1f6ea20 <GameCore::Player::Instance::IsBarbarian() const@plt>
    0x20efa67: mov    al,0x1
    0x20efa69: pop    rcx
    0x20efa6a: ret
    */
    xp2::unimplemented(0x20efa50);
}

} // namespace xp2::GameCore::AI
