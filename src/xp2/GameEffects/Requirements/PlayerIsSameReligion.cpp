#include "xp2/GameEffects/Requirements/PlayerIsSameReligion.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23bf740
void PlayerIsSameReligion::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23bf740: ret
    */
    xp2::unimplemented(0x23bf740);
}

// XP2 pending 0x23bf800
// XP2 pending 0x23bf860
PlayerIsSameReligion::~PlayerIsSameReligion() {
    /* XP2 assembly
    0x23bf800: push   r15
    0x23bf802: push   r14
    0x23bf804: push   rbx
    0x23bf805: mov    rbx,rdi
    0x23bf808: mov    rax,QWORD PTR [rip+0x174fdd9]        # 3b0f5e8 <vtable for GameEffects::Requirements::PlayerIsSameReligion+0xdb128>
    0x23bf80f: add    rax,0x10
    0x23bf813: mov    QWORD PTR [rbx],rax
    0x23bf816: lea    r14,[rbx+0x88]
    0x23bf81d: mov    rdi,r14
    0x23bf820: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23bf825: mov    rdi,r14
    0x23bf828: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bf82d: mov    rdi,rbx
    0x23bf830: pop    rbx
    0x23bf831: pop    r14
    0x23bf833: pop    r15
    0x23bf835: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23bf83a: mov    r15,rax
    0x23bf83d: mov    rdi,r14
    0x23bf840: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bf845: mov    rdi,rbx
    0x23bf848: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23bf84d: mov    rdi,r15
    0x23bf850: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23bf860: push   rbx
    0x23bf861: mov    rbx,rdi
    0x23bf864: call   1e87190 <GameEffects::Requirements::PlayerIsSameReligion::~PlayerIsSameReligion()@plt>
    0x23bf869: mov    rdi,rbx
    0x23bf86c: pop    rbx
    0x23bf86d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23bf800);
}

} // namespace xp2::GameEffects::Requirements
