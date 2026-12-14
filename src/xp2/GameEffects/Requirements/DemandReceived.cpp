#include "xp2/GameEffects/Requirements/DemandReceived.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x2378d60
void DemandReceived::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2378d60: ret
    */
    xp2::unimplemented(0x2378d60);
}

// XP2 pending 0x2378e20
// XP2 pending 0x2378e80
DemandReceived::~DemandReceived() {
    /* XP2 assembly
    0x2378e20: push   r15
    0x2378e22: push   r14
    0x2378e24: push   rbx
    0x2378e25: mov    rbx,rdi
    0x2378e28: mov    rax,QWORD PTR [rip+0x17a7901]        # 3b20730 <vtable for GameEffects::Requirements::DemandReceived+0xf5780>
    0x2378e2f: add    rax,0x10
    0x2378e33: mov    QWORD PTR [rbx],rax
    0x2378e36: lea    r14,[rbx+0x88]
    0x2378e3d: mov    rdi,r14
    0x2378e40: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2378e45: mov    rdi,r14
    0x2378e48: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2378e4d: mov    rdi,rbx
    0x2378e50: pop    rbx
    0x2378e51: pop    r14
    0x2378e53: pop    r15
    0x2378e55: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2378e5a: mov    r15,rax
    0x2378e5d: mov    rdi,r14
    0x2378e60: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2378e65: mov    rdi,rbx
    0x2378e68: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2378e6d: mov    rdi,r15
    0x2378e70: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x2378e80: push   rbx
    0x2378e81: mov    rbx,rdi
    0x2378e84: call   1ea65e0 <GameEffects::Requirements::DemandReceived::~DemandReceived()@plt>
    0x2378e89: mov    rdi,rbx
    0x2378e8c: pop    rbx
    0x2378e8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2378e20);
}

} // namespace xp2::GameEffects::Requirements
