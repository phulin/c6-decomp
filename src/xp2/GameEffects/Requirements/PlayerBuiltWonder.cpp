#include "xp2/GameEffects/Requirements/PlayerBuiltWonder.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x237c060
void PlayerBuiltWonder::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x237c060: ret
    */
    xp2::unimplemented(0x237c060);
}

// XP2 pending 0x237c1a0
// XP2 pending 0x237c200
PlayerBuiltWonder::~PlayerBuiltWonder() {
    /* XP2 assembly
    0x237c1a0: push   r15
    0x237c1a2: push   r14
    0x237c1a4: push   rbx
    0x237c1a5: mov    rbx,rdi
    0x237c1a8: mov    rax,QWORD PTR [rip+0x1795841]        # 3b119f0 <vtable for GameEffects::Requirements::PlayerBuiltWonder+0xe6080>
    0x237c1af: add    rax,0x10
    0x237c1b3: mov    QWORD PTR [rbx],rax
    0x237c1b6: lea    r14,[rbx+0x90]
    0x237c1bd: mov    rdi,r14
    0x237c1c0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x237c1c5: mov    rdi,r14
    0x237c1c8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237c1cd: mov    rdi,rbx
    0x237c1d0: pop    rbx
    0x237c1d1: pop    r14
    0x237c1d3: pop    r15
    0x237c1d5: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x237c1da: mov    r15,rax
    0x237c1dd: mov    rdi,r14
    0x237c1e0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237c1e5: mov    rdi,rbx
    0x237c1e8: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x237c1ed: mov    rdi,r15
    0x237c1f0: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x237c200: push   rbx
    0x237c201: mov    rbx,rdi
    0x237c204: call   1e345b0 <GameEffects::Requirements::PlayerBuiltWonder::~PlayerBuiltWonder()@plt>
    0x237c209: mov    rdi,rbx
    0x237c20c: pop    rbx
    0x237c20d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x237c1a0);
}

} // namespace xp2::GameEffects::Requirements
