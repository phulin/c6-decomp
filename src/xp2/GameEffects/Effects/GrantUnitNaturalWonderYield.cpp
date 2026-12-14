#include "xp2/GameEffects/Effects/GrantUnitNaturalWonderYield.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x236e390
const char * GrantUnitNaturalWonderYield::GetTypeName() {
    /* XP2 assembly
    0x236e390: lea    rax,[rip+0xb2cfb9]        # 2e9b350 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5c20>
    0x236e397: ret
    */
    xp2::unimplemented(0x236e390);
}

// XP2 pending 0x236e3a0
void GrantUnitNaturalWonderYield::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236e3a0: ret
    */
    xp2::unimplemented(0x236e3a0);
}

// XP2 pending 0x24349b0
GrantUnitNaturalWonderYield::~GrantUnitNaturalWonderYield() {
    /* XP2 assembly
    0x24349b0: push   rbx
    0x24349b1: mov    rbx,rdi
    0x24349b4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24349b9: mov    rdi,rbx
    0x24349bc: pop    rbx
    0x24349bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24349b0);
}

// XP2 pending 0x24f0fd0
GrantUnitNaturalWonderYield::GrantUnitNaturalWonderYield() {
    /* XP2 assembly
    0x24f0fd0: push   rbx
    0x24f0fd1: mov    rbx,rdi
    0x24f0fd4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24f0fd9: mov    rax,QWORD PTR [rip+0x162a160]        # 3b1b140 <vtable for GameEffects::Effects::GrantUnitNaturalWonderYield+0xd1a98>
    0x24f0fe0: add    rax,0x10
    0x24f0fe4: mov    QWORD PTR [rbx],rax
    0x24f0fe7: pop    rbx
    0x24f0fe8: ret
    */
    xp2::unimplemented(0x24f0fd0);
}

} // namespace xp2::GameEffects::Effects
