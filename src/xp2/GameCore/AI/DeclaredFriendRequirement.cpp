#include "xp2/GameCore/AI/DeclaredFriendRequirement.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20ef2c0
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> DeclaredFriendRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20ef2c0: xor    eax,eax
    0x20ef2c2: ret
    */
    xp2::unimplemented(0x20ef2c0);
}

// XP2 pending 0x20ef2d0
bool DeclaredFriendRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20ef2d0: push   rbx
    0x20ef2d1: mov    rbx,rsi
    0x20ef2d4: mov    rdi,QWORD PTR [rbx+0x80]
    0x20ef2db: test   rdi,rdi
    0x20ef2de: je     20ef2f7
    0x20ef2e0: cmp    DWORD PTR [rbx+0x40],0xffffffff
    0x20ef2e4: je     20ef2f7
    0x20ef2e6: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x20ef2eb: mov    esi,DWORD PTR [rbx+0x40]
    0x20ef2ee: mov    rdi,rax
    0x20ef2f1: pop    rbx
    0x20ef2f2: jmp    1fb96e8 <GameCore::Player::Diplomacy::HasDeclaredFriendship(GameCore::PlayerTypes) const@plt>
    0x20ef2f7: xor    eax,eax
    0x20ef2f9: pop    rbx
    0x20ef2fa: ret
    */
    xp2::unimplemented(0x20ef2d0);
}

} // namespace xp2::GameCore::AI
