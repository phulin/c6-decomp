#include "xp2/GameEffects/Requirements/PlayerAtWarWithNeighbor.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23b7b80
const char * PlayerAtWarWithNeighbor::GetTypeName() {
    /* XP2 assembly
    0x23b7b80: lea    rax,[rip+0xae835a]        # 2e9fee1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa7b1>
    0x23b7b87: ret
    */
    xp2::unimplemented(0x23b7b80);
}

// XP2 pending 0x23b7b90
void PlayerAtWarWithNeighbor::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b7b90: ret
    */
    xp2::unimplemented(0x23b7b90);
}

// XP2 pending 0x23b7ce0
// XP2 pending 0x23b7d60
PlayerAtWarWithNeighbor::~PlayerAtWarWithNeighbor() {
    /* XP2 assembly
    0x23b7ce0: push   r15
    0x23b7ce2: push   r14
    0x23b7ce4: push   rbx
    0x23b7ce5: mov    r15,rdi
    0x23b7ce8: mov    rax,QWORD PTR [rip+0x1762d01]        # 3b1a9f0 <vtable for GameEffects::Requirements::PlayerAtWarWithNeighbor+0xe7cc0>
    0x23b7cef: add    rax,0x10
    0x23b7cf3: mov    QWORD PTR [r15],rax
    0x23b7cf6: lea    r14,[r15+0x88]
    0x23b7cfd: mov    rdi,r14
    0x23b7d00: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b7d05: lea    rbx,[r15+0x98]
    0x23b7d0c: mov    rdi,rbx
    0x23b7d0f: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b7d14: mov    rdi,rbx
    0x23b7d17: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b7d1c: mov    rdi,r14
    0x23b7d1f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b7d24: mov    rdi,r15
    0x23b7d27: pop    rbx
    0x23b7d28: pop    r14
    0x23b7d2a: pop    r15
    0x23b7d2c: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b7d31: mov    rbx,rax
    0x23b7d34: lea    rdi,[r15+0x98]
    0x23b7d3b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b7d40: mov    rdi,r14
    0x23b7d43: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b7d48: mov    rdi,r15
    0x23b7d4b: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b7d50: mov    rdi,rbx
    0x23b7d53: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23b7d60: push   rbx
    0x23b7d61: mov    rbx,rdi
    0x23b7d64: call   1e86c40 <GameEffects::Requirements::PlayerAtWarWithNeighbor::~PlayerAtWarWithNeighbor()@plt>
    0x23b7d69: mov    rdi,rbx
    0x23b7d6c: pop    rbx
    0x23b7d6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23b7ce0);
}

} // namespace xp2::GameEffects::Requirements
