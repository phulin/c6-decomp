#include "xp2/GameEffects/Effects/AdjustUnitParadropAbility.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a95f0
const char * AdjustUnitParadropAbility::GetTypeName() {
    /* XP2 assembly
    0x23a95f0: lea    rax,[rip+0xa69e55]        # 2e1344c <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x199c>
    0x23a95f7: ret
    */
    xp2::unimplemented(0x23a95f0);
}

// XP2 pending 0x23a9600
void AdjustUnitParadropAbility::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a9600: ret
    */
    xp2::unimplemented(0x23a9600);
}

// XP2 pending 0x2436580
AdjustUnitParadropAbility::~AdjustUnitParadropAbility() {
    /* XP2 assembly
    0x2436580: push   rbx
    0x2436581: mov    rbx,rdi
    0x2436584: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436589: mov    rdi,rbx
    0x243658c: pop    rbx
    0x243658d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2436580);
}

// XP2 pending 0x25958a0
AdjustUnitParadropAbility::AdjustUnitParadropAbility() {
    /* XP2 assembly
    0x25958a0: push   rbx
    0x25958a1: mov    rbx,rdi
    0x25958a4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x25958a9: mov    rax,QWORD PTR [rip+0x15780a8]        # 3b0d958 <vtable for GameEffects::Effects::AdjustUnitParadropAbility+0xb9c70>
    0x25958b0: add    rax,0x10
    0x25958b4: mov    QWORD PTR [rbx],rax
    0x25958b7: pop    rbx
    0x25958b8: ret
    */
    xp2::unimplemented(0x25958a0);
}

} // namespace xp2::GameEffects::Effects
