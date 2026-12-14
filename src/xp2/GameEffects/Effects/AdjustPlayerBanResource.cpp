#include "xp2/GameEffects/Effects/AdjustPlayerBanResource.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d2b00
const char * AdjustPlayerBanResource::GetTypeName() {
    /* XP2 assembly
    0x23d2b00: lea    rax,[rip+0xa3fd68]        # 2e1286f <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xdbf>
    0x23d2b07: ret
    */
    xp2::unimplemented(0x23d2b00);
}

// XP2 pending 0x23d2b10
void AdjustPlayerBanResource::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d2b10: ret
    */
    xp2::unimplemented(0x23d2b10);
}

// XP2 pending 0x2437cc0
AdjustPlayerBanResource::~AdjustPlayerBanResource() {
    /* XP2 assembly
    0x2437cc0: push   rbx
    0x2437cc1: mov    rbx,rdi
    0x2437cc4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437cc9: mov    rdi,rbx
    0x2437ccc: pop    rbx
    0x2437ccd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437cc0);
}

// XP2 pending 0x25fbef0
AdjustPlayerBanResource::AdjustPlayerBanResource() {
    /* XP2 assembly
    0x25fbef0: push   rbx
    0x25fbef1: mov    rbx,rdi
    0x25fbef4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25fbef9: mov    rax,QWORD PTR [rip+0x1515178]        # 3b11078 <vtable for GameEffects::Effects::AdjustPlayerBanResource+0xb6590>
    0x25fbf00: add    rax,0x10
    0x25fbf04: mov    QWORD PTR [rbx],rax
    0x25fbf07: pop    rbx
    0x25fbf08: ret
    */
    xp2::unimplemented(0x25fbef0);
}

} // namespace xp2::GameEffects::Effects
