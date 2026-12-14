#include "xp2/GameEffects/Effects/AdjustPlayerAlwaysFullReligiousTourism.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x234e0a0
const char * AdjustPlayerAlwaysFullReligiousTourism::GetTypeName() {
    /* XP2 assembly
    0x234e0a0: lea    rax,[rip+0xac4714]        # 2e127bb <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xd0b>
    0x234e0a7: ret
    */
    xp2::unimplemented(0x234e0a0);
}

// XP2 pending 0x234e0b0
void AdjustPlayerAlwaysFullReligiousTourism::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234e0b0: ret
    */
    xp2::unimplemented(0x234e0b0);
}

// XP2 pending 0x2431fa0
AdjustPlayerAlwaysFullReligiousTourism::~AdjustPlayerAlwaysFullReligiousTourism() {
    /* XP2 assembly
    0x2431fa0: push   rbx
    0x2431fa1: mov    rbx,rdi
    0x2431fa4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431fa9: mov    rdi,rbx
    0x2431fac: pop    rbx
    0x2431fad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2431fa0);
}

// XP2 pending 0x2492c00
AdjustPlayerAlwaysFullReligiousTourism::AdjustPlayerAlwaysFullReligiousTourism() {
    /* XP2 assembly
    0x2492c00: push   rbx
    0x2492c01: mov    rbx,rdi
    0x2492c04: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2492c09: mov    rax,QWORD PTR [rip+0x1687c50]        # 3b1a860 <vtable for GameEffects::Effects::AdjustPlayerAlwaysFullReligiousTourism+0xdc1a8>
    0x2492c10: add    rax,0x10
    0x2492c14: mov    QWORD PTR [rbx],rax
    0x2492c17: pop    rbx
    0x2492c18: ret
    */
    xp2::unimplemented(0x2492c00);
}

} // namespace xp2::GameEffects::Effects
