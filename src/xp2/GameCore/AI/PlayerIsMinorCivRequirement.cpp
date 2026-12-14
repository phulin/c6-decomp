#include "xp2/GameCore/AI/PlayerIsMinorCivRequirement.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20f0070
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> PlayerIsMinorCivRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20f0070: xor    eax,eax
    0x20f0072: ret
    */
    xp2::unimplemented(0x20f0070);
}

// XP2 pending 0x20f0080
bool PlayerIsMinorCivRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20f0080: push   rbx
    0x20f0081: mov    rbx,rsi
    0x20f0084: mov    rdi,QWORD PTR [rbx+0x80]
    0x20f008b: test   rdi,rdi
    0x20f008e: je     20f0099
    0x20f0090: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x20f0095: test   al,al
    0x20f0097: je     20f009d
    0x20f0099: xor    eax,eax
    0x20f009b: jmp    20f00ab
    0x20f009d: mov    rdi,QWORD PTR [rbx+0x80]
    0x20f00a4: call   1f6ea20 <GameCore::Player::Instance::IsBarbarian() const@plt>
    0x20f00a9: xor    al,0x1
    0x20f00ab: pop    rbx
    0x20f00ac: ret
    */
    xp2::unimplemented(0x20f0080);
}

} // namespace xp2::GameCore::AI
