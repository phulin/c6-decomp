#include "xp2/GameEffects/Requirements/CityOccupied.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23b3850
void CityOccupied::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b3850: ret
    */
    xp2::unimplemented(0x23b3850);
}

// XP2 pending 0x23b3b60
// XP2 pending 0x23b3c50
CityOccupied::~CityOccupied() {
    /* XP2 assembly
    0x23b3b60: push   rbp
    0x23b3b61: push   r15
    0x23b3b63: push   r14
    0x23b3b65: push   r13
    0x23b3b67: push   r12
    0x23b3b69: push   rbx
    0x23b3b6a: push   rax
    0x23b3b6b: mov    rbx,rdi
    0x23b3b6e: mov    rax,QWORD PTR [rip+0x1758adb]        # 3b0c650 <vtable for GameEffects::Requirements::CityOccupied+0xda2e0>
    0x23b3b75: add    rax,0x10
    0x23b3b79: mov    QWORD PTR [rbx],rax
    0x23b3b7c: lea    r14,[rbx+0x88]
    0x23b3b83: mov    rdi,r14
    0x23b3b86: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b3b8b: lea    r15,[rbx+0x98]
    0x23b3b92: mov    rdi,r15
    0x23b3b95: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b3b9a: lea    r12,[rbx+0xa8]
    0x23b3ba1: mov    rdi,r12
    0x23b3ba4: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b3ba9: lea    r13,[rbx+0xb8]
    0x23b3bb0: mov    rdi,r13
    0x23b3bb3: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b3bb8: lea    rbp,[rbx+0xc8]
    0x23b3bbf: mov    rdi,rbp
    0x23b3bc2: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b3bc7: mov    rdi,rbp
    0x23b3bca: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b3bcf: mov    rdi,r13
    0x23b3bd2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b3bd7: mov    rdi,r12
    0x23b3bda: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b3bdf: mov    rdi,r15
    0x23b3be2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b3be7: mov    rdi,r14
    0x23b3bea: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b3bef: mov    rdi,rbx
    0x23b3bf2: add    rsp,0x8
    0x23b3bf6: pop    rbx
    0x23b3bf7: pop    r12
    0x23b3bf9: pop    r13
    0x23b3bfb: pop    r14
    0x23b3bfd: pop    r15
    0x23b3bff: pop    rbp
    0x23b3c00: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b3c05: mov    rbp,rax
    0x23b3c08: lea    rdi,[rbx+0xc8]
    0x23b3c0f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b3c14: lea    rdi,[rbx+0xb8]
    0x23b3c1b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b3c20: lea    rdi,[rbx+0xa8]
    0x23b3c27: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b3c2c: lea    rdi,[rbx+0x98]
    0x23b3c33: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b3c38: mov    rdi,r14
    0x23b3c3b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b3c40: mov    rdi,rbx
    0x23b3c43: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b3c48: mov    rdi,rbp
    0x23b3c4b: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23b3c50: push   rbx
    0x23b3c51: mov    rbx,rdi
    0x23b3c54: call   1e94c40 <GameEffects::Requirements::CityOccupied::~CityOccupied()@plt>
    0x23b3c59: mov    rdi,rbx
    0x23b3c5c: pop    rbx
    0x23b3c5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23b3b60);
}

} // namespace xp2::GameEffects::Requirements
