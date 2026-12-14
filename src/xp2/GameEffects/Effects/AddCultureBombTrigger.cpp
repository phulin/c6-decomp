#include "xp2/GameEffects/Effects/AddCultureBombTrigger.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23439e0
const char * AddCultureBombTrigger::GetTypeName() {
    /* XP2 assembly
    0x23439e0: lea    rax,[rip+0xb53684]        # 2e9706b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x193b>
    0x23439e7: ret
    */
    xp2::unimplemented(0x23439e0);
}

// XP2 pending 0x23439f0
void AddCultureBombTrigger::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23439f0: ret
    */
    xp2::unimplemented(0x23439f0);
}

// XP2 pending 0x2430e50
AddCultureBombTrigger::~AddCultureBombTrigger() {
    /* XP2 assembly
    0x2430e50: push   rbx
    0x2430e51: mov    rbx,rdi
    0x2430e54: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2430e59: mov    rdi,rbx
    0x2430e5c: pop    rbx
    0x2430e5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2430e50);
}

// XP2 pending 0x2468ff0
AddCultureBombTrigger::AddCultureBombTrigger() {
    /* XP2 assembly
    0x2468ff0: push   rbx
    0x2468ff1: mov    rbx,rdi
    0x2468ff4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2468ff9: mov    rax,QWORD PTR [rip+0x16a2b88]        # 3b0bb88 <vtable for GameEffects::Effects::AddCultureBombTrigger+0xd21f0>
    0x2469000: add    rax,0x10
    0x2469004: mov    QWORD PTR [rbx],rax
    0x2469007: pop    rbx
    0x2469008: ret
    */
    xp2::unimplemented(0x2468ff0);
}

} // namespace xp2::GameEffects::Effects
