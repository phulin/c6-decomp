#include "xp2/GameEffects/Effects/AdjustUnitSpreadCharges.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x235b560
const char * AdjustUnitSpreadCharges::GetTypeName() {
    /* XP2 assembly
    0x235b560: lea    rax,[rip+0xb3df02]        # 2e99469 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3d39>
    0x235b567: ret
    */
    xp2::unimplemented(0x235b560);
}

// XP2 pending 0x235b570
void AdjustUnitSpreadCharges::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x235b570: ret
    */
    xp2::unimplemented(0x235b570);
}

// XP2 pending 0x24336e0
// XP2 pending 0x2433710
AdjustUnitSpreadCharges::~AdjustUnitSpreadCharges() {
    /* XP2 assembly
    0x24336e0: push   rbx
    0x24336e1: mov    rbx,rdi
    0x24336e4: mov    rax,QWORD PTR [rip+0x16e0855]        # 3b13f40 <vtable for GameEffects::Effects::AdjustUnitSpreadCharges+0xcf4d8>
    0x24336eb: add    rax,0x10
    0x24336ef: mov    QWORD PTR [rbx],rax
    0x24336f2: lea    rdi,[rbx+0x10]
    0x24336f6: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x24336fb: mov    rdi,rbx
    0x24336fe: pop    rbx
    0x24336ff: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    /* XP2 assembly
    0x2433710: push   rbx
    0x2433711: mov    rbx,rdi
    0x2433714: call   1e87ab0 <GameEffects::Effects::AdjustUnitSpreadCharges::~AdjustUnitSpreadCharges()@plt>
    0x2433719: mov    rdi,rbx
    0x243371c: pop    rbx
    0x243371d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24336e0);
}

// XP2 pending 0x24c95b0
AdjustUnitSpreadCharges::AdjustUnitSpreadCharges() {
    /* XP2 assembly
    0x24c95b0: push   rbx
    0x24c95b1: mov    rbx,rdi
    0x24c95b4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24c95b9: mov    rax,QWORD PTR [rip+0x164a980]        # 3b13f40 <vtable for GameEffects::Effects::AdjustUnitSpreadCharges+0xcf4d8>
    0x24c95c0: add    rax,0x10
    0x24c95c4: mov    QWORD PTR [rbx],rax
    0x24c95c7: xorps  xmm0,xmm0
    0x24c95ca: movups XMMWORD PTR [rbx+0x10],xmm0
    0x24c95ce: pop    rbx
    0x24c95cf: ret
    */
    xp2::unimplemented(0x24c95b0);
}

} // namespace xp2::GameEffects::Effects
