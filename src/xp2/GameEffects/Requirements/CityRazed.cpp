#include "xp2/GameEffects/Requirements/CityRazed.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23b42d0
void CityRazed::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b42d0: ret
    */
    xp2::unimplemented(0x23b42d0);
}

// XP2 pending 0x23b43e0
// XP2 pending 0x23b4440
CityRazed::~CityRazed() {
    /* XP2 assembly
    0x23b43e0: push   r15
    0x23b43e2: push   r14
    0x23b43e4: push   rbx
    0x23b43e5: mov    rbx,rdi
    0x23b43e8: mov    rax,QWORD PTR [rip+0x175b619]        # 3b0fa08 <vtable for GameEffects::Requirements::CityRazed+0xdd4f8>
    0x23b43ef: add    rax,0x10
    0x23b43f3: mov    QWORD PTR [rbx],rax
    0x23b43f6: lea    r14,[rbx+0x88]
    0x23b43fd: mov    rdi,r14
    0x23b4400: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b4405: mov    rdi,r14
    0x23b4408: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b440d: mov    rdi,rbx
    0x23b4410: pop    rbx
    0x23b4411: pop    r14
    0x23b4413: pop    r15
    0x23b4415: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b441a: mov    r15,rax
    0x23b441d: mov    rdi,r14
    0x23b4420: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b4425: mov    rdi,rbx
    0x23b4428: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b442d: mov    rdi,r15
    0x23b4430: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23b4440: push   rbx
    0x23b4441: mov    rbx,rdi
    0x23b4444: call   1f08030 <GameEffects::Requirements::CityRazed::~CityRazed()@plt>
    0x23b4449: mov    rdi,rbx
    0x23b444c: pop    rbx
    0x23b444d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23b43e0);
}

} // namespace xp2::GameEffects::Requirements
