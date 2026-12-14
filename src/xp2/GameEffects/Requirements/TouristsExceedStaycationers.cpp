#include "xp2/GameEffects/Requirements/TouristsExceedStaycationers.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x2395ba0
void TouristsExceedStaycationers::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2395ba0: ret
    */
    xp2::unimplemented(0x2395ba0);
}

// XP2 pending 0x2395c60
// XP2 pending 0x2395cc0
TouristsExceedStaycationers::~TouristsExceedStaycationers() {
    /* XP2 assembly
    0x2395c60: push   r15
    0x2395c62: push   r14
    0x2395c64: push   rbx
    0x2395c65: mov    rbx,rdi
    0x2395c68: mov    rax,QWORD PTR [rip+0x177a711]        # 3b10380 <vtable for GameEffects::Requirements::TouristsExceedStaycationers+0xe0540>
    0x2395c6f: add    rax,0x10
    0x2395c73: mov    QWORD PTR [rbx],rax
    0x2395c76: lea    r14,[rbx+0x88]
    0x2395c7d: mov    rdi,r14
    0x2395c80: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2395c85: mov    rdi,r14
    0x2395c88: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2395c8d: mov    rdi,rbx
    0x2395c90: pop    rbx
    0x2395c91: pop    r14
    0x2395c93: pop    r15
    0x2395c95: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2395c9a: mov    r15,rax
    0x2395c9d: mov    rdi,r14
    0x2395ca0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2395ca5: mov    rdi,rbx
    0x2395ca8: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2395cad: mov    rdi,r15
    0x2395cb0: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x2395cc0: push   rbx
    0x2395cc1: mov    rbx,rdi
    0x2395cc4: call   1eb2470 <GameEffects::Requirements::TouristsExceedStaycationers::~TouristsExceedStaycationers()@plt>
    0x2395cc9: mov    rdi,rbx
    0x2395ccc: pop    rbx
    0x2395ccd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2395c60);
}

} // namespace xp2::GameEffects::Requirements
