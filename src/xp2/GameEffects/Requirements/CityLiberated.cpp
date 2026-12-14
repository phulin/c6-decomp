#include "xp2/GameEffects/Requirements/CityLiberated.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23b3510
void CityLiberated::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b3510: ret
    */
    xp2::unimplemented(0x23b3510);
}

// XP2 pending 0x23b3620
// XP2 pending 0x23b3680
CityLiberated::~CityLiberated() {
    /* XP2 assembly
    0x23b3620: push   r15
    0x23b3622: push   r14
    0x23b3624: push   rbx
    0x23b3625: mov    rbx,rdi
    0x23b3628: mov    rax,QWORD PTR [rip+0x1764b99]        # 3b181c8 <vtable for GameEffects::Requirements::CityLiberated+0xe5f28>
    0x23b362f: add    rax,0x10
    0x23b3633: mov    QWORD PTR [rbx],rax
    0x23b3636: lea    r14,[rbx+0x88]
    0x23b363d: mov    rdi,r14
    0x23b3640: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b3645: mov    rdi,r14
    0x23b3648: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b364d: mov    rdi,rbx
    0x23b3650: pop    rbx
    0x23b3651: pop    r14
    0x23b3653: pop    r15
    0x23b3655: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b365a: mov    r15,rax
    0x23b365d: mov    rdi,r14
    0x23b3660: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b3665: mov    rdi,rbx
    0x23b3668: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b366d: mov    rdi,r15
    0x23b3670: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23b3680: push   rbx
    0x23b3681: mov    rbx,rdi
    0x23b3684: call   1e80be0 <GameEffects::Requirements::CityLiberated::~CityLiberated()@plt>
    0x23b3689: mov    rdi,rbx
    0x23b368c: pop    rbx
    0x23b368d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23b3620);
}

} // namespace xp2::GameEffects::Requirements
