#include "xp2/GameEffects/Effects/AdjustChangeResourcePowerProvidedGovernor.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23ce520
const char * AdjustChangeResourcePowerProvidedGovernor::GetTypeName() {
    /* XP2 assembly
    0x23ce520: lea    rax,[rip+0xa44949]        # 2e12e70 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x13c0>
    0x23ce527: ret
    */
    xp2::unimplemented(0x23ce520);
}

// XP2 pending 0x23ce530
void AdjustChangeResourcePowerProvidedGovernor::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23ce530: ret
    */
    xp2::unimplemented(0x23ce530);
}

// XP2 pending 0x2437570
AdjustChangeResourcePowerProvidedGovernor::~AdjustChangeResourcePowerProvidedGovernor() {
    /* XP2 assembly
    0x2437570: push   rbx
    0x2437571: mov    rbx,rdi
    0x2437574: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437579: mov    rdi,rbx
    0x243757c: pop    rbx
    0x243757d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437570);
}

// XP2 pending 0x25e8a00
AdjustChangeResourcePowerProvidedGovernor::AdjustChangeResourcePowerProvidedGovernor() {
    /* XP2 assembly
    0x25e8a00: push   rbx
    0x25e8a01: mov    rbx,rdi
    0x25e8a04: call   1f7ee20 <GameEffects::Effects::GovernorEffect::GovernorEffect()@plt>
    0x25e8a09: mov    rax,QWORD PTR [rip+0x152c8f0]        # 3b15300 <vtable for GameEffects::Effects::AdjustChangeResourcePowerProvidedGovernor+0xbcb98>
    0x25e8a10: add    rax,0x10
    0x25e8a14: mov    QWORD PTR [rbx],rax
    0x25e8a17: pop    rbx
    0x25e8a18: ret
    */
    xp2::unimplemented(0x25e8a00);
}

} // namespace xp2::GameEffects::Effects
