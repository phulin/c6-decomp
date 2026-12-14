#include "xp2/GameEffects/Requirements/PlayerOnNonHomeContinent.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23c1e70
const char * PlayerOnNonHomeContinent::GetTypeName() {
    /* XP2 assembly
    0x23c1e70: lea    rax,[rip+0xade703]        # 2ea057a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xae4a>
    0x23c1e77: ret
    */
    xp2::unimplemented(0x23c1e70);
}

// XP2 pending 0x23c1e80
void PlayerOnNonHomeContinent::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23c1e80: ret
    */
    xp2::unimplemented(0x23c1e80);
}

// XP2 pending 0x23c20d0
// XP2 pending 0x23c21a0
PlayerOnNonHomeContinent::~PlayerOnNonHomeContinent() {
    /* XP2 assembly
    0x23c20d0: push   r15
    0x23c20d2: push   r14
    0x23c20d4: push   r13
    0x23c20d6: push   r12
    0x23c20d8: push   rbx
    0x23c20d9: mov    r13,rdi
    0x23c20dc: mov    rax,QWORD PTR [rip+0x1747f85]        # 3b0a068 <vtable for GameEffects::Requirements::PlayerOnNonHomeContinent+0xd5528>
    0x23c20e3: add    rax,0x10
    0x23c20e7: mov    QWORD PTR [r13+0x0],rax
    0x23c20eb: lea    r14,[r13+0x88]
    0x23c20f2: mov    rdi,r14
    0x23c20f5: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c20fa: lea    r15,[r13+0x98]
    0x23c2101: mov    rdi,r15
    0x23c2104: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c2109: lea    r12,[r13+0xa8]
    0x23c2110: mov    rdi,r12
    0x23c2113: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c2118: lea    rbx,[r13+0xb8]
    0x23c211f: mov    rdi,rbx
    0x23c2122: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c2127: mov    rdi,rbx
    0x23c212a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c212f: mov    rdi,r12
    0x23c2132: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c2137: mov    rdi,r15
    0x23c213a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c213f: mov    rdi,r14
    0x23c2142: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c2147: mov    rdi,r13
    0x23c214a: pop    rbx
    0x23c214b: pop    r12
    0x23c214d: pop    r13
    0x23c214f: pop    r14
    0x23c2151: pop    r15
    0x23c2153: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23c2158: mov    rbx,rax
    0x23c215b: lea    rdi,[r13+0xb8]
    0x23c2162: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c2167: lea    rdi,[r13+0xa8]
    0x23c216e: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c2173: lea    rdi,[r13+0x98]
    0x23c217a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c217f: mov    rdi,r14
    0x23c2182: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c2187: mov    rdi,r13
    0x23c218a: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23c218f: mov    rdi,rbx
    0x23c2192: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23c21a0: push   rbx
    0x23c21a1: mov    rbx,rdi
    0x23c21a4: call   1ec25e0 <GameEffects::Requirements::PlayerOnNonHomeContinent::~PlayerOnNonHomeContinent()@plt>
    0x23c21a9: mov    rdi,rbx
    0x23c21ac: pop    rbx
    0x23c21ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23c20d0);
}

} // namespace xp2::GameEffects::Requirements
