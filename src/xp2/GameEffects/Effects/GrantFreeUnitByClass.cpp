#include "xp2/GameEffects/Effects/GrantFreeUnitByClass.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x236aff0
const char * GrantFreeUnitByClass::GetTypeName() {
    /* XP2 assembly
    0x236aff0: lea    rax,[rip+0xb2ff55]        # 2e9af4c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x581c>
    0x236aff7: ret
    */
    xp2::unimplemented(0x236aff0);
}

// XP2 pending 0x236b000
void GrantFreeUnitByClass::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236b000: ret
    */
    xp2::unimplemented(0x236b000);
}

// XP2 pending 0x2434550
GrantFreeUnitByClass::~GrantFreeUnitByClass() {
    /* XP2 assembly
    0x2434550: push   rbx
    0x2434551: mov    rbx,rdi
    0x2434554: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434559: mov    rdi,rbx
    0x243455c: pop    rbx
    0x243455d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2434550);
}

// XP2 pending 0x24e75b0
GrantFreeUnitByClass::GrantFreeUnitByClass() {
    /* XP2 assembly
    0x24e75b0: push   rbx
    0x24e75b1: mov    rbx,rdi
    0x24e75b4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24e75b9: mov    rax,QWORD PTR [rip+0x162bc40]        # 3b13200 <vtable for GameEffects::Effects::GrantFreeUnitByClass+0xcac68>
    0x24e75c0: add    rax,0x10
    0x24e75c4: mov    QWORD PTR [rbx],rax
    0x24e75c7: pop    rbx
    0x24e75c8: ret
    */
    xp2::unimplemented(0x24e75b0);
}

} // namespace xp2::GameEffects::Effects
