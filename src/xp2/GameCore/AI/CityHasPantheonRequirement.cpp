#include "xp2/GameCore/AI/CityHasPantheonRequirement.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20eefd0
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> CityHasPantheonRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20eefd0: xor    eax,eax
    0x20eefd2: ret
    */
    xp2::unimplemented(0x20eefd0);
}

// XP2 pending 0x20eefe0
bool CityHasPantheonRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20eefe0: push   rbp
    0x20eefe1: push   rbx
    0x20eefe2: push   rax
    0x20eefe3: mov    rbx,rsi
    0x20eefe6: mov    rdi,QWORD PTR [rbx+0x70]
    0x20eefea: test   rdi,rdi
    0x20eefed: je     20ef013
    0x20eefef: cmp    QWORD PTR [rbx+0x80],0x0
    0x20eeff7: je     20ef013
    0x20eeff9: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x20eeffe: mov    ebp,eax
    0x20ef000: mov    rdi,QWORD PTR [rbx+0x80]
    0x20ef007: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20ef00c: cmp    ebp,eax
    0x20ef00e: sete   al
    0x20ef011: jmp    20ef015
    0x20ef013: xor    eax,eax
    0x20ef015: add    rsp,0x8
    0x20ef019: pop    rbx
    0x20ef01a: pop    rbp
    0x20ef01b: ret
    */
    xp2::unimplemented(0x20eefe0);
}

} // namespace xp2::GameCore::AI
