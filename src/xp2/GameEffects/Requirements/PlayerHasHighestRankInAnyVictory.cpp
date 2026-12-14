#include "xp2/GameEffects/Requirements/PlayerHasHighestRankInAnyVictory.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23bdd40
void PlayerHasHighestRankInAnyVictory::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23bdd40: ret
    */
    xp2::unimplemented(0x23bdd40);
}

// XP2 pending 0x23bde00
// XP2 pending 0x23bde60
PlayerHasHighestRankInAnyVictory::~PlayerHasHighestRankInAnyVictory() {
    /* XP2 assembly
    0x23bde00: push   r15
    0x23bde02: push   r14
    0x23bde04: push   rbx
    0x23bde05: mov    rbx,rdi
    0x23bde08: mov    rax,QWORD PTR [rip+0x175e2c1]        # 3b1c0d0 <vtable for GameEffects::Requirements::PlayerHasHighestRankInAnyVictory+0xe81c0>
    0x23bde0f: add    rax,0x10
    0x23bde13: mov    QWORD PTR [rbx],rax
    0x23bde16: lea    r14,[rbx+0x88]
    0x23bde1d: mov    rdi,r14
    0x23bde20: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23bde25: mov    rdi,r14
    0x23bde28: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bde2d: mov    rdi,rbx
    0x23bde30: pop    rbx
    0x23bde31: pop    r14
    0x23bde33: pop    r15
    0x23bde35: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23bde3a: mov    r15,rax
    0x23bde3d: mov    rdi,r14
    0x23bde40: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bde45: mov    rdi,rbx
    0x23bde48: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23bde4d: mov    rdi,r15
    0x23bde50: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23bde60: push   rbx
    0x23bde61: mov    rbx,rdi
    0x23bde64: call   1ee1f30 <GameEffects::Requirements::PlayerHasHighestRankInAnyVictory::~PlayerHasHighestRankInAnyVictory()@plt>
    0x23bde69: mov    rdi,rbx
    0x23bde6c: pop    rbx
    0x23bde6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23bde00);
}

} // namespace xp2::GameEffects::Requirements
