#include "xp2/GameCore/AI/CityHasGovernorRequirement.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20eebb0
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> CityHasGovernorRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20eebb0: xor    eax,eax
    0x20eebb2: ret
    */
    xp2::unimplemented(0x20eebb0);
}

// XP2 pending 0x20eebc0
bool CityHasGovernorRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20eebc0: push   rbx
    0x20eebc1: mov    rbx,rsi
    0x20eebc4: mov    rdi,QWORD PTR [rbx+0x70]
    0x20eebc8: test   rdi,rdi
    0x20eebcb: je     20eebf5
    0x20eebcd: mov    al,0x1
    0x20eebcf: cmp    DWORD PTR [rbx+0x24],0xffffffff
    0x20eebd3: jne    20eebf7
    0x20eebd5: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x20eebda: mov    edi,eax
    0x20eebdc: call   1fa9db0 <GameCore::Player::Governors::Get(GameCore::PlayerTypes)@plt>
    0x20eebe1: mov    rsi,QWORD PTR [rbx+0x70]
    0x20eebe5: mov    rdi,rax
    0x20eebe8: call   1f9e3c0 <GameCore::Player::Governors::GetAssignedGovernor(GameCore::City::Instance const*) const@plt>
    0x20eebed: test   rax,rax
    0x20eebf0: setne  al
    0x20eebf3: jmp    20eebf7
    0x20eebf5: xor    eax,eax
    0x20eebf7: pop    rbx
    0x20eebf8: ret
    */
    xp2::unimplemented(0x20eebc0);
}

} // namespace xp2::GameCore::AI
