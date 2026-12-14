#include "xp2/GameEffects/Effects/AdjustWonderAdjacentNaturalWonderProduction.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d8860
const char * AdjustWonderAdjacentNaturalWonderProduction::GetTypeName() {
    /* XP2 assembly
    0x23d8860: lea    rax,[rip+0xacb676]        # 2ea3edd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe7ad>
    0x23d8867: ret
    */
    xp2::unimplemented(0x23d8860);
}

// XP2 pending 0x23d8870
void AdjustWonderAdjacentNaturalWonderProduction::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d8870: ret
    */
    xp2::unimplemented(0x23d8870);
}

// XP2 pending 0x24386e0
AdjustWonderAdjacentNaturalWonderProduction::~AdjustWonderAdjacentNaturalWonderProduction() {
    /* XP2 assembly
    0x24386e0: push   rbx
    0x24386e1: mov    rbx,rdi
    0x24386e4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24386e9: mov    rdi,rbx
    0x24386ec: pop    rbx
    0x24386ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24386e0);
}

// XP2 pending 0x2615e60
AdjustWonderAdjacentNaturalWonderProduction::AdjustWonderAdjacentNaturalWonderProduction() {
    /* XP2 assembly
    0x2615e60: push   rbx
    0x2615e61: mov    rbx,rdi
    0x2615e64: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2615e69: mov    rax,QWORD PTR [rip+0x14fff68]        # 3b15dd8 <vtable for GameEffects::Effects::AdjustWonderAdjacentNaturalWonderProduction+0xb82c0>
    0x2615e70: add    rax,0x10
    0x2615e74: mov    QWORD PTR [rbx],rax
    0x2615e77: pop    rbx
    0x2615e78: ret
    */
    xp2::unimplemented(0x2615e60);
}

} // namespace xp2::GameEffects::Effects
