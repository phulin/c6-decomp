#include "xp2/GameEffects/Requirements/PlayerMetXTurnsAgo.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x2387a70
const char * PlayerMetXTurnsAgo::GetTypeName() {
    /* XP2 assembly
    0x2387a70: lea    rax,[rip+0xb15184]        # 2e9cbfb <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x74cb>
    0x2387a77: ret
    */
    xp2::unimplemented(0x2387a70);
}

// XP2 pending 0x2387a80
void PlayerMetXTurnsAgo::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2387a80: ret
    */
    xp2::unimplemented(0x2387a80);
}

// XP2 pending 0x2387c60
// XP2 pending 0x2387ce0
PlayerMetXTurnsAgo::~PlayerMetXTurnsAgo() {
    /* XP2 assembly
    0x2387c60: push   r15
    0x2387c62: push   r14
    0x2387c64: push   rbx
    0x2387c65: mov    r15,rdi
    0x2387c68: mov    rax,QWORD PTR [rip+0x1799299]        # 3b20f08 <vtable for GameEffects::Requirements::PlayerMetXTurnsAgo+0xf35e8>
    0x2387c6f: add    rax,0x10
    0x2387c73: mov    QWORD PTR [r15],rax
    0x2387c76: lea    r14,[r15+0x88]
    0x2387c7d: mov    rdi,r14
    0x2387c80: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2387c85: lea    rbx,[r15+0x98]
    0x2387c8c: mov    rdi,rbx
    0x2387c8f: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2387c94: mov    rdi,rbx
    0x2387c97: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2387c9c: mov    rdi,r14
    0x2387c9f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2387ca4: mov    rdi,r15
    0x2387ca7: pop    rbx
    0x2387ca8: pop    r14
    0x2387caa: pop    r15
    0x2387cac: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2387cb1: mov    rbx,rax
    0x2387cb4: lea    rdi,[r15+0x98]
    0x2387cbb: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2387cc0: mov    rdi,r14
    0x2387cc3: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2387cc8: mov    rdi,r15
    0x2387ccb: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2387cd0: mov    rdi,rbx
    0x2387cd3: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x2387ce0: push   rbx
    0x2387ce1: mov    rbx,rdi
    0x2387ce4: call   1f6bf50 <GameEffects::Requirements::PlayerMetXTurnsAgo::~PlayerMetXTurnsAgo()@plt>
    0x2387ce9: mov    rdi,rbx
    0x2387cec: pop    rbx
    0x2387ced: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2387c60);
}

} // namespace xp2::GameEffects::Requirements
