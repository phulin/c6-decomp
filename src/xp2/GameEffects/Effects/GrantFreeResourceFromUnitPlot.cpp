#include "xp2/GameEffects/Effects/GrantFreeResourceFromUnitPlot.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x236aca0
const char * GrantFreeResourceFromUnitPlot::GetTypeName() {
    /* XP2 assembly
    0x236aca0: lea    rax,[rip+0xb30258]        # 2e9aeff <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x57cf>
    0x236aca7: ret
    */
    xp2::unimplemented(0x236aca0);
}

// XP2 pending 0x236acb0
void GrantFreeResourceFromUnitPlot::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236acb0: ret
    */
    xp2::unimplemented(0x236acb0);
}

// XP2 pending 0x24344f0
GrantFreeResourceFromUnitPlot::~GrantFreeResourceFromUnitPlot() {
    /* XP2 assembly
    0x24344f0: push   rbx
    0x24344f1: mov    rbx,rdi
    0x24344f4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24344f9: mov    rdi,rbx
    0x24344fc: pop    rbx
    0x24344fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24344f0);
}

// XP2 pending 0x24e6590
GrantFreeResourceFromUnitPlot::GrantFreeResourceFromUnitPlot() {
    /* XP2 assembly
    0x24e6590: push   rbx
    0x24e6591: mov    rbx,rdi
    0x24e6594: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24e6599: mov    rax,QWORD PTR [rip+0x162d260]        # 3b13800 <vtable for GameEffects::Effects::GrantFreeResourceFromUnitPlot+0xcb448>
    0x24e65a0: add    rax,0x10
    0x24e65a4: mov    QWORD PTR [rbx],rax
    0x24e65a7: pop    rbx
    0x24e65a8: ret
    */
    xp2::unimplemented(0x24e6590);
}

} // namespace xp2::GameEffects::Effects
