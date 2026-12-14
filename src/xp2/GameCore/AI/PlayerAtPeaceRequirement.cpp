#include "xp2/GameCore/AI/PlayerAtPeaceRequirement.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20f0000
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> PlayerAtPeaceRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20f0000: xor    eax,eax
    0x20f0002: ret
    */
    xp2::unimplemented(0x20f0000);
}

// XP2 pending 0x20f0010
bool PlayerAtPeaceRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20f0010: push   rbx
    0x20f0011: mov    rbx,rsi
    0x20f0014: mov    rdi,QWORD PTR [rbx+0x80]
    0x20f001b: test   rdi,rdi
    0x20f001e: je     20f003a
    0x20f0020: cmp    DWORD PTR [rbx+0x40],0xffffffff
    0x20f0024: je     20f003a
    0x20f0026: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x20f002b: mov    esi,DWORD PTR [rbx+0x40]
    0x20f002e: mov    rdi,rax
    0x20f0031: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x20f0036: xor    al,0x1
    0x20f0038: jmp    20f003c
    0x20f003a: xor    eax,eax
    0x20f003c: pop    rbx
    0x20f003d: ret
    */
    xp2::unimplemented(0x20f0010);
}

} // namespace xp2::GameCore::AI
