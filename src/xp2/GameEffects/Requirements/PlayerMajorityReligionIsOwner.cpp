#include "xp2/GameEffects/Requirements/PlayerMajorityReligionIsOwner.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23873e0
const char * PlayerMajorityReligionIsOwner::GetTypeName() {
    /* XP2 assembly
    0x23873e0: lea    rax,[rip+0xb15770]        # 2e9cb57 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7427>
    0x23873e7: ret
    */
    xp2::unimplemented(0x23873e0);
}

// XP2 pending 0x23873f0
void PlayerMajorityReligionIsOwner::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23873f0: ret
    */
    xp2::unimplemented(0x23873f0);
}

// XP2 pending 0x23874b0
// XP2 pending 0x2387510
PlayerMajorityReligionIsOwner::~PlayerMajorityReligionIsOwner() {
    /* XP2 assembly
    0x23874b0: push   r15
    0x23874b2: push   r14
    0x23874b4: push   rbx
    0x23874b5: mov    rbx,rdi
    0x23874b8: mov    rax,QWORD PTR [rip+0x1792d61]        # 3b1a220 <vtable for GameEffects::Requirements::PlayerMajorityReligionIsOwner+0xecaa0>
    0x23874bf: add    rax,0x10
    0x23874c3: mov    QWORD PTR [rbx],rax
    0x23874c6: lea    r14,[rbx+0x88]
    0x23874cd: mov    rdi,r14
    0x23874d0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23874d5: mov    rdi,r14
    0x23874d8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23874dd: mov    rdi,rbx
    0x23874e0: pop    rbx
    0x23874e1: pop    r14
    0x23874e3: pop    r15
    0x23874e5: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23874ea: mov    r15,rax
    0x23874ed: mov    rdi,r14
    0x23874f0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23874f5: mov    rdi,rbx
    0x23874f8: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23874fd: mov    rdi,r15
    0x2387500: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x2387510: push   rbx
    0x2387511: mov    rbx,rdi
    0x2387514: call   1ec9ce0 <GameEffects::Requirements::PlayerMajorityReligionIsOwner::~PlayerMajorityReligionIsOwner()@plt>
    0x2387519: mov    rdi,rbx
    0x238751c: pop    rbx
    0x238751d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23874b0);
}

} // namespace xp2::GameEffects::Requirements
