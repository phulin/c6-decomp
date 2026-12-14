#include "xp2/GameCore/AI/HasDelegationRequirement.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20ef340
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> HasDelegationRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20ef340: xor    eax,eax
    0x20ef342: ret
    */
    xp2::unimplemented(0x20ef340);
}

// XP2 pending 0x20ef350
bool HasDelegationRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20ef350: push   rbx
    0x20ef351: mov    rbx,rsi
    0x20ef354: mov    rdi,QWORD PTR [rbx+0x80]
    0x20ef35b: test   rdi,rdi
    0x20ef35e: je     20ef377
    0x20ef360: cmp    DWORD PTR [rbx+0x40],0xffffffff
    0x20ef364: je     20ef377
    0x20ef366: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x20ef36b: mov    esi,DWORD PTR [rbx+0x40]
    0x20ef36e: mov    rdi,rax
    0x20ef371: pop    rbx
    0x20ef372: jmp    1fb8800 <GameCore::Player::Diplomacy::HasDelegationAt(GameCore::PlayerTypes) const@plt>
    0x20ef377: xor    eax,eax
    0x20ef379: pop    rbx
    0x20ef37a: ret
    */
    xp2::unimplemented(0x20ef350);
}

} // namespace xp2::GameCore::AI
