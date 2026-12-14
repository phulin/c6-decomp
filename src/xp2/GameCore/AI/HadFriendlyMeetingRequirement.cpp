#include "xp2/GameCore/AI/HadFriendlyMeetingRequirement.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20ef300
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> HadFriendlyMeetingRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20ef300: xor    eax,eax
    0x20ef302: ret
    */
    xp2::unimplemented(0x20ef300);
}

// XP2 pending 0x20ef310
bool HadFriendlyMeetingRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20ef310: push   rbx
    0x20ef311: mov    rbx,rsi
    0x20ef314: mov    rdi,QWORD PTR [rbx+0x80]
    0x20ef31b: test   rdi,rdi
    0x20ef31e: je     20ef337
    0x20ef320: cmp    DWORD PTR [rbx+0x40],0xffffffff
    0x20ef324: je     20ef337
    0x20ef326: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x20ef32b: mov    esi,DWORD PTR [rbx+0x40]
    0x20ef32e: mov    rdi,rax
    0x20ef331: pop    rbx
    0x20ef332: jmp    1ef8140 <GameCore::Player::Diplomacy::HadFriendlyMeeting(GameCore::PlayerTypes) const@plt>
    0x20ef337: xor    eax,eax
    0x20ef339: pop    rbx
    0x20ef33a: ret
    */
    xp2::unimplemented(0x20ef310);
}

} // namespace xp2::GameCore::AI
