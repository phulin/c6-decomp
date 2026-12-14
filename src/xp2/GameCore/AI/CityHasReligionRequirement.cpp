#include "xp2/GameCore/AI/CityHasReligionRequirement.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20ef020
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> CityHasReligionRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20ef020: xor    eax,eax
    0x20ef022: ret
    */
    xp2::unimplemented(0x20ef020);
}

// XP2 pending 0x20ef030
bool CityHasReligionRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20ef030: push   rbp
    0x20ef031: push   rbx
    0x20ef032: push   rax
    0x20ef033: mov    rbx,rsi
    0x20ef036: mov    rdi,QWORD PTR [rbx+0x70]
    0x20ef03a: test   rdi,rdi
    0x20ef03d: je     20ef05a
    0x20ef03f: mov    bpl,0x1
    0x20ef042: cmp    DWORD PTR [rbx+0x48],0xffffffff
    0x20ef046: je     20ef05c
    0x20ef048: call   1f105c0 <GameCore::City::Instance::GetReligion() const@plt>
    0x20ef04d: mov    rdi,rax
    0x20ef050: call   1fb8f20 <GameCore::City::Religion::GetMajorityReligion() const@plt>
    0x20ef055: cmp    eax,DWORD PTR [rbx+0x48]
    0x20ef058: je     20ef05c
    0x20ef05a: xor    ebp,ebp
    0x20ef05c: mov    eax,ebp
    0x20ef05e: add    rsp,0x8
    0x20ef062: pop    rbx
    0x20ef063: pop    rbp
    0x20ef064: ret
    */
    xp2::unimplemented(0x20ef030);
}

} // namespace xp2::GameCore::AI
