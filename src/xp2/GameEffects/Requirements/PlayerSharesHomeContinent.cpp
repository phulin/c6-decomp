#include "xp2/GameEffects/Requirements/PlayerSharesHomeContinent.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23c2ed0
const char * PlayerSharesHomeContinent::GetTypeName() {
    /* XP2 assembly
    0x23c2ed0: lea    rax,[rip+0xadd748]        # 2ea061f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xaeef>
    0x23c2ed7: ret
    */
    xp2::unimplemented(0x23c2ed0);
}

// XP2 pending 0x23c2ee0
void PlayerSharesHomeContinent::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23c2ee0: ret
    */
    xp2::unimplemented(0x23c2ee0);
}

// XP2 pending 0x23c3130
// XP2 pending 0x23c3200
PlayerSharesHomeContinent::~PlayerSharesHomeContinent() {
    /* XP2 assembly
    0x23c3130: push   r15
    0x23c3132: push   r14
    0x23c3134: push   r13
    0x23c3136: push   r12
    0x23c3138: push   rbx
    0x23c3139: mov    r13,rdi
    0x23c313c: mov    rax,QWORD PTR [rip+0x1759c2d]        # 3b1cd70 <vtable for GameEffects::Requirements::PlayerSharesHomeContinent+0xe7ef0>
    0x23c3143: add    rax,0x10
    0x23c3147: mov    QWORD PTR [r13+0x0],rax
    0x23c314b: lea    r14,[r13+0x88]
    0x23c3152: mov    rdi,r14
    0x23c3155: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c315a: lea    r15,[r13+0x98]
    0x23c3161: mov    rdi,r15
    0x23c3164: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c3169: lea    r12,[r13+0xa8]
    0x23c3170: mov    rdi,r12
    0x23c3173: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c3178: lea    rbx,[r13+0xb8]
    0x23c317f: mov    rdi,rbx
    0x23c3182: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c3187: mov    rdi,rbx
    0x23c318a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c318f: mov    rdi,r12
    0x23c3192: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c3197: mov    rdi,r15
    0x23c319a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c319f: mov    rdi,r14
    0x23c31a2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c31a7: mov    rdi,r13
    0x23c31aa: pop    rbx
    0x23c31ab: pop    r12
    0x23c31ad: pop    r13
    0x23c31af: pop    r14
    0x23c31b1: pop    r15
    0x23c31b3: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23c31b8: mov    rbx,rax
    0x23c31bb: lea    rdi,[r13+0xb8]
    0x23c31c2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c31c7: lea    rdi,[r13+0xa8]
    0x23c31ce: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c31d3: lea    rdi,[r13+0x98]
    0x23c31da: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c31df: mov    rdi,r14
    0x23c31e2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c31e7: mov    rdi,r13
    0x23c31ea: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23c31ef: mov    rdi,rbx
    0x23c31f2: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23c3200: push   rbx
    0x23c3201: mov    rbx,rdi
    0x23c3204: call   1f8b550 <GameEffects::Requirements::PlayerSharesHomeContinent::~PlayerSharesHomeContinent()@plt>
    0x23c3209: mov    rdi,rbx
    0x23c320c: pop    rbx
    0x23c320d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23c3130);
}

} // namespace xp2::GameEffects::Requirements
