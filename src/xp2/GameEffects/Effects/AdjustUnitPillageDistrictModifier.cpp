#include "xp2/GameEffects/Effects/AdjustUnitPillageDistrictModifier.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a96c0
const char * AdjustUnitPillageDistrictModifier::GetTypeName() {
    /* XP2 assembly
    0x23a96c0: lea    rax,[rip+0xa697d8]        # 2e12e9f <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x13ef>
    0x23a96c7: ret
    */
    xp2::unimplemented(0x23a96c0);
}

// XP2 pending 0x23a96d0
void AdjustUnitPillageDistrictModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a96d0: ret
    */
    xp2::unimplemented(0x23a96d0);
}

// XP2 pending 0x24365a0
// XP2 pending 0x24365d0
AdjustUnitPillageDistrictModifier::~AdjustUnitPillageDistrictModifier() {
    /* XP2 assembly
    0x24365a0: push   rbx
    0x24365a1: mov    rbx,rdi
    0x24365a4: mov    rax,QWORD PTR [rip+0x16d0e05]        # 3b073b0 <vtable for GameEffects::Effects::AdjustUnitPillageDistrictModifier+0xb3628>
    0x24365ab: add    rax,0x10
    0x24365af: mov    QWORD PTR [rbx],rax
    0x24365b2: lea    rdi,[rbx+0x8]
    0x24365b6: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x24365bb: mov    rdi,rbx
    0x24365be: pop    rbx
    0x24365bf: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    /* XP2 assembly
    0x24365d0: push   rbx
    0x24365d1: mov    rbx,rdi
    0x24365d4: call   1fb60f0 <GameEffects::Effects::AdjustUnitPillageDistrictModifier::~AdjustUnitPillageDistrictModifier()@plt>
    0x24365d9: mov    rdi,rbx
    0x24365dc: pop    rbx
    0x24365dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24365a0);
}

// XP2 pending 0x2595e00
AdjustUnitPillageDistrictModifier::AdjustUnitPillageDistrictModifier() {
    /* XP2 assembly
    0x2595e00: push   rbx
    0x2595e01: mov    rbx,rdi
    0x2595e04: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2595e09: mov    rax,QWORD PTR [rip+0x15715a0]        # 3b073b0 <vtable for GameEffects::Effects::AdjustUnitPillageDistrictModifier+0xb3628>
    0x2595e10: add    rax,0x10
    0x2595e14: mov    QWORD PTR [rbx],rax
    0x2595e17: xorps  xmm0,xmm0
    0x2595e1a: movups XMMWORD PTR [rbx+0x8],xmm0
    0x2595e1e: pop    rbx
    0x2595e1f: ret
    */
    xp2::unimplemented(0x2595e00);
}

} // namespace xp2::GameEffects::Effects
