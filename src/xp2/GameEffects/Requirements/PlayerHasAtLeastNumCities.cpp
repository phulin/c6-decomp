#include "xp2/GameEffects/Requirements/PlayerHasAtLeastNumCities.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23bc000
const char * PlayerHasAtLeastNumCities::GetTypeName() {
    /* XP2 assembly
    0x23bc000: lea    rax,[rip+0xae418f]        # 2ea0196 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xaa66>
    0x23bc007: ret
    */
    xp2::unimplemented(0x23bc000);
}

// XP2 pending 0x23bc010
void PlayerHasAtLeastNumCities::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23bc010: ret
    */
    xp2::unimplemented(0x23bc010);
}

// XP2 pending 0x23bc2e0
// XP2 pending 0x23bc3b0
PlayerHasAtLeastNumCities::~PlayerHasAtLeastNumCities() {
    /* XP2 assembly
    0x23bc2e0: push   r15
    0x23bc2e2: push   r14
    0x23bc2e4: push   r13
    0x23bc2e6: push   r12
    0x23bc2e8: push   rbx
    0x23bc2e9: mov    r13,rdi
    0x23bc2ec: mov    rax,QWORD PTR [rip+0x176364d]        # 3b1f940 <vtable for GameEffects::Requirements::PlayerHasAtLeastNumCities+0xec180>
    0x23bc2f3: add    rax,0x10
    0x23bc2f7: mov    QWORD PTR [r13+0x0],rax
    0x23bc2fb: lea    r14,[r13+0x88]
    0x23bc302: mov    rdi,r14
    0x23bc305: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23bc30a: lea    r15,[r13+0x98]
    0x23bc311: mov    rdi,r15
    0x23bc314: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23bc319: lea    r12,[r13+0xa8]
    0x23bc320: mov    rdi,r12
    0x23bc323: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23bc328: lea    rbx,[r13+0xb8]
    0x23bc32f: mov    rdi,rbx
    0x23bc332: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23bc337: mov    rdi,rbx
    0x23bc33a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bc33f: mov    rdi,r12
    0x23bc342: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bc347: mov    rdi,r15
    0x23bc34a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bc34f: mov    rdi,r14
    0x23bc352: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bc357: mov    rdi,r13
    0x23bc35a: pop    rbx
    0x23bc35b: pop    r12
    0x23bc35d: pop    r13
    0x23bc35f: pop    r14
    0x23bc361: pop    r15
    0x23bc363: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23bc368: mov    rbx,rax
    0x23bc36b: lea    rdi,[r13+0xb8]
    0x23bc372: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bc377: lea    rdi,[r13+0xa8]
    0x23bc37e: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bc383: lea    rdi,[r13+0x98]
    0x23bc38a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bc38f: mov    rdi,r14
    0x23bc392: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bc397: mov    rdi,r13
    0x23bc39a: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23bc39f: mov    rdi,rbx
    0x23bc3a2: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23bc3b0: push   rbx
    0x23bc3b1: mov    rbx,rdi
    0x23bc3b4: call   1f07520 <GameEffects::Requirements::PlayerHasAtLeastNumCities::~PlayerHasAtLeastNumCities()@plt>
    0x23bc3b9: mov    rdi,rbx
    0x23bc3bc: pop    rbx
    0x23bc3bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23bc2e0);
}

} // namespace xp2::GameEffects::Requirements
