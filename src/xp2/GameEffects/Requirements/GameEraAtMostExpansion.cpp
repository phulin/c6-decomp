#include "xp2/GameEffects/Requirements/GameEraAtMostExpansion.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23b5060
void GameEraAtMostExpansion::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b5060: ret
    */
    xp2::unimplemented(0x23b5060);
}

// XP2 pending 0x23b51b0
// XP2 pending 0x23b5210
GameEraAtMostExpansion::~GameEraAtMostExpansion() {
    /* XP2 assembly
    0x23b51b0: push   r15
    0x23b51b2: push   r14
    0x23b51b4: push   rbx
    0x23b51b5: mov    rbx,rdi
    0x23b51b8: mov    rax,QWORD PTR [rip+0x1766bd1]        # 3b1bd90 <vtable for GameEffects::Requirements::GameEraAtMostExpansion+0xe96e0>
    0x23b51bf: add    rax,0x10
    0x23b51c3: mov    QWORD PTR [rbx],rax
    0x23b51c6: lea    r14,[rbx+0x88]
    0x23b51cd: mov    rdi,r14
    0x23b51d0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b51d5: mov    rdi,r14
    0x23b51d8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b51dd: mov    rdi,rbx
    0x23b51e0: pop    rbx
    0x23b51e1: pop    r14
    0x23b51e3: pop    r15
    0x23b51e5: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b51ea: mov    r15,rax
    0x23b51ed: mov    rdi,r14
    0x23b51f0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b51f5: mov    rdi,rbx
    0x23b51f8: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b51fd: mov    rdi,r15
    0x23b5200: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23b5210: push   rbx
    0x23b5211: mov    rbx,rdi
    0x23b5214: call   1ecb9e0 <GameEffects::Requirements::GameEraAtMostExpansion::~GameEraAtMostExpansion()@plt>
    0x23b5219: mov    rdi,rbx
    0x23b521c: pop    rbx
    0x23b521d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23b51b0);
}

} // namespace xp2::GameEffects::Requirements
