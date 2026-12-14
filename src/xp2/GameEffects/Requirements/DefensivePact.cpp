#include "xp2/GameEffects/Requirements/DefensivePact.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x2378740
void DefensivePact::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2378740: ret
    */
    xp2::unimplemented(0x2378740);
}

// XP2 pending 0x2378860
// XP2 pending 0x23788e0
DefensivePact::~DefensivePact() {
    /* XP2 assembly
    0x2378860: push   r15
    0x2378862: push   r14
    0x2378864: push   rbx
    0x2378865: mov    r15,rdi
    0x2378868: mov    rax,QWORD PTR [rip+0x178ee11]        # 3b07680 <vtable for GameEffects::Requirements::DefensivePact+0xdc870>
    0x237886f: add    rax,0x10
    0x2378873: mov    QWORD PTR [r15],rax
    0x2378876: lea    r14,[r15+0x88]
    0x237887d: mov    rdi,r14
    0x2378880: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2378885: lea    rbx,[r15+0x98]
    0x237888c: mov    rdi,rbx
    0x237888f: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2378894: mov    rdi,rbx
    0x2378897: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237889c: mov    rdi,r14
    0x237889f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23788a4: mov    rdi,r15
    0x23788a7: pop    rbx
    0x23788a8: pop    r14
    0x23788aa: pop    r15
    0x23788ac: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23788b1: mov    rbx,rax
    0x23788b4: lea    rdi,[r15+0x98]
    0x23788bb: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23788c0: mov    rdi,r14
    0x23788c3: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23788c8: mov    rdi,r15
    0x23788cb: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23788d0: mov    rdi,rbx
    0x23788d3: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23788e0: push   rbx
    0x23788e1: mov    rbx,rdi
    0x23788e4: call   1e6ee40 <GameEffects::Requirements::DefensivePact::~DefensivePact()@plt>
    0x23788e9: mov    rdi,rbx
    0x23788ec: pop    rbx
    0x23788ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2378860);
}

} // namespace xp2::GameEffects::Requirements
