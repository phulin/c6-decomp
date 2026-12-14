#include "xp2/GameEffects/Requirements/PlayerCivilized.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x237c700
void PlayerCivilized::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x237c700: ret
    */
    xp2::unimplemented(0x237c700);
}

// XP2 pending 0x237c980
// XP2 pending 0x237c9e0
PlayerCivilized::~PlayerCivilized() {
    /* XP2 assembly
    0x237c980: push   r15
    0x237c982: push   r14
    0x237c984: push   rbx
    0x237c985: mov    rbx,rdi
    0x237c988: mov    rax,QWORD PTR [rip+0x17a2f11]        # 3b1f8a0 <vtable for GameEffects::Requirements::PlayerCivilized+0xf3d90>
    0x237c98f: add    rax,0x10
    0x237c993: mov    QWORD PTR [rbx],rax
    0x237c996: lea    r14,[rbx+0xa0]
    0x237c99d: mov    rdi,r14
    0x237c9a0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x237c9a5: mov    rdi,r14
    0x237c9a8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237c9ad: mov    rdi,rbx
    0x237c9b0: pop    rbx
    0x237c9b1: pop    r14
    0x237c9b3: pop    r15
    0x237c9b5: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x237c9ba: mov    r15,rax
    0x237c9bd: mov    rdi,r14
    0x237c9c0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237c9c5: mov    rdi,rbx
    0x237c9c8: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x237c9cd: mov    rdi,r15
    0x237c9d0: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x237c9e0: push   rbx
    0x237c9e1: mov    rbx,rdi
    0x237c9e4: call   1ea2020 <GameEffects::Requirements::PlayerCivilized::~PlayerCivilized()@plt>
    0x237c9e9: mov    rdi,rbx
    0x237c9ec: pop    rbx
    0x237c9ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x237c980);
}

} // namespace xp2::GameEffects::Requirements
