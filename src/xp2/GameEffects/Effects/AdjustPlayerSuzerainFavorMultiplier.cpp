#include "xp2/GameEffects/Effects/AdjustPlayerSuzerainFavorMultiplier.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d52e0
const char * AdjustPlayerSuzerainFavorMultiplier::GetTypeName() {
    /* XP2 assembly
    0x23d52e0: lea    rax,[rip+0xa3d8fb]        # 2e12be2 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1132>
    0x23d52e7: ret
    */
    xp2::unimplemented(0x23d52e0);
}

// XP2 pending 0x23d52f0
void AdjustPlayerSuzerainFavorMultiplier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d52f0: ret
    */
    xp2::unimplemented(0x23d52f0);
}

// XP2 pending 0x24380a0
AdjustPlayerSuzerainFavorMultiplier::~AdjustPlayerSuzerainFavorMultiplier() {
    /* XP2 assembly
    0x24380a0: push   rbx
    0x24380a1: mov    rbx,rdi
    0x24380a4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24380a9: mov    rdi,rbx
    0x24380ac: pop    rbx
    0x24380ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24380a0);
}

// XP2 pending 0x26061a0
AdjustPlayerSuzerainFavorMultiplier::AdjustPlayerSuzerainFavorMultiplier() {
    /* XP2 assembly
    0x26061a0: push   rbx
    0x26061a1: mov    rbx,rdi
    0x26061a4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x26061a9: mov    rax,QWORD PTR [rip+0x150cab0]        # 3b12c60 <vtable for GameEffects::Effects::AdjustPlayerSuzerainFavorMultiplier+0xb6e98>
    0x26061b0: add    rax,0x10
    0x26061b4: mov    QWORD PTR [rbx],rax
    0x26061b7: pop    rbx
    0x26061b8: ret
    */
    xp2::unimplemented(0x26061a0);
}

} // namespace xp2::GameEffects::Effects
