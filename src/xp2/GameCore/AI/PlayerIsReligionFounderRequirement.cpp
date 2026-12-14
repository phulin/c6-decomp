#include "xp2/GameCore/AI/PlayerIsReligionFounderRequirement.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20f00b0
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> PlayerIsReligionFounderRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20f00b0: xor    eax,eax
    0x20f00b2: ret
    */
    xp2::unimplemented(0x20f00b0);
}

// XP2 pending 0x20f00c0
bool PlayerIsReligionFounderRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20f00c0: push   rbp
    0x20f00c1: push   r14
    0x20f00c3: push   rbx
    0x20f00c4: mov    rbx,rsi
    0x20f00c7: cmp    DWORD PTR [rbx+0x48],0xffffffff
    0x20f00cb: je     20f0100
    0x20f00cd: mov    rdi,QWORD PTR [rbx+0x80]
    0x20f00d4: test   rdi,rdi
    0x20f00d7: je     20f0104
    0x20f00d9: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x20f00de: mov    r14,rax
    0x20f00e1: mov    ebp,DWORD PTR [rbx+0x48]
    0x20f00e4: mov    rdi,QWORD PTR [rbx+0x80]
    0x20f00eb: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20f00f0: mov    rdi,r14
    0x20f00f3: mov    esi,ebp
    0x20f00f5: mov    edx,eax
    0x20f00f7: pop    rbx
    0x20f00f8: pop    r14
    0x20f00fa: pop    rbp
    0x20f00fb: jmp    1f504a0 <GameCore::Player::Religion::IsReligionCreatedBy(GameCore::ReligionTypes, GameCore::PlayerTypes) const@plt>
    0x20f0100: mov    al,0x1
    0x20f0102: jmp    20f0106
    0x20f0104: xor    eax,eax
    0x20f0106: pop    rbx
    0x20f0107: pop    r14
    0x20f0109: pop    rbp
    0x20f010a: ret
    */
    xp2::unimplemented(0x20f00c0);
}

} // namespace xp2::GameCore::AI
