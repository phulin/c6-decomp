#include "xp2/GameEffects/Requirements/DenouncedFriend.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x2379340
void DenouncedFriend::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2379340: ret
    */
    xp2::unimplemented(0x2379340);
}

// XP2 pending 0x2379400
// XP2 pending 0x2379460
DenouncedFriend::~DenouncedFriend() {
    /* XP2 assembly
    0x2379400: push   r15
    0x2379402: push   r14
    0x2379404: push   rbx
    0x2379405: mov    rbx,rdi
    0x2379408: mov    rax,QWORD PTR [rip+0x179f009]        # 3b18418 <vtable for GameEffects::Requirements::DenouncedFriend+0xed2c8>
    0x237940f: add    rax,0x10
    0x2379413: mov    QWORD PTR [rbx],rax
    0x2379416: lea    r14,[rbx+0x88]
    0x237941d: mov    rdi,r14
    0x2379420: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2379425: mov    rdi,r14
    0x2379428: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237942d: mov    rdi,rbx
    0x2379430: pop    rbx
    0x2379431: pop    r14
    0x2379433: pop    r15
    0x2379435: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x237943a: mov    r15,rax
    0x237943d: mov    rdi,r14
    0x2379440: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2379445: mov    rdi,rbx
    0x2379448: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x237944d: mov    rdi,r15
    0x2379450: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x2379460: push   rbx
    0x2379461: mov    rbx,rdi
    0x2379464: call   1f949b0 <GameEffects::Requirements::DenouncedFriend::~DenouncedFriend()@plt>
    0x2379469: mov    rdi,rbx
    0x237946c: pop    rbx
    0x237946d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2379400);
}

} // namespace xp2::GameEffects::Requirements
