#include "xp2/GameEffects/Effects/AdjustUnitSeeHidden.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x235b220
const char * AdjustUnitSeeHidden::GetTypeName() {
    /* XP2 assembly
    0x235b220: lea    rax,[rip+0xb3e1ec]        # 2e99413 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3ce3>
    0x235b227: ret
    */
    xp2::unimplemented(0x235b220);
}

// XP2 pending 0x235b230
void AdjustUnitSeeHidden::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x235b230: ret
    */
    xp2::unimplemented(0x235b230);
}

// XP2 pending 0x2433660
AdjustUnitSeeHidden::~AdjustUnitSeeHidden() {
    /* XP2 assembly
    0x2433660: push   rbx
    0x2433661: mov    rbx,rdi
    0x2433664: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2433669: mov    rdi,rbx
    0x243366c: pop    rbx
    0x243366d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2433660);
}

// XP2 pending 0x24c8030
AdjustUnitSeeHidden::AdjustUnitSeeHidden() {
    /* XP2 assembly
    0x24c8030: push   rbx
    0x24c8031: mov    rbx,rdi
    0x24c8034: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24c8039: mov    rax,QWORD PTR [rip+0x1655058]        # 3b1d098 <vtable for GameEffects::Effects::AdjustUnitSeeHidden+0xd88b0>
    0x24c8040: add    rax,0x10
    0x24c8044: mov    QWORD PTR [rbx],rax
    0x24c8047: pop    rbx
    0x24c8048: ret
    */
    xp2::unimplemented(0x24c8030);
}

} // namespace xp2::GameEffects::Effects
