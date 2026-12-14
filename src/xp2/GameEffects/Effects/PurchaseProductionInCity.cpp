#include "xp2/GameEffects/Effects/PurchaseProductionInCity.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2370f10
const char * PurchaseProductionInCity::GetTypeName() {
    /* XP2 assembly
    0x2370f10: lea    rax,[rip+0xb2a904]        # 2e9b81b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x60eb>
    0x2370f17: ret
    */
    xp2::unimplemented(0x2370f10);
}

// XP2 pending 0x2370f20
void PurchaseProductionInCity::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2370f20: ret
    */
    xp2::unimplemented(0x2370f20);
}

// XP2 pending 0x2434d30
PurchaseProductionInCity::~PurchaseProductionInCity() {
    /* XP2 assembly
    0x2434d30: push   rbx
    0x2434d31: mov    rbx,rdi
    0x2434d34: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434d39: mov    rdi,rbx
    0x2434d3c: pop    rbx
    0x2434d3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2434d30);
}

// XP2 pending 0x24f9c10
PurchaseProductionInCity::PurchaseProductionInCity() {
    /* XP2 assembly
    0x24f9c10: push   rbx
    0x24f9c11: mov    rbx,rdi
    0x24f9c14: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24f9c19: mov    rax,QWORD PTR [rip+0x16275b0]        # 3b211d0 <vtable for GameEffects::Effects::PurchaseProductionInCity+0xd6a68>
    0x24f9c20: add    rax,0x10
    0x24f9c24: mov    QWORD PTR [rbx],rax
    0x24f9c27: pop    rbx
    0x24f9c28: ret
    */
    xp2::unimplemented(0x24f9c10);
}

} // namespace xp2::GameEffects::Effects
