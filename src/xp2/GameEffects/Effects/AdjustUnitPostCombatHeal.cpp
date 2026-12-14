#include "xp2/GameEffects/Effects/AdjustUnitPostCombatHeal.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x235a130
const char * AdjustUnitPostCombatHeal::GetTypeName() {
    /* XP2 assembly
    0x235a130: lea    rax,[rip+0xb3f20b]        # 2e99342 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3c12>
    0x235a137: ret
    */
    xp2::unimplemented(0x235a130);
}

// XP2 pending 0x235a140
void AdjustUnitPostCombatHeal::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x235a140: ret
    */
    xp2::unimplemented(0x235a140);
}

// XP2 pending 0x24334d0
AdjustUnitPostCombatHeal::~AdjustUnitPostCombatHeal() {
    /* XP2 assembly
    0x24334d0: push   rbx
    0x24334d1: mov    rbx,rdi
    0x24334d4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24334d9: mov    rdi,rbx
    0x24334dc: pop    rbx
    0x24334dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24334d0);
}

// XP2 pending 0x24c5400
AdjustUnitPostCombatHeal::AdjustUnitPostCombatHeal() {
    /* XP2 assembly
    0x24c5400: push   rbx
    0x24c5401: mov    rbx,rdi
    0x24c5404: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24c5409: mov    rax,QWORD PTR [rip+0x1646790]        # 3b0bba0 <vtable for GameEffects::Effects::AdjustUnitPostCombatHeal+0xc78a8>
    0x24c5410: add    rax,0x10
    0x24c5414: mov    QWORD PTR [rbx],rax
    0x24c5417: pop    rbx
    0x24c5418: ret
    */
    xp2::unimplemented(0x24c5400);
}

} // namespace xp2::GameEffects::Effects
