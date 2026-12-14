#include "xp2/GameEffects/Effects/AdjustUnitNWDeferredCharges.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2359a70
const char * AdjustUnitNWDeferredCharges::GetTypeName() {
    /* XP2 assembly
    0x2359a70: lea    rax,[rip+0xb3f7b1]        # 2e99228 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3af8>
    0x2359a77: ret
    */
    xp2::unimplemented(0x2359a70);
}

// XP2 pending 0x2359a80
void AdjustUnitNWDeferredCharges::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2359a80: ret
    */
    xp2::unimplemented(0x2359a80);
}

// XP2 pending 0x2433370
// XP2 pending 0x24333a0
AdjustUnitNWDeferredCharges::~AdjustUnitNWDeferredCharges() {
    /* XP2 assembly
    0x2433370: push   rbx
    0x2433371: mov    rbx,rdi
    0x2433374: mov    rax,QWORD PTR [rip+0x16e5715]        # 3b18a90 <vtable for GameEffects::Effects::AdjustUnitNWDeferredCharges+0xd4c98>
    0x243337b: add    rax,0x10
    0x243337f: mov    QWORD PTR [rbx],rax
    0x2433382: lea    rdi,[rbx+0x10]
    0x2433386: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x243338b: mov    rdi,rbx
    0x243338e: pop    rbx
    0x243338f: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    /* XP2 assembly
    0x24333a0: push   rbx
    0x24333a1: mov    rbx,rdi
    0x24333a4: call   1f86d70 <GameEffects::Effects::AdjustUnitNWDeferredCharges::~AdjustUnitNWDeferredCharges()@plt>
    0x24333a9: mov    rdi,rbx
    0x24333ac: pop    rbx
    0x24333ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2433370);
}

// XP2 pending 0x24c2900
AdjustUnitNWDeferredCharges::AdjustUnitNWDeferredCharges() {
    /* XP2 assembly
    0x24c2900: push   rbx
    0x24c2901: mov    rbx,rdi
    0x24c2904: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24c2909: mov    rax,QWORD PTR [rip+0x1656180]        # 3b18a90 <vtable for GameEffects::Effects::AdjustUnitNWDeferredCharges+0xd4c98>
    0x24c2910: add    rax,0x10
    0x24c2914: mov    QWORD PTR [rbx],rax
    0x24c2917: xorps  xmm0,xmm0
    0x24c291a: movups XMMWORD PTR [rbx+0x10],xmm0
    0x24c291e: pop    rbx
    0x24c291f: ret
    */
    xp2::unimplemented(0x24c2900);
}

} // namespace xp2::GameEffects::Effects
