#include "xp2/GameEffects/Requirements/PlayerFoundedOurReligion.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x237ef10
const char * PlayerFoundedOurReligion::GetTypeName() {
    /* XP2 assembly
    0x237ef10: lea    rax,[rip+0xb1d5d3]        # 2e9c4ea <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6dba>
    0x237ef17: ret
    */
    xp2::unimplemented(0x237ef10);
}

// XP2 pending 0x237ef20
void PlayerFoundedOurReligion::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x237ef20: ret
    */
    xp2::unimplemented(0x237ef20);
}

// XP2 pending 0x237efe0
// XP2 pending 0x237f040
PlayerFoundedOurReligion::~PlayerFoundedOurReligion() {
    /* XP2 assembly
    0x237efe0: push   r15
    0x237efe2: push   r14
    0x237efe4: push   rbx
    0x237efe5: mov    rbx,rdi
    0x237efe8: mov    rax,QWORD PTR [rip+0x1794919]        # 3b13908 <vtable for GameEffects::Requirements::PlayerFoundedOurReligion+0xe76a8>
    0x237efef: add    rax,0x10
    0x237eff3: mov    QWORD PTR [rbx],rax
    0x237eff6: lea    r14,[rbx+0x88]
    0x237effd: mov    rdi,r14
    0x237f000: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x237f005: mov    rdi,r14
    0x237f008: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237f00d: mov    rdi,rbx
    0x237f010: pop    rbx
    0x237f011: pop    r14
    0x237f013: pop    r15
    0x237f015: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x237f01a: mov    r15,rax
    0x237f01d: mov    rdi,r14
    0x237f020: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237f025: mov    rdi,rbx
    0x237f028: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x237f02d: mov    rdi,r15
    0x237f030: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x237f040: push   rbx
    0x237f041: mov    rbx,rdi
    0x237f044: call   1ef3820 <GameEffects::Requirements::PlayerFoundedOurReligion::~PlayerFoundedOurReligion()@plt>
    0x237f049: mov    rdi,rbx
    0x237f04c: pop    rbx
    0x237f04d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x237efe0);
}

} // namespace xp2::GameEffects::Requirements
