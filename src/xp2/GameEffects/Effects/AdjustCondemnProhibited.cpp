#include "xp2/GameEffects/Effects/AdjustCondemnProhibited.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23cfa80
const char * AdjustCondemnProhibited::GetTypeName() {
    /* XP2 assembly
    0x23cfa80: lea    rax,[rip+0xad2add]        # 2ea2564 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xce34>
    0x23cfa87: ret
    */
    xp2::unimplemented(0x23cfa80);
}

// XP2 pending 0x23cfa90
void AdjustCondemnProhibited::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23cfa90: ret
    */
    xp2::unimplemented(0x23cfa90);
}

// XP2 pending 0x2437810
AdjustCondemnProhibited::~AdjustCondemnProhibited() {
    /* XP2 assembly
    0x2437810: push   rbx
    0x2437811: mov    rbx,rdi
    0x2437814: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437819: mov    rdi,rbx
    0x243781c: pop    rbx
    0x243781d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437810);
}

// XP2 pending 0x25efaa0
AdjustCondemnProhibited::AdjustCondemnProhibited() {
    /* XP2 assembly
    0x25efaa0: push   rbx
    0x25efaa1: mov    rbx,rdi
    0x25efaa4: call   1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>
    0x25efaa9: mov    rax,QWORD PTR [rip+0x152c458]        # 3b1bf08 <vtable for GameEffects::Effects::AdjustCondemnProhibited+0xc2a90>
    0x25efab0: add    rax,0x10
    0x25efab4: mov    QWORD PTR [rbx],rax
    0x25efab7: pop    rbx
    0x25efab8: ret
    */
    xp2::unimplemented(0x25efaa0);
}

} // namespace xp2::GameEffects::Effects
