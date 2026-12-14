#include "xp2/GameEffects/Requirements/NearCultureBorder.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23b5ac0
void NearCultureBorder::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b5ac0: ret
    */
    xp2::unimplemented(0x23b5ac0);
}

// XP2 pending 0x23b5ca0
// XP2 pending 0x23b5d00
NearCultureBorder::~NearCultureBorder() {
    /* XP2 assembly
    0x23b5ca0: push   r15
    0x23b5ca2: push   r14
    0x23b5ca4: push   rbx
    0x23b5ca5: mov    rbx,rdi
    0x23b5ca8: mov    rax,QWORD PTR [rip+0x175bbb1]        # 3b11860 <vtable for GameEffects::Requirements::NearCultureBorder+0xdef40>
    0x23b5caf: add    rax,0x10
    0x23b5cb3: mov    QWORD PTR [rbx],rax
    0x23b5cb6: lea    r14,[rbx+0x88]
    0x23b5cbd: mov    rdi,r14
    0x23b5cc0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b5cc5: mov    rdi,r14
    0x23b5cc8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b5ccd: mov    rdi,rbx
    0x23b5cd0: pop    rbx
    0x23b5cd1: pop    r14
    0x23b5cd3: pop    r15
    0x23b5cd5: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b5cda: mov    r15,rax
    0x23b5cdd: mov    rdi,r14
    0x23b5ce0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b5ce5: mov    rdi,rbx
    0x23b5ce8: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b5ced: mov    rdi,r15
    0x23b5cf0: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23b5d00: push   rbx
    0x23b5d01: mov    rbx,rdi
    0x23b5d04: call   1e3ca60 <GameEffects::Requirements::NearCultureBorder::~NearCultureBorder()@plt>
    0x23b5d09: mov    rdi,rbx
    0x23b5d0c: pop    rbx
    0x23b5d0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23b5ca0);
}

} // namespace xp2::GameEffects::Requirements
