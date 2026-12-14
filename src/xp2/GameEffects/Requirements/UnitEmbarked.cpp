#include "xp2/GameEffects/Requirements/UnitEmbarked.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23c9c90
void UnitEmbarked::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23c9c90: ret
    */
    xp2::unimplemented(0x23c9c90);
}

// XP2 pending 0x23c9d60
// XP2 pending 0x23c9dc0
UnitEmbarked::~UnitEmbarked() {
    /* XP2 assembly
    0x23c9d60: push   r15
    0x23c9d62: push   r14
    0x23c9d64: push   rbx
    0x23c9d65: mov    rbx,rdi
    0x23c9d68: mov    rax,QWORD PTR [rip+0x17431f1]        # 3b0cf60 <vtable for GameEffects::Requirements::UnitEmbarked+0xd7070>
    0x23c9d6f: add    rax,0x10
    0x23c9d73: mov    QWORD PTR [rbx],rax
    0x23c9d76: lea    r14,[rbx+0x88]
    0x23c9d7d: mov    rdi,r14
    0x23c9d80: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c9d85: mov    rdi,r14
    0x23c9d88: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c9d8d: mov    rdi,rbx
    0x23c9d90: pop    rbx
    0x23c9d91: pop    r14
    0x23c9d93: pop    r15
    0x23c9d95: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23c9d9a: mov    r15,rax
    0x23c9d9d: mov    rdi,r14
    0x23c9da0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c9da5: mov    rdi,rbx
    0x23c9da8: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23c9dad: mov    rdi,r15
    0x23c9db0: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23c9dc0: push   rbx
    0x23c9dc1: mov    rbx,rdi
    0x23c9dc4: call   1e91d70 <GameEffects::Requirements::UnitEmbarked::~UnitEmbarked()@plt>
    0x23c9dc9: mov    rdi,rbx
    0x23c9dcc: pop    rbx
    0x23c9dcd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23c9d60);
}

} // namespace xp2::GameEffects::Requirements
