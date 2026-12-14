#include "xp2/GameEffects/Requirements/PlayerPopulationLead.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23c2b20
const char * PlayerPopulationLead::GetTypeName() {
    /* XP2 assembly
    0x23c2b20: lea    rax,[rip+0xaddac5]        # 2ea05ec <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xaebc>
    0x23c2b27: ret
    */
    xp2::unimplemented(0x23c2b20);
}

// XP2 pending 0x23c2b30
void PlayerPopulationLead::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23c2b30: ret
    */
    xp2::unimplemented(0x23c2b30);
}

// XP2 pending 0x23c2d60
// XP2 pending 0x23c2de0
PlayerPopulationLead::~PlayerPopulationLead() {
    /* XP2 assembly
    0x23c2d60: push   r15
    0x23c2d62: push   r14
    0x23c2d64: push   rbx
    0x23c2d65: mov    r15,rdi
    0x23c2d68: mov    rax,QWORD PTR [rip+0x174b359]        # 3b0e0c8 <vtable for GameEffects::Requirements::PlayerPopulationLead+0xd9318>
    0x23c2d6f: add    rax,0x10
    0x23c2d73: mov    QWORD PTR [r15],rax
    0x23c2d76: lea    r14,[r15+0x90]
    0x23c2d7d: mov    rdi,r14
    0x23c2d80: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c2d85: lea    rbx,[r15+0xa0]
    0x23c2d8c: mov    rdi,rbx
    0x23c2d8f: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c2d94: mov    rdi,rbx
    0x23c2d97: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c2d9c: mov    rdi,r14
    0x23c2d9f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c2da4: mov    rdi,r15
    0x23c2da7: pop    rbx
    0x23c2da8: pop    r14
    0x23c2daa: pop    r15
    0x23c2dac: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23c2db1: mov    rbx,rax
    0x23c2db4: lea    rdi,[r15+0xa0]
    0x23c2dbb: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c2dc0: mov    rdi,r14
    0x23c2dc3: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c2dc8: mov    rdi,r15
    0x23c2dcb: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23c2dd0: mov    rdi,rbx
    0x23c2dd3: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23c2de0: push   rbx
    0x23c2de1: mov    rbx,rdi
    0x23c2de4: call   1e63160 <GameEffects::Requirements::PlayerPopulationLead::~PlayerPopulationLead()@plt>
    0x23c2de9: mov    rdi,rbx
    0x23c2dec: pop    rbx
    0x23c2ded: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23c2d60);
}

} // namespace xp2::GameEffects::Requirements
