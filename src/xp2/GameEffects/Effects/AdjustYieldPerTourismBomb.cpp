#include "xp2/GameEffects/Effects/AdjustYieldPerTourismBomb.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d89a0
const char * AdjustYieldPerTourismBomb::GetTypeName() {
    /* XP2 assembly
    0x23d89a0: lea    rax,[rip+0xacb56e]        # 2ea3f15 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe7e5>
    0x23d89a7: ret
    */
    xp2::unimplemented(0x23d89a0);
}

// XP2 pending 0x23d89b0
void AdjustYieldPerTourismBomb::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d89b0: ret
    */
    xp2::unimplemented(0x23d89b0);
}

// XP2 pending 0x2438700
AdjustYieldPerTourismBomb::~AdjustYieldPerTourismBomb() {
    /* XP2 assembly
    0x2438700: push   rbx
    0x2438701: mov    rbx,rdi
    0x2438704: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438709: mov    rdi,rbx
    0x243870c: pop    rbx
    0x243870d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2438700);
}

// XP2 pending 0x26163c0
AdjustYieldPerTourismBomb::AdjustYieldPerTourismBomb() {
    /* XP2 assembly
    0x26163c0: push   rbx
    0x26163c1: mov    rbx,rdi
    0x26163c4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x26163c9: mov    rax,QWORD PTR [rip+0x14fdc30]        # 3b14000 <vtable for GameEffects::Effects::AdjustYieldPerTourismBomb+0xb6448>
    0x26163d0: add    rax,0x10
    0x26163d4: mov    QWORD PTR [rbx],rax
    0x26163d7: pop    rbx
    0x26163d8: ret
    */
    xp2::unimplemented(0x26163c0);
}

} // namespace xp2::GameEffects::Effects
