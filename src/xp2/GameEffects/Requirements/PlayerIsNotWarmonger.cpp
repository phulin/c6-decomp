#include "xp2/GameEffects/Requirements/PlayerIsNotWarmonger.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x2386830
void PlayerIsNotWarmonger::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2386830: ret
    */
    xp2::unimplemented(0x2386830);
}

// XP2 pending 0x2386a10
// XP2 pending 0x2386a70
PlayerIsNotWarmonger::~PlayerIsNotWarmonger() {
    /* XP2 assembly
    0x2386a10: push   r15
    0x2386a12: push   r14
    0x2386a14: push   rbx
    0x2386a15: mov    rbx,rdi
    0x2386a18: mov    rax,QWORD PTR [rip+0x17853b9]        # 3b0bdd8 <vtable for GameEffects::Requirements::PlayerIsNotWarmonger+0xde7f8>
    0x2386a1f: add    rax,0x10
    0x2386a23: mov    QWORD PTR [rbx],rax
    0x2386a26: lea    r14,[rbx+0x88]
    0x2386a2d: mov    rdi,r14
    0x2386a30: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2386a35: mov    rdi,r14
    0x2386a38: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2386a3d: mov    rdi,rbx
    0x2386a40: pop    rbx
    0x2386a41: pop    r14
    0x2386a43: pop    r15
    0x2386a45: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2386a4a: mov    r15,rax
    0x2386a4d: mov    rdi,r14
    0x2386a50: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2386a55: mov    rdi,rbx
    0x2386a58: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2386a5d: mov    rdi,r15
    0x2386a60: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x2386a70: push   rbx
    0x2386a71: mov    rbx,rdi
    0x2386a74: call   1ef0390 <GameEffects::Requirements::PlayerIsNotWarmonger::~PlayerIsNotWarmonger()@plt>
    0x2386a79: mov    rdi,rbx
    0x2386a7c: pop    rbx
    0x2386a7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2386a10);
}

} // namespace xp2::GameEffects::Requirements
