#include "xp2/GameEffects/Requirements/PlayerGotGreatPerson.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23bb0b0
void PlayerGotGreatPerson::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23bb0b0: ret
    */
    xp2::unimplemented(0x23bb0b0);
}

// XP2 pending 0x23bb240
// XP2 pending 0x23bb2a0
PlayerGotGreatPerson::~PlayerGotGreatPerson() {
    /* XP2 assembly
    0x23bb240: push   r15
    0x23bb242: push   r14
    0x23bb244: push   rbx
    0x23bb245: mov    rbx,rdi
    0x23bb248: mov    rax,QWORD PTR [rip+0x174de89]        # 3b090d8 <vtable for GameEffects::Requirements::PlayerGotGreatPerson+0xd5b88>
    0x23bb24f: add    rax,0x10
    0x23bb253: mov    QWORD PTR [rbx],rax
    0x23bb256: lea    r14,[rbx+0x90]
    0x23bb25d: mov    rdi,r14
    0x23bb260: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23bb265: mov    rdi,r14
    0x23bb268: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bb26d: mov    rdi,rbx
    0x23bb270: pop    rbx
    0x23bb271: pop    r14
    0x23bb273: pop    r15
    0x23bb275: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23bb27a: mov    r15,rax
    0x23bb27d: mov    rdi,r14
    0x23bb280: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bb285: mov    rdi,rbx
    0x23bb288: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23bb28d: mov    rdi,r15
    0x23bb290: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23bb2a0: push   rbx
    0x23bb2a1: mov    rbx,rdi
    0x23bb2a4: call   1ec6020 <GameEffects::Requirements::PlayerGotGreatPerson::~PlayerGotGreatPerson()@plt>
    0x23bb2a9: mov    rdi,rbx
    0x23bb2ac: pop    rbx
    0x23bb2ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23bb240);
}

} // namespace xp2::GameEffects::Requirements
