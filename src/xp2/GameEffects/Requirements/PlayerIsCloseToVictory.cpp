#include "xp2/GameEffects/Requirements/PlayerIsCloseToVictory.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x2385f10
// XP2 pending 0x2385f70
PlayerIsCloseToVictory::~PlayerIsCloseToVictory() {
    /* XP2 assembly
    0x2385f10: push   r15
    0x2385f12: push   r14
    0x2385f14: push   rbx
    0x2385f15: mov    rbx,rdi
    0x2385f18: mov    rax,QWORD PTR [rip+0x1791f01]        # 3b17e20 <vtable for GameEffects::Requirements::PlayerIsCloseToVictory+0xeaab0>
    0x2385f1f: add    rax,0x10
    0x2385f23: mov    QWORD PTR [rbx],rax
    0x2385f26: lea    r14,[rbx+0x88]
    0x2385f2d: mov    rdi,r14
    0x2385f30: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2385f35: mov    rdi,r14
    0x2385f38: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2385f3d: mov    rdi,rbx
    0x2385f40: pop    rbx
    0x2385f41: pop    r14
    0x2385f43: pop    r15
    0x2385f45: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2385f4a: mov    r15,rax
    0x2385f4d: mov    rdi,r14
    0x2385f50: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2385f55: mov    rdi,rbx
    0x2385f58: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2385f5d: mov    rdi,r15
    0x2385f60: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x2385f70: push   rbx
    0x2385f71: mov    rbx,rdi
    0x2385f74: call   1f4c7b0 <GameEffects::Requirements::PlayerIsCloseToVictory::~PlayerIsCloseToVictory()@plt>
    0x2385f79: mov    rdi,rbx
    0x2385f7c: pop    rbx
    0x2385f7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2385f10);
}

// XP2 pending 0x2386050
void PlayerIsCloseToVictory::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2386050: ret
    */
    xp2::unimplemented(0x2386050);
}

} // namespace xp2::GameEffects::Requirements
