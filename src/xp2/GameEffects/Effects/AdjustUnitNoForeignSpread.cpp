#include "xp2/GameEffects/Effects/AdjustUnitNoForeignSpread.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2359c30
const char * AdjustUnitNoForeignSpread::GetTypeName() {
    /* XP2 assembly
    0x2359c30: lea    rax,[rip+0xab9295]        # 2e12ecc <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x141c>
    0x2359c37: ret
    */
    xp2::unimplemented(0x2359c30);
}

// XP2 pending 0x2359c40
void AdjustUnitNoForeignSpread::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2359c40: ret
    */
    xp2::unimplemented(0x2359c40);
}

// XP2 pending 0x24333e0
// XP2 pending 0x2433410
AdjustUnitNoForeignSpread::~AdjustUnitNoForeignSpread() {
    /* XP2 assembly
    0x24333e0: push   rbx
    0x24333e1: mov    rbx,rdi
    0x24333e4: mov    rax,QWORD PTR [rip+0x16df8fd]        # 3b12ce8 <vtable for GameEffects::Effects::AdjustUnitNoForeignSpread+0xcedb0>
    0x24333eb: add    rax,0x10
    0x24333ef: mov    QWORD PTR [rbx],rax
    0x24333f2: lea    rdi,[rbx+0x10]
    0x24333f6: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x24333fb: mov    rdi,rbx
    0x24333fe: pop    rbx
    0x24333ff: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    /* XP2 assembly
    0x2433410: push   rbx
    0x2433411: mov    rbx,rdi
    0x2433414: call   1f54860 <GameEffects::Effects::AdjustUnitNoForeignSpread::~AdjustUnitNoForeignSpread()@plt>
    0x2433419: mov    rdi,rbx
    0x243341c: pop    rbx
    0x243341d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24333e0);
}

// XP2 pending 0x24c33c0
AdjustUnitNoForeignSpread::AdjustUnitNoForeignSpread() {
    /* XP2 assembly
    0x24c33c0: push   rbx
    0x24c33c1: mov    rbx,rdi
    0x24c33c4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24c33c9: mov    rax,QWORD PTR [rip+0x164f918]        # 3b12ce8 <vtable for GameEffects::Effects::AdjustUnitNoForeignSpread+0xcedb0>
    0x24c33d0: add    rax,0x10
    0x24c33d4: mov    QWORD PTR [rbx],rax
    0x24c33d7: xorps  xmm0,xmm0
    0x24c33da: movups XMMWORD PTR [rbx+0x10],xmm0
    0x24c33de: pop    rbx
    0x24c33df: ret
    */
    xp2::unimplemented(0x24c33c0);
}

} // namespace xp2::GameEffects::Effects
