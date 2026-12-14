#include "xp2/GameEffects/Requirements/OpenBorders.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x237ae70
void OpenBorders::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x237ae70: ret
    */
    xp2::unimplemented(0x237ae70);
}

// XP2 pending 0x237b100
// XP2 pending 0x237b1b0
OpenBorders::~OpenBorders() {
    /* XP2 assembly
    0x237b100: push   r15
    0x237b102: push   r14
    0x237b104: push   r12
    0x237b106: push   rbx
    0x237b107: push   rax
    0x237b108: mov    r12,rdi
    0x237b10b: mov    rax,QWORD PTR [rip+0x179537e]        # 3b10490 <vtable for GameEffects::Requirements::OpenBorders+0xe4bf0>
    0x237b112: add    rax,0x10
    0x237b116: mov    QWORD PTR [r12],rax
    0x237b11a: lea    r14,[r12+0x90]
    0x237b122: mov    rdi,r14
    0x237b125: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x237b12a: lea    r15,[r12+0xa0]
    0x237b132: mov    rdi,r15
    0x237b135: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x237b13a: lea    rbx,[r12+0xb0]
    0x237b142: mov    rdi,rbx
    0x237b145: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x237b14a: mov    rdi,rbx
    0x237b14d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237b152: mov    rdi,r15
    0x237b155: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237b15a: mov    rdi,r14
    0x237b15d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237b162: mov    rdi,r12
    0x237b165: add    rsp,0x8
    0x237b169: pop    rbx
    0x237b16a: pop    r12
    0x237b16c: pop    r14
    0x237b16e: pop    r15
    0x237b170: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x237b175: mov    rbx,rax
    0x237b178: lea    rdi,[r12+0xb0]
    0x237b180: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237b185: lea    rdi,[r12+0xa0]
    0x237b18d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237b192: mov    rdi,r14
    0x237b195: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237b19a: mov    rdi,r12
    0x237b19d: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x237b1a2: mov    rdi,rbx
    0x237b1a5: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x237b1b0: push   rbx
    0x237b1b1: mov    rbx,rdi
    0x237b1b4: call   1f9e740 <GameEffects::Requirements::OpenBorders::~OpenBorders()@plt>
    0x237b1b9: mov    rdi,rbx
    0x237b1bc: pop    rbx
    0x237b1bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x237b100);
}

} // namespace xp2::GameEffects::Requirements
