#include "xp2/GameEffects/Effects/AdjustUnitBypassCombatUnit.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2355950
const char * AdjustUnitBypassCombatUnit::GetTypeName() {
    /* XP2 assembly
    0x2355950: lea    rax,[rip+0xb43142]        # 2e98a99 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3369>
    0x2355957: ret
    */
    xp2::unimplemented(0x2355950);
}

// XP2 pending 0x2355960
void AdjustUnitBypassCombatUnit::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2355960: ret
    */
    xp2::unimplemented(0x2355960);
}

// XP2 pending 0x2432c60
AdjustUnitBypassCombatUnit::~AdjustUnitBypassCombatUnit() {
    /* XP2 assembly
    0x2432c60: push   rbx
    0x2432c61: mov    rbx,rdi
    0x2432c64: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432c69: mov    rdi,rbx
    0x2432c6c: pop    rbx
    0x2432c6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2432c60);
}

// XP2 pending 0x24b2160
AdjustUnitBypassCombatUnit::AdjustUnitBypassCombatUnit() {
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
    xp2::unimplemented(0x24b2160);
}

} // namespace xp2::GameEffects::Effects
