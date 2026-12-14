#include "xp2/GameEffects/Requirements/PlayerHasResourceImproved.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23f3090
const char * PlayerHasResourceImproved::GetTypeName() {
    /* XP2 assembly
    0x23f3090: lea    rax,[rip+0xab245d]        # 2ea54f4 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xfdc4>
    0x23f3097: ret
    */
    xp2::unimplemented(0x23f3090);
}

// XP2 pending 0x23f30a0
void PlayerHasResourceImproved::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23f30a0: ret
    */
    xp2::unimplemented(0x23f30a0);
}

// XP2 pending 0x23f31c0
// XP2 pending 0x23f3220
PlayerHasResourceImproved::~PlayerHasResourceImproved() {
    /* XP2 assembly
    0x23f31c0: push   r15
    0x23f31c2: push   r14
    0x23f31c4: push   rbx
    0x23f31c5: mov    rbx,rdi
    0x23f31c8: mov    rax,QWORD PTR [rip+0x1718be1]        # 3b0bdb0 <vtable for GameEffects::Requirements::PlayerHasResourceImproved+0xd3db0>
    0x23f31cf: add    rax,0x10
    0x23f31d3: mov    QWORD PTR [rbx],rax
    0x23f31d6: lea    r14,[rbx+0x90]
    0x23f31dd: mov    rdi,r14
    0x23f31e0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23f31e5: mov    rdi,r14
    0x23f31e8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23f31ed: mov    rdi,rbx
    0x23f31f0: pop    rbx
    0x23f31f1: pop    r14
    0x23f31f3: pop    r15
    0x23f31f5: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23f31fa: mov    r15,rax
    0x23f31fd: mov    rdi,r14
    0x23f3200: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23f3205: mov    rdi,rbx
    0x23f3208: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23f320d: mov    rdi,r15
    0x23f3210: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23f3220: push   rbx
    0x23f3221: mov    rbx,rdi
    0x23f3224: call   1eb2860 <GameEffects::Requirements::PlayerHasResourceImproved::~PlayerHasResourceImproved()@plt>
    0x23f3229: mov    rdi,rbx
    0x23f322c: pop    rbx
    0x23f322d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23f31c0);
}

} // namespace xp2::GameEffects::Requirements
