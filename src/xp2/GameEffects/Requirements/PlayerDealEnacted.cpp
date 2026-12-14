#include "xp2/GameEffects/Requirements/PlayerDealEnacted.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x237d0e0
void PlayerDealEnacted::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x237d0e0: ret
    */
    xp2::unimplemented(0x237d0e0);
}

// XP2 pending 0x237d1a0
// XP2 pending 0x237d200
PlayerDealEnacted::~PlayerDealEnacted() {
    /* XP2 assembly
    0x237d1a0: push   r15
    0x237d1a2: push   r14
    0x237d1a4: push   rbx
    0x237d1a5: mov    rbx,rdi
    0x237d1a8: mov    rax,QWORD PTR [rip+0x179fb61]        # 3b1cd10 <vtable for GameEffects::Requirements::PlayerDealEnacted+0xf1060>
    0x237d1af: add    rax,0x10
    0x237d1b3: mov    QWORD PTR [rbx],rax
    0x237d1b6: lea    r14,[rbx+0x88]
    0x237d1bd: mov    rdi,r14
    0x237d1c0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x237d1c5: mov    rdi,r14
    0x237d1c8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237d1cd: mov    rdi,rbx
    0x237d1d0: pop    rbx
    0x237d1d1: pop    r14
    0x237d1d3: pop    r15
    0x237d1d5: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x237d1da: mov    r15,rax
    0x237d1dd: mov    rdi,r14
    0x237d1e0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237d1e5: mov    rdi,rbx
    0x237d1e8: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x237d1ed: mov    rdi,r15
    0x237d1f0: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x237d200: push   rbx
    0x237d201: mov    rbx,rdi
    0x237d204: call   1fabe50 <GameEffects::Requirements::PlayerDealEnacted::~PlayerDealEnacted()@plt>
    0x237d209: mov    rdi,rbx
    0x237d20c: pop    rbx
    0x237d20d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x237d1a0);
}

} // namespace xp2::GameEffects::Requirements
