#include "xp2/GameEffects/Requirements/GameEraAtLeastExpansion.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23b4de0
void GameEraAtLeastExpansion::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b4de0: ret
    */
    xp2::unimplemented(0x23b4de0);
}

// XP2 pending 0x23b4f30
// XP2 pending 0x23b4f90
GameEraAtLeastExpansion::~GameEraAtLeastExpansion() {
    /* XP2 assembly
    0x23b4f30: push   r15
    0x23b4f32: push   r14
    0x23b4f34: push   rbx
    0x23b4f35: mov    rbx,rdi
    0x23b4f38: mov    rax,QWORD PTR [rip+0x1761be9]        # 3b16b28 <vtable for GameEffects::Requirements::GameEraAtLeastExpansion+0xe4548>
    0x23b4f3f: add    rax,0x10
    0x23b4f43: mov    QWORD PTR [rbx],rax
    0x23b4f46: lea    r14,[rbx+0x88]
    0x23b4f4d: mov    rdi,r14
    0x23b4f50: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b4f55: mov    rdi,r14
    0x23b4f58: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b4f5d: mov    rdi,rbx
    0x23b4f60: pop    rbx
    0x23b4f61: pop    r14
    0x23b4f63: pop    r15
    0x23b4f65: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b4f6a: mov    r15,rax
    0x23b4f6d: mov    rdi,r14
    0x23b4f70: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b4f75: mov    rdi,rbx
    0x23b4f78: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b4f7d: mov    rdi,r15
    0x23b4f80: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23b4f90: push   rbx
    0x23b4f91: mov    rbx,rdi
    0x23b4f94: call   1e62b20 <GameEffects::Requirements::GameEraAtLeastExpansion::~GameEraAtLeastExpansion()@plt>
    0x23b4f99: mov    rdi,rbx
    0x23b4f9c: pop    rbx
    0x23b4f9d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23b4f30);
}

} // namespace xp2::GameEffects::Requirements
