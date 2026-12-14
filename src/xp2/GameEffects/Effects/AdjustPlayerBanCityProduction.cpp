#include "xp2/GameEffects/Effects/AdjustPlayerBanCityProduction.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d2800
const char * AdjustPlayerBanCityProduction::GetTypeName() {
    /* XP2 assembly
    0x23d2800: lea    rax,[rip+0xa4003f]        # 2e12846 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xd96>
    0x23d2807: ret
    */
    xp2::unimplemented(0x23d2800);
}

// XP2 pending 0x23d2810
void AdjustPlayerBanCityProduction::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d2810: ret
    */
    xp2::unimplemented(0x23d2810);
}

// XP2 pending 0x2437c80
AdjustPlayerBanCityProduction::~AdjustPlayerBanCityProduction() {
    /* XP2 assembly
    0x2437c80: push   rbx
    0x2437c81: mov    rbx,rdi
    0x2437c84: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437c89: mov    rdi,rbx
    0x2437c8c: pop    rbx
    0x2437c8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437c80);
}

// XP2 pending 0x25fb430
AdjustPlayerBanCityProduction::AdjustPlayerBanCityProduction() {
    /* XP2 assembly
    0x25fb430: push   rbx
    0x25fb431: mov    rbx,rdi
    0x25fb434: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25fb439: mov    rax,QWORD PTR [rip+0x1514738]        # 3b0fb78 <vtable for GameEffects::Effects::AdjustPlayerBanCityProduction+0xb51d0>
    0x25fb440: add    rax,0x10
    0x25fb444: mov    QWORD PTR [rbx],rax
    0x25fb447: pop    rbx
    0x25fb448: ret
    */
    xp2::unimplemented(0x25fb430);
}

} // namespace xp2::GameEffects::Effects
