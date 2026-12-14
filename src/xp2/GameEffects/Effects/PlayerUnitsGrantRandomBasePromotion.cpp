#include "xp2/GameEffects/Effects/PlayerUnitsGrantRandomBasePromotion.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2370e50
const char * PlayerUnitsGrantRandomBasePromotion::GetTypeName() {
    /* XP2 assembly
    0x2370e50: lea    rax,[rip+0xb2a9a1]        # 2e9b7f8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x60c8>
    0x2370e57: ret
    */
    xp2::unimplemented(0x2370e50);
}

// XP2 pending 0x2370e60
void PlayerUnitsGrantRandomBasePromotion::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2370e60: ret
    */
    xp2::unimplemented(0x2370e60);
}

// XP2 pending 0x2434d10
PlayerUnitsGrantRandomBasePromotion::~PlayerUnitsGrantRandomBasePromotion() {
    /* XP2 assembly
    0x2434d10: push   rbx
    0x2434d11: mov    rbx,rdi
    0x2434d14: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434d19: mov    rdi,rbx
    0x2434d1c: pop    rbx
    0x2434d1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2434d10);
}

// XP2 pending 0x24f96c0
PlayerUnitsGrantRandomBasePromotion::PlayerUnitsGrantRandomBasePromotion() {
    /* XP2 assembly
    0x24f96c0: push   rbx
    0x24f96c1: mov    rbx,rdi
    0x24f96c4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24f96c9: mov    rax,QWORD PTR [rip+0x16159c0]        # 3b0f090 <vtable for GameEffects::Effects::PlayerUnitsGrantRandomBasePromotion+0xc49d0>
    0x24f96d0: add    rax,0x10
    0x24f96d4: mov    QWORD PTR [rbx],rax
    0x24f96d7: pop    rbx
    0x24f96d8: ret
    */
    xp2::unimplemented(0x24f96c0);
}

} // namespace xp2::GameEffects::Effects
