#include "xp2/GameEffects/Requirements/GameEraIs.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23b52e0
void GameEraIs::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b52e0: ret
    */
    xp2::unimplemented(0x23b52e0);
}

// XP2 pending 0x23b5430
// XP2 pending 0x23b5490
GameEraIs::~GameEraIs() {
    /* XP2 assembly
    0x23b5430: push   r15
    0x23b5432: push   r14
    0x23b5434: push   rbx
    0x23b5435: mov    rbx,rdi
    0x23b5438: mov    rax,QWORD PTR [rip+0x17690f9]        # 3b1e538 <vtable for GameEffects::Requirements::GameEraIs+0xebdb8>
    0x23b543f: add    rax,0x10
    0x23b5443: mov    QWORD PTR [rbx],rax
    0x23b5446: lea    r14,[rbx+0x88]
    0x23b544d: mov    rdi,r14
    0x23b5450: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b5455: mov    rdi,r14
    0x23b5458: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b545d: mov    rdi,rbx
    0x23b5460: pop    rbx
    0x23b5461: pop    r14
    0x23b5463: pop    r15
    0x23b5465: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b546a: mov    r15,rax
    0x23b546d: mov    rdi,r14
    0x23b5470: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b5475: mov    rdi,rbx
    0x23b5478: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b547d: mov    rdi,r15
    0x23b5480: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23b5490: push   rbx
    0x23b5491: mov    rbx,rdi
    0x23b5494: call   1f93880 <GameEffects::Requirements::GameEraIs::~GameEraIs()@plt>
    0x23b5499: mov    rdi,rbx
    0x23b549c: pop    rbx
    0x23b549d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23b5430);
}

} // namespace xp2::GameEffects::Requirements
