#include "xp2/GameEffects/Requirements/PlayerTourismLead.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23c34a0
const char * PlayerTourismLead::GetTypeName() {
    /* XP2 assembly
    0x23c34a0: lea    rax,[rip+0xadd1a1]        # 2ea0648 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xaf18>
    0x23c34a7: ret
    */
    xp2::unimplemented(0x23c34a0);
}

// XP2 pending 0x23c34b0
void PlayerTourismLead::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23c34b0: ret
    */
    xp2::unimplemented(0x23c34b0);
}

// XP2 pending 0x23c3650
// XP2 pending 0x23c36b0
PlayerTourismLead::~PlayerTourismLead() {
    /* XP2 assembly
    0x23c3650: push   r15
    0x23c3652: push   r14
    0x23c3654: push   rbx
    0x23c3655: mov    rbx,rdi
    0x23c3658: mov    rax,QWORD PTR [rip+0x175ca51]        # 3b200b0 <vtable for GameEffects::Requirements::PlayerTourismLead+0xeb160>
    0x23c365f: add    rax,0x10
    0x23c3663: mov    QWORD PTR [rbx],rax
    0x23c3666: lea    r14,[rbx+0x90]
    0x23c366d: mov    rdi,r14
    0x23c3670: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c3675: mov    rdi,r14
    0x23c3678: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c367d: mov    rdi,rbx
    0x23c3680: pop    rbx
    0x23c3681: pop    r14
    0x23c3683: pop    r15
    0x23c3685: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23c368a: mov    r15,rax
    0x23c368d: mov    rdi,r14
    0x23c3690: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c3695: mov    rdi,rbx
    0x23c3698: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23c369d: mov    rdi,r15
    0x23c36a0: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23c36b0: push   rbx
    0x23c36b1: mov    rbx,rdi
    0x23c36b4: call   1f119c0 <GameEffects::Requirements::PlayerTourismLead::~PlayerTourismLead()@plt>
    0x23c36b9: mov    rdi,rbx
    0x23c36bc: pop    rbx
    0x23c36bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23c3650);
}

} // namespace xp2::GameEffects::Requirements
