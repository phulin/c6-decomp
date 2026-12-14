#include "xp2/GameEffects/Requirements/ResidentEmbassy.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23914c0
void ResidentEmbassy::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23914c0: ret
    */
    xp2::unimplemented(0x23914c0);
}

// XP2 pending 0x23915e0
// XP2 pending 0x2391660
ResidentEmbassy::~ResidentEmbassy() {
    /* XP2 assembly
    0x23915e0: push   r15
    0x23915e2: push   r14
    0x23915e4: push   rbx
    0x23915e5: mov    r15,rdi
    0x23915e8: mov    rax,QWORD PTR [rip+0x1781d89]        # 3b13378 <vtable for GameEffects::Requirements::ResidentEmbassy+0xe3c88>
    0x23915ef: add    rax,0x10
    0x23915f3: mov    QWORD PTR [r15],rax
    0x23915f6: lea    r14,[r15+0x88]
    0x23915fd: mov    rdi,r14
    0x2391600: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2391605: lea    rbx,[r15+0x98]
    0x239160c: mov    rdi,rbx
    0x239160f: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2391614: mov    rdi,rbx
    0x2391617: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239161c: mov    rdi,r14
    0x239161f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2391624: mov    rdi,r15
    0x2391627: pop    rbx
    0x2391628: pop    r14
    0x239162a: pop    r15
    0x239162c: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2391631: mov    rbx,rax
    0x2391634: lea    rdi,[r15+0x98]
    0x239163b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2391640: mov    rdi,r14
    0x2391643: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2391648: mov    rdi,r15
    0x239164b: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2391650: mov    rdi,rbx
    0x2391653: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x2391660: push   rbx
    0x2391661: mov    rbx,rdi
    0x2391664: call   1eccbd0 <GameEffects::Requirements::ResidentEmbassy::~ResidentEmbassy()@plt>
    0x2391669: mov    rdi,rbx
    0x239166c: pop    rbx
    0x239166d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23915e0);
}

} // namespace xp2::GameEffects::Requirements
