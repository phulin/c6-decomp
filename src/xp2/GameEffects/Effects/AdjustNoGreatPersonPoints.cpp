#include "xp2/GameEffects/Effects/AdjustNoGreatPersonPoints.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d2290
const char * AdjustNoGreatPersonPoints::GetTypeName() {
    /* XP2 assembly
    0x23d2290: lea    rax,[rip+0xa404ff]        # 2e12796 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xce6>
    0x23d2297: ret
    */
    xp2::unimplemented(0x23d2290);
}

// XP2 pending 0x23d22a0
void AdjustNoGreatPersonPoints::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d22a0: ret
    */
    xp2::unimplemented(0x23d22a0);
}

// XP2 pending 0x2437bc0
AdjustNoGreatPersonPoints::~AdjustNoGreatPersonPoints() {
    /* XP2 assembly
    0x2437bc0: push   rbx
    0x2437bc1: mov    rbx,rdi
    0x2437bc4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437bc9: mov    rdi,rbx
    0x2437bcc: pop    rbx
    0x2437bcd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437bc0);
}

// XP2 pending 0x25f9410
AdjustNoGreatPersonPoints::AdjustNoGreatPersonPoints() {
    /* XP2 assembly
    0x25f9410: push   rbx
    0x25f9411: mov    rbx,rdi
    0x25f9414: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25f9419: mov    rax,QWORD PTR [rip+0x1518900]        # 3b11d20 <vtable for GameEffects::Effects::AdjustNoGreatPersonPoints+0xb7738>
    0x25f9420: add    rax,0x10
    0x25f9424: mov    QWORD PTR [rbx],rax
    0x25f9427: pop    rbx
    0x25f9428: ret
    */
    xp2::unimplemented(0x25f9410);
}

} // namespace xp2::GameEffects::Effects
