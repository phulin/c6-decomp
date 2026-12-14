#include "xp2/GameEffects/Requirements/PlayerNotInvolvedMinors.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23c19c0
const char * PlayerNotInvolvedMinors::GetTypeName() {
    /* XP2 assembly
    0x23c19c0: lea    rax,[rip+0xadeb8c]        # 2ea0553 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xae23>
    0x23c19c7: ret
    */
    xp2::unimplemented(0x23c19c0);
}

// XP2 pending 0x23c19d0
void PlayerNotInvolvedMinors::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23c19d0: ret
    */
    xp2::unimplemented(0x23c19d0);
}

// XP2 pending 0x23c1bb0
// XP2 pending 0x23c1c60
PlayerNotInvolvedMinors::~PlayerNotInvolvedMinors() {
    /* XP2 assembly
    0x23c1bb0: push   r15
    0x23c1bb2: push   r14
    0x23c1bb4: push   r12
    0x23c1bb6: push   rbx
    0x23c1bb7: push   rax
    0x23c1bb8: mov    r12,rdi
    0x23c1bbb: mov    rax,QWORD PTR [rip+0x175f9b6]        # 3b21578 <vtable for GameEffects::Requirements::PlayerNotInvolvedMinors+0xecb08>
    0x23c1bc2: add    rax,0x10
    0x23c1bc6: mov    QWORD PTR [r12],rax
    0x23c1bca: lea    r14,[r12+0x88]
    0x23c1bd2: mov    rdi,r14
    0x23c1bd5: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c1bda: lea    r15,[r12+0x98]
    0x23c1be2: mov    rdi,r15
    0x23c1be5: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c1bea: lea    rbx,[r12+0xa8]
    0x23c1bf2: mov    rdi,rbx
    0x23c1bf5: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c1bfa: mov    rdi,rbx
    0x23c1bfd: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c1c02: mov    rdi,r15
    0x23c1c05: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c1c0a: mov    rdi,r14
    0x23c1c0d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c1c12: mov    rdi,r12
    0x23c1c15: add    rsp,0x8
    0x23c1c19: pop    rbx
    0x23c1c1a: pop    r12
    0x23c1c1c: pop    r14
    0x23c1c1e: pop    r15
    0x23c1c20: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23c1c25: mov    rbx,rax
    0x23c1c28: lea    rdi,[r12+0xa8]
    0x23c1c30: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c1c35: lea    rdi,[r12+0x98]
    0x23c1c3d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c1c42: mov    rdi,r14
    0x23c1c45: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c1c4a: mov    rdi,r12
    0x23c1c4d: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23c1c52: mov    rdi,rbx
    0x23c1c55: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23c1c60: push   rbx
    0x23c1c61: mov    rbx,rdi
    0x23c1c64: call   1edac20 <GameEffects::Requirements::PlayerNotInvolvedMinors::~PlayerNotInvolvedMinors()@plt>
    0x23c1c69: mov    rdi,rbx
    0x23c1c6c: pop    rbx
    0x23c1c6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23c1bb0);
}

} // namespace xp2::GameEffects::Requirements
