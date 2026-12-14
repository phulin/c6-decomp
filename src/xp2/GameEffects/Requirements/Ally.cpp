#include "xp2/GameEffects/Requirements/Ally.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x2373f10
// XP2 pending 0x2373f70
Ally::~Ally() {
    /* XP2 assembly
    0x2373f10: push   r15
    0x2373f12: push   r14
    0x2373f14: push   rbx
    0x2373f15: mov    rbx,rdi
    0x2373f18: mov    rax,QWORD PTR [rip+0x17ac269]        # 3b20188 <vtable for GameEffects::Requirements::Ally+0xf60a8>
    0x2373f1f: add    rax,0x10
    0x2373f23: mov    QWORD PTR [rbx],rax
    0x2373f26: lea    r14,[rbx+0x88]
    0x2373f2d: mov    rdi,r14
    0x2373f30: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2373f35: mov    rdi,r14
    0x2373f38: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2373f3d: mov    rdi,rbx
    0x2373f40: pop    rbx
    0x2373f41: pop    r14
    0x2373f43: pop    r15
    0x2373f45: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2373f4a: mov    r15,rax
    0x2373f4d: mov    rdi,r14
    0x2373f50: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2373f55: mov    rdi,rbx
    0x2373f58: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2373f5d: mov    rdi,r15
    0x2373f60: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x2373f70: push   rbx
    0x2373f71: mov    rbx,rdi
    0x2373f74: call   1ec1da0 <GameEffects::Requirements::Ally::~Ally()@plt>
    0x2373f79: mov    rdi,rbx
    0x2373f7c: pop    rbx
    0x2373f7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2373f10);
}

// XP2 pending 0x2373fa0
void Ally::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2373fa0: ret
    */
    xp2::unimplemented(0x2373fa0);
}

} // namespace xp2::GameEffects::Requirements
