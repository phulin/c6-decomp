#include "xp2/GameEffects/Effects/AdjustPlayerNoCapResource.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d3e20
const char * AdjustPlayerNoCapResource::GetTypeName() {
    /* XP2 assembly
    0x23d3e20: lea    rax,[rip+0xa3ec3e]        # 2e12a65 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xfb5>
    0x23d3e27: ret
    */
    xp2::unimplemented(0x23d3e20);
}

// XP2 pending 0x23d3e30
void AdjustPlayerNoCapResource::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d3e30: ret
    */
    xp2::unimplemented(0x23d3e30);
}

// XP2 pending 0x2437ec0
AdjustPlayerNoCapResource::~AdjustPlayerNoCapResource() {
    /* XP2 assembly
    0x2437ec0: push   rbx
    0x2437ec1: mov    rbx,rdi
    0x2437ec4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437ec9: mov    rdi,rbx
    0x2437ecc: pop    rbx
    0x2437ecd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437ec0);
}

// XP2 pending 0x2601050
AdjustPlayerNoCapResource::AdjustPlayerNoCapResource() {
    /* XP2 assembly
    0x2601050: push   rbx
    0x2601051: mov    rbx,rdi
    0x2601054: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2601059: mov    rax,QWORD PTR [rip+0x1520aa0]        # 3b21b00 <vtable for GameEffects::Effects::AdjustPlayerNoCapResource+0xc6698>
    0x2601060: add    rax,0x10
    0x2601064: mov    QWORD PTR [rbx],rax
    0x2601067: pop    rbx
    0x2601068: ret
    */
    xp2::unimplemented(0x2601050);
}

} // namespace xp2::GameEffects::Effects
