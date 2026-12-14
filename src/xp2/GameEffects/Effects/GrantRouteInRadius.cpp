#include "xp2/GameEffects/Effects/GrantRouteInRadius.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23dd170
const char * GrantRouteInRadius::GetTypeName() {
    /* XP2 assembly
    0x23dd170: lea    rax,[rip+0xac73cb]        # 2ea4542 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xee12>
    0x23dd177: ret
    */
    xp2::unimplemented(0x23dd170);
}

// XP2 pending 0x23dd180
void GrantRouteInRadius::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23dd180: ret
    */
    xp2::unimplemented(0x23dd180);
}

// XP2 pending 0x2438bc0
GrantRouteInRadius::~GrantRouteInRadius() {
    /* XP2 assembly
    0x2438bc0: push   rbx
    0x2438bc1: mov    rbx,rdi
    0x2438bc4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438bc9: mov    rdi,rbx
    0x2438bcc: pop    rbx
    0x2438bcd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2438bc0);
}

// XP2 pending 0x261fa80
GrantRouteInRadius::GrantRouteInRadius() {
    /* XP2 assembly
    0x261fa80: push   rbx
    0x261fa81: mov    rbx,rdi
    0x261fa84: call   1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>
    0x261fa89: mov    rax,QWORD PTR [rip+0x14fec48]        # 3b1e6d8 <vtable for GameEffects::Effects::GrantRouteInRadius+0xbf8c0>
    0x261fa90: add    rax,0x10
    0x261fa94: mov    QWORD PTR [rbx],rax
    0x261fa97: pop    rbx
    0x261fa98: ret
    */
    xp2::unimplemented(0x261fa80);
}

} // namespace xp2::GameEffects::Effects
