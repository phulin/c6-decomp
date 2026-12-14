#include "xp2/GameEffects/Effects/AdjustPlayerYieldChange.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2352520
const char * AdjustPlayerYieldChange::GetTypeName() {
    /* XP2 assembly
    0x2352520: lea    rax,[rip+0xac07ea]        # 2e12d11 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1261>
    0x2352527: ret
    */
    xp2::unimplemented(0x2352520);
}

// XP2 pending 0x2352530
void AdjustPlayerYieldChange::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2352530: ret
    */
    xp2::unimplemented(0x2352530);
}

// XP2 pending 0x24326c0
AdjustPlayerYieldChange::~AdjustPlayerYieldChange() {
    /* XP2 assembly
    0x24326c0: push   rbx
    0x24326c1: mov    rbx,rdi
    0x24326c4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24326c9: mov    rdi,rbx
    0x24326cc: pop    rbx
    0x24326cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24326c0);
}

// XP2 pending 0x24a4b50
AdjustPlayerYieldChange::AdjustPlayerYieldChange() {
    /* XP2 assembly
    0x24a4b50: push   rbx
    0x24a4b51: mov    rbx,rdi
    0x24a4b54: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24a4b59: mov    rax,QWORD PTR [rip+0x16773e8]        # 3b1bf48 <vtable for GameEffects::Effects::AdjustPlayerYieldChange+0xdb820>
    0x24a4b60: add    rax,0x10
    0x24a4b64: mov    QWORD PTR [rbx],rax
    0x24a4b67: pop    rbx
    0x24a4b68: ret
    */
    xp2::unimplemented(0x24a4b50);
}

} // namespace xp2::GameEffects::Effects
