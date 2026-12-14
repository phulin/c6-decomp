#include "xp2/GameEffects/Requirements/HadFriendlyMeeting.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x237aad0
void HadFriendlyMeeting::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x237aad0: ret
    */
    xp2::unimplemented(0x237aad0);
}

// XP2 pending 0x237ab90
// XP2 pending 0x237abf0
HadFriendlyMeeting::~HadFriendlyMeeting() {
    /* XP2 assembly
    0x237ab90: push   r15
    0x237ab92: push   r14
    0x237ab94: push   rbx
    0x237ab95: mov    rbx,rdi
    0x237ab98: mov    rax,QWORD PTR [rip+0x179dbe1]        # 3b18780 <vtable for GameEffects::Requirements::HadFriendlyMeeting+0xecfb0>
    0x237ab9f: add    rax,0x10
    0x237aba3: mov    QWORD PTR [rbx],rax
    0x237aba6: lea    r14,[rbx+0x88]
    0x237abad: mov    rdi,r14
    0x237abb0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x237abb5: mov    rdi,r14
    0x237abb8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237abbd: mov    rdi,rbx
    0x237abc0: pop    rbx
    0x237abc1: pop    r14
    0x237abc3: pop    r15
    0x237abc5: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x237abca: mov    r15,rax
    0x237abcd: mov    rdi,r14
    0x237abd0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237abd5: mov    rdi,rbx
    0x237abd8: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x237abdd: mov    rdi,r15
    0x237abe0: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x237abf0: push   rbx
    0x237abf1: mov    rbx,rdi
    0x237abf4: call   1f6a520 <GameEffects::Requirements::HadFriendlyMeeting::~HadFriendlyMeeting()@plt>
    0x237abf9: mov    rdi,rbx
    0x237abfc: pop    rbx
    0x237abfd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x237ab90);
}

} // namespace xp2::GameEffects::Requirements
