#include "xp2/GameEffects/Requirements/PlayerIsSuzerain.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23c0610
const char * PlayerIsSuzerain::GetTypeName() {
    /* XP2 assembly
    0x23c0610: lea    rax,[rip+0xadfe99]        # 2ea04b0 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xad80>
    0x23c0617: ret
    */
    xp2::unimplemented(0x23c0610);
}

// XP2 pending 0x23c0620
void PlayerIsSuzerain::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23c0620: ret
    */
    xp2::unimplemented(0x23c0620);
}

// XP2 pending 0x23c0870
// XP2 pending 0x23c0940
PlayerIsSuzerain::~PlayerIsSuzerain() {
    /* XP2 assembly
    0x23c0870: push   r15
    0x23c0872: push   r14
    0x23c0874: push   r13
    0x23c0876: push   r12
    0x23c0878: push   rbx
    0x23c0879: mov    r13,rdi
    0x23c087c: mov    rax,QWORD PTR [rip+0x174d385]        # 3b0dc08 <vtable for GameEffects::Requirements::PlayerIsSuzerain+0xd94d8>
    0x23c0883: add    rax,0x10
    0x23c0887: mov    QWORD PTR [r13+0x0],rax
    0x23c088b: lea    r14,[r13+0x88]
    0x23c0892: mov    rdi,r14
    0x23c0895: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c089a: lea    r15,[r13+0xa8]
    0x23c08a1: mov    rdi,r15
    0x23c08a4: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c08a9: lea    r12,[r13+0x98]
    0x23c08b0: mov    rdi,r12
    0x23c08b3: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c08b8: lea    rbx,[r13+0xb8]
    0x23c08bf: mov    rdi,rbx
    0x23c08c2: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c08c7: mov    rdi,rbx
    0x23c08ca: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c08cf: mov    rdi,r15
    0x23c08d2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c08d7: mov    rdi,r12
    0x23c08da: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c08df: mov    rdi,r14
    0x23c08e2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c08e7: mov    rdi,r13
    0x23c08ea: pop    rbx
    0x23c08eb: pop    r12
    0x23c08ed: pop    r13
    0x23c08ef: pop    r14
    0x23c08f1: pop    r15
    0x23c08f3: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23c08f8: mov    rbx,rax
    0x23c08fb: lea    rdi,[r13+0xb8]
    0x23c0902: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c0907: lea    rdi,[r13+0xa8]
    0x23c090e: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c0913: lea    rdi,[r13+0x98]
    0x23c091a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c091f: mov    rdi,r14
    0x23c0922: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c0927: mov    rdi,r13
    0x23c092a: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23c092f: mov    rdi,rbx
    0x23c0932: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23c0940: push   rbx
    0x23c0941: mov    rbx,rdi
    0x23c0944: call   1e45c90 <GameEffects::Requirements::PlayerIsSuzerain::~PlayerIsSuzerain()@plt>
    0x23c0949: mov    rdi,rbx
    0x23c094c: pop    rbx
    0x23c094d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23c0870);
}

} // namespace xp2::GameEffects::Requirements
