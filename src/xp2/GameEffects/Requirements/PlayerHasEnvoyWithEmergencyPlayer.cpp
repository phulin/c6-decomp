#include "xp2/GameEffects/Requirements/PlayerHasEnvoyWithEmergencyPlayer.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23bcfc0
// XP2 pending 0x23bd020
PlayerHasEnvoyWithEmergencyPlayer::~PlayerHasEnvoyWithEmergencyPlayer() {
    /* XP2 assembly
    0x23bcfc0: push   r15
    0x23bcfc2: push   r14
    0x23bcfc4: push   rbx
    0x23bcfc5: mov    rbx,rdi
    0x23bcfc8: mov    rax,QWORD PTR [rip+0x175d111]        # 3b1a0e0 <vtable for GameEffects::Requirements::PlayerHasEnvoyWithEmergencyPlayer+0xe6510>
    0x23bcfcf: add    rax,0x10
    0x23bcfd3: mov    QWORD PTR [rbx],rax
    0x23bcfd6: lea    r14,[rbx+0x88]
    0x23bcfdd: mov    rdi,r14
    0x23bcfe0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23bcfe5: mov    rdi,r14
    0x23bcfe8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bcfed: mov    rdi,rbx
    0x23bcff0: pop    rbx
    0x23bcff1: pop    r14
    0x23bcff3: pop    r15
    0x23bcff5: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23bcffa: mov    r15,rax
    0x23bcffd: mov    rdi,r14
    0x23bd000: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bd005: mov    rdi,rbx
    0x23bd008: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23bd00d: mov    rdi,r15
    0x23bd010: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23bd020: push   rbx
    0x23bd021: mov    rbx,rdi
    0x23bd024: call   1f765d0 <GameEffects::Requirements::PlayerHasEnvoyWithEmergencyPlayer::~PlayerHasEnvoyWithEmergencyPlayer()@plt>
    0x23bd029: mov    rdi,rbx
    0x23bd02c: pop    rbx
    0x23bd02d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23bcfc0);
}

// XP2 pending 0x23bd040
const char * PlayerHasEnvoyWithEmergencyPlayer::GetTypeName() {
    /* XP2 assembly
    0x23bd040: lea    rax,[rip+0xae3215]        # 2ea025c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xab2c>
    0x23bd047: ret
    */
    xp2::unimplemented(0x23bd040);
}

// XP2 pending 0x23bd050
void PlayerHasEnvoyWithEmergencyPlayer::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23bd050: ret
    */
    xp2::unimplemented(0x23bd050);
}

} // namespace xp2::GameEffects::Requirements
