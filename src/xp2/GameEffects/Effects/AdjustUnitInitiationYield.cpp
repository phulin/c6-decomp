#include "xp2/GameEffects/Effects/AdjustUnitInitiationYield.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2359310
const char * AdjustUnitInitiationYield::GetTypeName() {
    /* XP2 assembly
    0x2359310: lea    rax,[rip+0xb3fe21]        # 2e99138 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3a08>
    0x2359317: ret
    */
    xp2::unimplemented(0x2359310);
}

// XP2 pending 0x2359320
void AdjustUnitInitiationYield::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2359320: ret
    */
    xp2::unimplemented(0x2359320);
}

// XP2 pending 0x2433240
// XP2 pending 0x2433270
AdjustUnitInitiationYield::~AdjustUnitInitiationYield() {
    /* XP2 assembly
    0x2433240: push   rbx
    0x2433241: mov    rbx,rdi
    0x2433244: mov    rax,QWORD PTR [rip+0x16dc9ad]        # 3b0fbf8 <vtable for GameEffects::Effects::AdjustUnitInitiationYield+0xcc300>
    0x243324b: add    rax,0x10
    0x243324f: mov    QWORD PTR [rbx],rax
    0x2433252: lea    rdi,[rbx+0x10]
    0x2433256: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x243325b: mov    rdi,rbx
    0x243325e: pop    rbx
    0x243325f: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    /* XP2 assembly
    0x2433270: push   rbx
    0x2433271: mov    rbx,rdi
    0x2433274: call   1e66ce0 <GameEffects::Effects::AdjustUnitInitiationYield::~AdjustUnitInitiationYield()@plt>
    0x2433279: mov    rdi,rbx
    0x243327c: pop    rbx
    0x243327d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2433240);
}

// XP2 pending 0x24bfe00
AdjustUnitInitiationYield::AdjustUnitInitiationYield() {
    /* XP2 assembly
    0x24bfe00: push   rbx
    0x24bfe01: mov    rbx,rdi
    0x24bfe04: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24bfe09: mov    rax,QWORD PTR [rip+0x164fde8]        # 3b0fbf8 <vtable for GameEffects::Effects::AdjustUnitInitiationYield+0xcc300>
    0x24bfe10: add    rax,0x10
    0x24bfe14: mov    QWORD PTR [rbx],rax
    0x24bfe17: xorps  xmm0,xmm0
    0x24bfe1a: movups XMMWORD PTR [rbx+0x10],xmm0
    0x24bfe1e: pop    rbx
    0x24bfe1f: ret
    */
    xp2::unimplemented(0x24bfe00);
}

} // namespace xp2::GameEffects::Effects
