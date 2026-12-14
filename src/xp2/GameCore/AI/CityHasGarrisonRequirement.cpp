#include "xp2/GameCore/AI/CityHasGarrisonRequirement.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20eeb80
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> CityHasGarrisonRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20eeb80: xor    eax,eax
    0x20eeb82: ret
    */
    xp2::unimplemented(0x20eeb80);
}

// XP2 pending 0x20eeb90
bool CityHasGarrisonRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20eeb90: push   rax
    0x20eeb91: mov    rdi,QWORD PTR [rsi+0x70]
    0x20eeb95: test   rdi,rdi
    0x20eeb98: je     20eeba7
    0x20eeb9a: call   1fb9540 <GameCore::City::Instance::GetPopulation() const@plt>
    0x20eeb9f: cmp    eax,0x8
    0x20eeba2: setg   al
    0x20eeba5: jmp    20eeba9
    0x20eeba7: xor    eax,eax
    0x20eeba9: pop    rcx
    0x20eebaa: ret
    */
    xp2::unimplemented(0x20eeb90);
}

} // namespace xp2::GameCore::AI
