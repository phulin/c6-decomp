#include "xp2/GameEffects/Effects/GrantUnitFeatureYield.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x236dd80
const char * GrantUnitFeatureYield::GetTypeName() {
    /* XP2 assembly
    0x236dd80: lea    rax,[rip+0xb2d534]        # 2e9b2bb <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5b8b>
    0x236dd87: ret
    */
    xp2::unimplemented(0x236dd80);
}

// XP2 pending 0x236dd90
void GrantUnitFeatureYield::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236dd90: ret
    */
    xp2::unimplemented(0x236dd90);
}

// XP2 pending 0x2434970
GrantUnitFeatureYield::~GrantUnitFeatureYield() {
    /* XP2 assembly
    0x2434970: push   rbx
    0x2434971: mov    rbx,rdi
    0x2434974: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434979: mov    rdi,rbx
    0x243497c: pop    rbx
    0x243497d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2434970);
}

// XP2 pending 0x24f0510
GrantUnitFeatureYield::GrantUnitFeatureYield() {
    /* XP2 assembly
    0x24f0510: push   rbx
    0x24f0511: mov    rbx,rdi
    0x24f0514: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24f0519: mov    rax,QWORD PTR [rip+0x1616720]        # 3b06c40 <vtable for GameEffects::Effects::GrantUnitFeatureYield+0xbd6d8>
    0x24f0520: add    rax,0x10
    0x24f0524: mov    QWORD PTR [rbx],rax
    0x24f0527: pop    rbx
    0x24f0528: ret
    */
    xp2::unimplemented(0x24f0510);
}

} // namespace xp2::GameEffects::Effects
