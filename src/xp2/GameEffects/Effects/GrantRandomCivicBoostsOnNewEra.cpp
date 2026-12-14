#include "xp2/GameEffects/Effects/GrantRandomCivicBoostsOnNewEra.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x236cb10
const char * GrantRandomCivicBoostsOnNewEra::GetTypeName() {
    /* XP2 assembly
    0x236cb10: lea    rax,[rip+0xb2e691]        # 2e9b1a8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5a78>
    0x236cb17: ret
    */
    xp2::unimplemented(0x236cb10);
}

// XP2 pending 0x236cb20
void GrantRandomCivicBoostsOnNewEra::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236cb20: ret
    */
    xp2::unimplemented(0x236cb20);
}

// XP2 pending 0x2434800
GrantRandomCivicBoostsOnNewEra::~GrantRandomCivicBoostsOnNewEra() {
    /* XP2 assembly
    0x2434800: push   rbx
    0x2434801: mov    rbx,rdi
    0x2434804: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434809: mov    rdi,rbx
    0x243480c: pop    rbx
    0x243480d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2434800);
}

// XP2 pending 0x24ed9c0
GrantRandomCivicBoostsOnNewEra::GrantRandomCivicBoostsOnNewEra() {
    /* XP2 assembly
    0x24ed9c0: push   rbx
    0x24ed9c1: mov    rbx,rdi
    0x24ed9c4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24ed9c9: mov    rax,QWORD PTR [rip+0x1620250]        # 3b0dc20 <vtable for GameEffects::Effects::GrantRandomCivicBoostsOnNewEra+0xc4b98>
    0x24ed9d0: add    rax,0x10
    0x24ed9d4: mov    QWORD PTR [rbx],rax
    0x24ed9d7: pop    rbx
    0x24ed9d8: ret
    */
    xp2::unimplemented(0x24ed9c0);
}

} // namespace xp2::GameEffects::Effects
