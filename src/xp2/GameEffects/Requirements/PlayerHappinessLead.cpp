#include "xp2/GameEffects/Requirements/PlayerHappinessLead.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23bb420
const char * PlayerHappinessLead::GetTypeName() {
    /* XP2 assembly
    0x23bb420: lea    rax,[rip+0xae4d05]        # 2ea012c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa9fc>
    0x23bb427: ret
    */
    xp2::unimplemented(0x23bb420);
}

// XP2 pending 0x23bb430
void PlayerHappinessLead::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23bb430: ret
    */
    xp2::unimplemented(0x23bb430);
}

// XP2 pending 0x23bb7f0
// XP2 pending 0x23bb8e0
PlayerHappinessLead::~PlayerHappinessLead() {
    /* XP2 assembly
    0x23bb7f0: push   rbp
    0x23bb7f1: push   r15
    0x23bb7f3: push   r14
    0x23bb7f5: push   r13
    0x23bb7f7: push   r12
    0x23bb7f9: push   rbx
    0x23bb7fa: push   rax
    0x23bb7fb: mov    rbx,rdi
    0x23bb7fe: mov    rax,QWORD PTR [rip+0x1763603]        # 3b1ee08 <vtable for GameEffects::Requirements::PlayerHappinessLead+0xeb7e8>
    0x23bb805: add    rax,0x10
    0x23bb809: mov    QWORD PTR [rbx],rax
    0x23bb80c: lea    r14,[rbx+0x90]
    0x23bb813: mov    rdi,r14
    0x23bb816: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23bb81b: lea    r15,[rbx+0xa0]
    0x23bb822: mov    rdi,r15
    0x23bb825: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23bb82a: lea    r12,[rbx+0xb0]
    0x23bb831: mov    rdi,r12
    0x23bb834: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23bb839: lea    r13,[rbx+0xc0]
    0x23bb840: mov    rdi,r13
    0x23bb843: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23bb848: lea    rbp,[rbx+0xd0]
    0x23bb84f: mov    rdi,rbp
    0x23bb852: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23bb857: mov    rdi,rbp
    0x23bb85a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bb85f: mov    rdi,r13
    0x23bb862: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bb867: mov    rdi,r12
    0x23bb86a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bb86f: mov    rdi,r15
    0x23bb872: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bb877: mov    rdi,r14
    0x23bb87a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bb87f: mov    rdi,rbx
    0x23bb882: add    rsp,0x8
    0x23bb886: pop    rbx
    0x23bb887: pop    r12
    0x23bb889: pop    r13
    0x23bb88b: pop    r14
    0x23bb88d: pop    r15
    0x23bb88f: pop    rbp
    0x23bb890: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23bb895: mov    rbp,rax
    0x23bb898: lea    rdi,[rbx+0xd0]
    0x23bb89f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bb8a4: lea    rdi,[rbx+0xc0]
    0x23bb8ab: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bb8b0: lea    rdi,[rbx+0xb0]
    0x23bb8b7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bb8bc: lea    rdi,[rbx+0xa0]
    0x23bb8c3: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bb8c8: mov    rdi,r14
    0x23bb8cb: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bb8d0: mov    rdi,rbx
    0x23bb8d3: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23bb8d8: mov    rdi,rbp
    0x23bb8db: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23bb8e0: push   rbx
    0x23bb8e1: mov    rbx,rdi
    0x23bb8e4: call   1effc40 <GameEffects::Requirements::PlayerHappinessLead::~PlayerHappinessLead()@plt>
    0x23bb8e9: mov    rdi,rbx
    0x23bb8ec: pop    rbx
    0x23bb8ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23bb7f0);
}

} // namespace xp2::GameEffects::Requirements
