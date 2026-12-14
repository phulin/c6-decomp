#include "xp2/GameEffects/Requirements/PlayerIsAtWar.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23bf000
const char * PlayerIsAtWar::GetTypeName() {
    /* XP2 assembly
    0x23bf000: lea    rax,[rip+0xae1396]        # 2ea039d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xac6d>
    0x23bf007: ret
    */
    xp2::unimplemented(0x23bf000);
}

// XP2 pending 0x23bf010
void PlayerIsAtWar::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23bf010: ret
    */
    xp2::unimplemented(0x23bf010);
}

// XP2 pending 0x23bf1a0
// XP2 pending 0x23bf220
PlayerIsAtWar::~PlayerIsAtWar() {
    /* XP2 assembly
    0x23bf1a0: push   r15
    0x23bf1a2: push   r14
    0x23bf1a4: push   rbx
    0x23bf1a5: mov    r15,rdi
    0x23bf1a8: mov    rax,QWORD PTR [rip+0x1754589]        # 3b13738 <vtable for GameEffects::Requirements::PlayerIsAtWar+0xdf418>
    0x23bf1af: add    rax,0x10
    0x23bf1b3: mov    QWORD PTR [r15],rax
    0x23bf1b6: lea    r14,[r15+0x88]
    0x23bf1bd: mov    rdi,r14
    0x23bf1c0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23bf1c5: lea    rbx,[r15+0x98]
    0x23bf1cc: mov    rdi,rbx
    0x23bf1cf: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23bf1d4: mov    rdi,rbx
    0x23bf1d7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bf1dc: mov    rdi,r14
    0x23bf1df: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bf1e4: mov    rdi,r15
    0x23bf1e7: pop    rbx
    0x23bf1e8: pop    r14
    0x23bf1ea: pop    r15
    0x23bf1ec: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23bf1f1: mov    rbx,rax
    0x23bf1f4: lea    rdi,[r15+0x98]
    0x23bf1fb: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bf200: mov    rdi,r14
    0x23bf203: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bf208: mov    rdi,r15
    0x23bf20b: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23bf210: mov    rdi,rbx
    0x23bf213: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23bf220: push   rbx
    0x23bf221: mov    rbx,rdi
    0x23bf224: call   1fafa20 <GameEffects::Requirements::PlayerIsAtWar::~PlayerIsAtWar()@plt>
    0x23bf229: mov    rdi,rbx
    0x23bf22c: pop    rbx
    0x23bf22d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23bf1a0);
}

} // namespace xp2::GameEffects::Requirements
