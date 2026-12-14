#include "xp2/GameEffects/Effects/AdjustAllProjectsProduction.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2344c00
const char * AdjustAllProjectsProduction::GetTypeName() {
    /* XP2 assembly
    0x2344c00: lea    rax,[rip+0xb52608]        # 2e9720f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1adf>
    0x2344c07: ret
    */
    xp2::unimplemented(0x2344c00);
}

// XP2 pending 0x2344c10
void AdjustAllProjectsProduction::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2344c10: ret
    */
    xp2::unimplemented(0x2344c10);
}

// XP2 pending 0x2430ff0
AdjustAllProjectsProduction::~AdjustAllProjectsProduction() {
    /* XP2 assembly
    0x2430ff0: push   rbx
    0x2430ff1: mov    rbx,rdi
    0x2430ff4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2430ff9: mov    rdi,rbx
    0x2430ffc: pop    rbx
    0x2430ffd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2430ff0);
}

// XP2 pending 0x246d5d0
AdjustAllProjectsProduction::AdjustAllProjectsProduction() {
    /* XP2 assembly
    0x246d5d0: push   rbx
    0x246d5d1: mov    rbx,rdi
    0x246d5d4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x246d5d9: mov    rax,QWORD PTR [rip+0x16a3498]        # 3b10a78 <vtable for GameEffects::Effects::AdjustAllProjectsProduction+0xd68a0>
    0x246d5e0: add    rax,0x10
    0x246d5e4: mov    QWORD PTR [rbx],rax
    0x246d5e7: pop    rbx
    0x246d5e8: ret
    */
    xp2::unimplemented(0x246d5d0);
}

} // namespace xp2::GameEffects::Effects
