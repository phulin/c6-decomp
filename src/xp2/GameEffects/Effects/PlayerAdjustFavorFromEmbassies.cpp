#include "xp2/GameEffects/Effects/PlayerAdjustFavorFromEmbassies.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23dd5c0
const char * PlayerAdjustFavorFromEmbassies::GetTypeName() {
    /* XP2 assembly
    0x23dd5c0: lea    rax,[rip+0xac6ff3]        # 2ea45ba <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xee8a>
    0x23dd5c7: ret
    */
    xp2::unimplemented(0x23dd5c0);
}

// XP2 pending 0x23dd5d0
void PlayerAdjustFavorFromEmbassies::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23dd5d0: ret
    */
    xp2::unimplemented(0x23dd5d0);
}

// XP2 pending 0x2438c20
PlayerAdjustFavorFromEmbassies::~PlayerAdjustFavorFromEmbassies() {
    /* XP2 assembly
    0x2438c20: push   rbx
    0x2438c21: mov    rbx,rdi
    0x2438c24: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438c29: mov    rdi,rbx
    0x2438c2c: pop    rbx
    0x2438c2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2438c20);
}

// XP2 pending 0x2620c20
PlayerAdjustFavorFromEmbassies::PlayerAdjustFavorFromEmbassies() {
    /* XP2 assembly
    0x2620c20: push   rbx
    0x2620c21: mov    rbx,rdi
    0x2620c24: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2620c29: mov    rax,QWORD PTR [rip+0x14ecc58]        # 3b0d888 <vtable for GameEffects::Effects::PlayerAdjustFavorFromEmbassies+0xae8a0>
    0x2620c30: add    rax,0x10
    0x2620c34: mov    QWORD PTR [rbx],rax
    0x2620c37: pop    rbx
    0x2620c38: ret
    */
    xp2::unimplemented(0x2620c20);
}

} // namespace xp2::GameEffects::Effects
