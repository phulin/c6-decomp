#include "xp2/GameEffects/Requirements/FoundedNoReligion.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x2379c10
const char * FoundedNoReligion::GetTypeName() {
    /* XP2 assembly
    0x2379c10: lea    rax,[rip+0xb2226a]        # 2e9be81 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6751>
    0x2379c17: ret
    */
    xp2::unimplemented(0x2379c10);
}

// XP2 pending 0x2379c20
void FoundedNoReligion::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2379c20: ret
    */
    xp2::unimplemented(0x2379c20);
}

// XP2 pending 0x2379ce0
// XP2 pending 0x2379d40
FoundedNoReligion::~FoundedNoReligion() {
    /* XP2 assembly
    0x2379ce0: push   r15
    0x2379ce2: push   r14
    0x2379ce4: push   rbx
    0x2379ce5: mov    rbx,rdi
    0x2379ce8: mov    rax,QWORD PTR [rip+0x17905a9]        # 3b0a298 <vtable for GameEffects::Requirements::FoundedNoReligion+0xdeed8>
    0x2379cef: add    rax,0x10
    0x2379cf3: mov    QWORD PTR [rbx],rax
    0x2379cf6: lea    r14,[rbx+0x88]
    0x2379cfd: mov    rdi,r14
    0x2379d00: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2379d05: mov    rdi,r14
    0x2379d08: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2379d0d: mov    rdi,rbx
    0x2379d10: pop    rbx
    0x2379d11: pop    r14
    0x2379d13: pop    r15
    0x2379d15: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2379d1a: mov    r15,rax
    0x2379d1d: mov    rdi,r14
    0x2379d20: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2379d25: mov    rdi,rbx
    0x2379d28: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2379d2d: mov    rdi,r15
    0x2379d30: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x2379d40: push   rbx
    0x2379d41: mov    rbx,rdi
    0x2379d44: call   1f47b00 <GameEffects::Requirements::FoundedNoReligion::~FoundedNoReligion()@plt>
    0x2379d49: mov    rdi,rbx
    0x2379d4c: pop    rbx
    0x2379d4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2379ce0);
}

} // namespace xp2::GameEffects::Requirements
