#include "xp2/GameEffects/Requirements/PlayerTurnStarted.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23892b0
void PlayerTurnStarted::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23892b0: ret
    */
    xp2::unimplemented(0x23892b0);
}

// XP2 pending 0x2389370
// XP2 pending 0x23893d0
PlayerTurnStarted::~PlayerTurnStarted() {
    /* XP2 assembly
    0x2389370: push   r15
    0x2389372: push   r14
    0x2389374: push   rbx
    0x2389375: mov    rbx,rdi
    0x2389378: mov    rax,QWORD PTR [rip+0x17878d1]        # 3b10c50 <vtable for GameEffects::Requirements::PlayerTurnStarted+0xe2e50>
    0x238937f: add    rax,0x10
    0x2389383: mov    QWORD PTR [rbx],rax
    0x2389386: lea    r14,[rbx+0x88]
    0x238938d: mov    rdi,r14
    0x2389390: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2389395: mov    rdi,r14
    0x2389398: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238939d: mov    rdi,rbx
    0x23893a0: pop    rbx
    0x23893a1: pop    r14
    0x23893a3: pop    r15
    0x23893a5: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23893aa: mov    r15,rax
    0x23893ad: mov    rdi,r14
    0x23893b0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23893b5: mov    rdi,rbx
    0x23893b8: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23893bd: mov    rdi,r15
    0x23893c0: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23893d0: push   rbx
    0x23893d1: mov    rbx,rdi
    0x23893d4: call   1ef4960 <GameEffects::Requirements::PlayerTurnStarted::~PlayerTurnStarted()@plt>
    0x23893d9: mov    rdi,rbx
    0x23893dc: pop    rbx
    0x23893dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2389370);
}

} // namespace xp2::GameEffects::Requirements
