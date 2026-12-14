#include "xp2/GameEffects/Effects/AdjustUnitEnableWallAttackWholeGamePromotionClass.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d7ca0
const char * AdjustUnitEnableWallAttackWholeGamePromotionClass::GetTypeName() {
    /* XP2 assembly
    0x23d7ca0: lea    rax,[rip+0xa3b54e]        # 2e131f5 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1745>
    0x23d7ca7: ret
    */
    xp2::unimplemented(0x23d7ca0);
}

// XP2 pending 0x23d7cb0
void AdjustUnitEnableWallAttackWholeGamePromotionClass::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d7cb0: ret
    */
    xp2::unimplemented(0x23d7cb0);
}

// XP2 pending 0x2438550
AdjustUnitEnableWallAttackWholeGamePromotionClass::~AdjustUnitEnableWallAttackWholeGamePromotionClass() {
    /* XP2 assembly
    0x2438550: push   rbx
    0x2438551: mov    rbx,rdi
    0x2438554: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438559: mov    rdi,rbx
    0x243855c: pop    rbx
    0x243855d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2438550);
}

// XP2 pending 0x2612320
AdjustUnitEnableWallAttackWholeGamePromotionClass::AdjustUnitEnableWallAttackWholeGamePromotionClass() {
    /* XP2 assembly
    0x2612320: push   rbx
    0x2612321: mov    rbx,rdi
    0x2612324: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2612329: mov    rax,QWORD PTR [rip+0x15077e0]        # 3b19b10 <vtable for GameEffects::Effects::AdjustUnitEnableWallAttackWholeGamePromotionClass+0xbc6c8>
    0x2612330: add    rax,0x10
    0x2612334: mov    QWORD PTR [rbx],rax
    0x2612337: pop    rbx
    0x2612338: ret
    */
    xp2::unimplemented(0x2612320);
}

} // namespace xp2::GameEffects::Effects
