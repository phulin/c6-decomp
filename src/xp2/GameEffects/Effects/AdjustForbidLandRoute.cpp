#include "xp2/GameEffects/Effects/AdjustForbidLandRoute.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x234c500
const char * AdjustForbidLandRoute::GetTypeName() {
    /* XP2 assembly
    0x234c500: lea    rax,[rip+0xb4b6d4]        # 2e97bdb <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x24ab>
    0x234c507: ret
    */
    xp2::unimplemented(0x234c500);
}

// XP2 pending 0x234c510
void AdjustForbidLandRoute::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234c510: ret
    */
    xp2::unimplemented(0x234c510);
}

// XP2 pending 0x2431ca0
AdjustForbidLandRoute::~AdjustForbidLandRoute() {
    /* XP2 assembly
    0x2431ca0: push   rbx
    0x2431ca1: mov    rbx,rdi
    0x2431ca4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431ca9: mov    rdi,rbx
    0x2431cac: pop    rbx
    0x2431cad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2431ca0);
}

// XP2 pending 0x248aa60
AdjustForbidLandRoute::AdjustForbidLandRoute() {
    /* XP2 assembly
    0x248aa60: push   rbx
    0x248aa61: mov    rbx,rdi
    0x248aa64: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x248aa69: mov    rax,QWORD PTR [rip+0x1685270]        # 3b0fce0 <vtable for GameEffects::Effects::AdjustForbidLandRoute+0xd2538>
    0x248aa70: add    rax,0x10
    0x248aa74: mov    QWORD PTR [rbx],rax
    0x248aa77: pop    rbx
    0x248aa78: ret
    */
    xp2::unimplemented(0x248aa60);
}

} // namespace xp2::GameEffects::Effects
