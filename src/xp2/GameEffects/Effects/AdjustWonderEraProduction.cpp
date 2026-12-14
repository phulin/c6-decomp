#include "xp2/GameEffects/Effects/AdjustWonderEraProduction.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x235c700
const char * AdjustWonderEraProduction::GetTypeName() {
    /* XP2 assembly
    0x235c700: lea    rax,[rip+0xb3cf9d]        # 2e996a4 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3f74>
    0x235c707: ret
    */
    xp2::unimplemented(0x235c700);
}

// XP2 pending 0x235c710
void AdjustWonderEraProduction::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x235c710: ret
    */
    xp2::unimplemented(0x235c710);
}

// XP2 pending 0x24338c0
AdjustWonderEraProduction::~AdjustWonderEraProduction() {
    /* XP2 assembly
    0x24338c0: push   rbx
    0x24338c1: mov    rbx,rdi
    0x24338c4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24338c9: mov    rdi,rbx
    0x24338cc: pop    rbx
    0x24338cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24338c0);
}

// XP2 pending 0x24cd660
AdjustWonderEraProduction::AdjustWonderEraProduction() {
    /* XP2 assembly
    0x24cd660: push   rbx
    0x24cd661: mov    rbx,rdi
    0x24cd664: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24cd669: mov    rax,QWORD PTR [rip+0x1643cb8]        # 3b11328 <vtable for GameEffects::Effects::AdjustWonderEraProduction+0xcc140>
    0x24cd670: add    rax,0x10
    0x24cd674: mov    QWORD PTR [rbx],rax
    0x24cd677: pop    rbx
    0x24cd678: ret
    */
    xp2::unimplemented(0x24cd660);
}

} // namespace xp2::GameEffects::Effects
