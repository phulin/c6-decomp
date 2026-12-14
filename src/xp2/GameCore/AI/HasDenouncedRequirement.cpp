#include "xp2/GameCore/AI/HasDenouncedRequirement.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20ef550
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> HasDenouncedRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20ef550: xor    eax,eax
    0x20ef552: ret
    */
    xp2::unimplemented(0x20ef550);
}

// XP2 pending 0x20ef560
bool HasDenouncedRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20ef560: push   rbx
    0x20ef561: mov    rbx,rsi
    0x20ef564: mov    rdi,QWORD PTR [rbx+0x80]
    0x20ef56b: test   rdi,rdi
    0x20ef56e: je     20ef587
    0x20ef570: cmp    DWORD PTR [rbx+0x40],0xffffffff
    0x20ef574: je     20ef587
    0x20ef576: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x20ef57b: mov    esi,DWORD PTR [rbx+0x40]
    0x20ef57e: mov    rdi,rax
    0x20ef581: pop    rbx
    0x20ef582: jmp    1ec31a0 <GameCore::Player::Diplomacy::HasDenounced(GameCore::PlayerTypes) const@plt>
    0x20ef587: xor    eax,eax
    0x20ef589: pop    rbx
    0x20ef58a: ret
    */
    xp2::unimplemented(0x20ef560);
}

} // namespace xp2::GameCore::AI
