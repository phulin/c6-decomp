#include "xp2/GameEffects/Requirements/PlayerCanEverEarnGreatPersonClass.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23b8230
void PlayerCanEverEarnGreatPersonClass::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b8230: ret
    */
    xp2::unimplemented(0x23b8230);
}

// XP2 pending 0x23b8350
// XP2 pending 0x23b83b0
PlayerCanEverEarnGreatPersonClass::~PlayerCanEverEarnGreatPersonClass() {
    /* XP2 assembly
    0x23b8350: push   r15
    0x23b8352: push   r14
    0x23b8354: push   rbx
    0x23b8355: mov    rbx,rdi
    0x23b8358: mov    rax,QWORD PTR [rip+0x174fe61]        # 3b081c0 <vtable for GameEffects::Requirements::PlayerCanEverEarnGreatPersonClass+0xd52f0>
    0x23b835f: add    rax,0x10
    0x23b8363: mov    QWORD PTR [rbx],rax
    0x23b8366: lea    r14,[rbx+0x90]
    0x23b836d: mov    rdi,r14
    0x23b8370: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b8375: mov    rdi,r14
    0x23b8378: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b837d: mov    rdi,rbx
    0x23b8380: pop    rbx
    0x23b8381: pop    r14
    0x23b8383: pop    r15
    0x23b8385: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b838a: mov    r15,rax
    0x23b838d: mov    rdi,r14
    0x23b8390: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b8395: mov    rdi,rbx
    0x23b8398: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b839d: mov    rdi,r15
    0x23b83a0: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23b83b0: push   rbx
    0x23b83b1: mov    rbx,rdi
    0x23b83b4: call   1e7d210 <GameEffects::Requirements::PlayerCanEverEarnGreatPersonClass::~PlayerCanEverEarnGreatPersonClass()@plt>
    0x23b83b9: mov    rdi,rbx
    0x23b83bc: pop    rbx
    0x23b83bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23b8350);
}

} // namespace xp2::GameEffects::Requirements
