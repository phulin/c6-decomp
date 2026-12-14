#include "xp2/GameEffects/Requirements/PlayerConqueringAllyingMinors.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23b8f60
const char * PlayerConqueringAllyingMinors::GetTypeName() {
    /* XP2 assembly
    0x23b8f60: lea    rax,[rip+0xae7071]        # 2e9ffd8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa8a8>
    0x23b8f67: ret
    */
    xp2::unimplemented(0x23b8f60);
}

// XP2 pending 0x23b8f70
void PlayerConqueringAllyingMinors::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b8f70: ret
    */
    xp2::unimplemented(0x23b8f70);
}

// XP2 pending 0x23b9150
// XP2 pending 0x23b9200
PlayerConqueringAllyingMinors::~PlayerConqueringAllyingMinors() {
    /* XP2 assembly
    0x23b9150: push   r15
    0x23b9152: push   r14
    0x23b9154: push   r12
    0x23b9156: push   rbx
    0x23b9157: push   rax
    0x23b9158: mov    r12,rdi
    0x23b915b: mov    rax,QWORD PTR [rip+0x1755ace]        # 3b0ec30 <vtable for GameEffects::Requirements::PlayerConqueringAllyingMinors+0xdbaf0>
    0x23b9162: add    rax,0x10
    0x23b9166: mov    QWORD PTR [r12],rax
    0x23b916a: lea    r14,[r12+0x88]
    0x23b9172: mov    rdi,r14
    0x23b9175: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b917a: lea    r15,[r12+0x98]
    0x23b9182: mov    rdi,r15
    0x23b9185: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b918a: lea    rbx,[r12+0xa8]
    0x23b9192: mov    rdi,rbx
    0x23b9195: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b919a: mov    rdi,rbx
    0x23b919d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b91a2: mov    rdi,r15
    0x23b91a5: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b91aa: mov    rdi,r14
    0x23b91ad: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b91b2: mov    rdi,r12
    0x23b91b5: add    rsp,0x8
    0x23b91b9: pop    rbx
    0x23b91ba: pop    r12
    0x23b91bc: pop    r14
    0x23b91be: pop    r15
    0x23b91c0: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b91c5: mov    rbx,rax
    0x23b91c8: lea    rdi,[r12+0xa8]
    0x23b91d0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b91d5: lea    rdi,[r12+0x98]
    0x23b91dd: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b91e2: mov    rdi,r14
    0x23b91e5: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b91ea: mov    rdi,r12
    0x23b91ed: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b91f2: mov    rdi,rbx
    0x23b91f5: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23b9200: push   rbx
    0x23b9201: mov    rbx,rdi
    0x23b9204: call   1ea8ed0 <GameEffects::Requirements::PlayerConqueringAllyingMinors::~PlayerConqueringAllyingMinors()@plt>
    0x23b9209: mov    rdi,rbx
    0x23b920c: pop    rbx
    0x23b920d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23b9150);
}

} // namespace xp2::GameEffects::Requirements
