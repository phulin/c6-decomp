#include "GameEffects/Effects/Ranged.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2355970
bool AdjustUnitBypassCombatUnit::Initialize(std::optional<bool> bypass) {
    enabled = bypass.value_or(false);
    return true;
}

// Linux XP2 RVA 0x23559e0
bool AdjustUnitBypassCombatUnit::Apply(Simulation::RangedOperations::Unit& unit) const {
    Simulation::RangedOperations::SetBypassCombatUnits(unit, enabled != 0);
    return true;
}

// Linux XP2 RVA 0x2355a10
bool AdjustUnitBypassCombatUnit::Remove(Simulation::RangedOperations::Unit& unit) const {
    Simulation::RangedOperations::SetBypassCombatUnits(unit, enabled == 0);
    return true;
}

// Linux XP2 RVA 0x23d7e70
bool AdjustUnitFightWhileEmbarked::Initialize(std::optional<bool> can_fight) {
    enabled = can_fight.value_or(false);
    return true;
}

// Linux XP2 RVA 0x23d7ee0
bool AdjustUnitFightWhileEmbarked::Apply(Simulation::RangedOperations::Unit& unit) const {
    Simulation::RangedOperations::SetFightWhileEmbarked(unit, enabled != 0);
    return true;
}

// Linux XP2 RVA 0x23d7f10
bool AdjustUnitFightWhileEmbarked::Remove(Simulation::RangedOperations::Unit& unit) const {
    Simulation::RangedOperations::SetFightWhileEmbarked(unit, enabled == 0);
    return true;
}

// Linux XP2 RVA 0x2355950
const char* AdjustUnitBypassCombatUnit::GetTypeName() { return "EFFECT_ADJUST_UNIT_BYPASS_COMBAT_UNIT"; }

// Linux XP2 RVA 0x2355960
void AdjustUnitBypassCombatUnit::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24b2160
void AdjustUnitBypassCombatUnit::Construct() {
    /* XP2 assembly
    0x24b2160: push   rbx
    0x24b2161: mov    rbx,rdi
    0x24b2164: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24b2169: mov    rax,QWORD PTR [rip+0x165b9a8]        # 3b0db18 <vtable for GameEffects::Effects::AdjustUnitBypassCombatUnit+0xcbbc0>
    0x24b2170: add    rax,0x10
    0x24b2174: mov    QWORD PTR [rbx],rax
    0x24b2177: pop    rbx
    0x24b2178: ret
    */
    ::xp2::unimplemented(0x24b2160);
}

// Linux XP2 RVA 0x23d7e50
const char* AdjustUnitFightWhileEmbarked::GetTypeName() { return "EFFECT_ADJUST_UNIT_FIGHT_WHILE_EMBARKED"; }

// Linux XP2 RVA 0x23d7e60
void AdjustUnitFightWhileEmbarked::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2612de0
void AdjustUnitFightWhileEmbarked::Construct() {
    /* XP2 assembly
    0x2612de0: push   rbx
    0x2612de1: mov    rbx,rdi
    0x2612de4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x2612de9: mov    rax,QWORD PTR [rip+0x150a720]        # 3b1d510 <vtable for GameEffects::Effects::AdjustUnitFightWhileEmbarked+0xbff88>
    0x2612df0: add    rax,0x10
    0x2612df4: mov    QWORD PTR [rbx],rax
    0x2612df7: pop    rbx
    0x2612df8: ret
    */
    ::xp2::unimplemented(0x2612de0);
}

} // namespace GameEffects::Effects
