#include "xp2/GameEffects/Requirements/PlayerNotCompetingMinors.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23c1700
const char * PlayerNotCompetingMinors::GetTypeName() {
    /* XP2 assembly
    0x23c1700: lea    rax,[rip+0xadee24]        # 2ea052b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xadfb>
    0x23c1707: ret
    */
    xp2::unimplemented(0x23c1700);
}

// XP2 pending 0x23c1710
void PlayerNotCompetingMinors::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23c1710: ret
    */
    xp2::unimplemented(0x23c1710);
}

// XP2 pending 0x23c17d0
// XP2 pending 0x23c1830
PlayerNotCompetingMinors::~PlayerNotCompetingMinors() {
    /* XP2 assembly
    0x23c17d0: push   r15
    0x23c17d2: push   r14
    0x23c17d4: push   rbx
    0x23c17d5: mov    rbx,rdi
    0x23c17d8: mov    rax,QWORD PTR [rip+0x1745eb1]        # 3b07690 <vtable for GameEffects::Requirements::PlayerNotCompetingMinors+0xd2cf0>
    0x23c17df: add    rax,0x10
    0x23c17e3: mov    QWORD PTR [rbx],rax
    0x23c17e6: lea    r14,[rbx+0x88]
    0x23c17ed: mov    rdi,r14
    0x23c17f0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c17f5: mov    rdi,r14
    0x23c17f8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c17fd: mov    rdi,rbx
    0x23c1800: pop    rbx
    0x23c1801: pop    r14
    0x23c1803: pop    r15
    0x23c1805: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23c180a: mov    r15,rax
    0x23c180d: mov    rdi,r14
    0x23c1810: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c1815: mov    rdi,rbx
    0x23c1818: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23c181d: mov    rdi,r15
    0x23c1820: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23c1830: push   rbx
    0x23c1831: mov    rbx,rdi
    0x23c1834: call   1e7f9b0 <GameEffects::Requirements::PlayerNotCompetingMinors::~PlayerNotCompetingMinors()@plt>
    0x23c1839: mov    rdi,rbx
    0x23c183c: pop    rbx
    0x23c183d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23c17d0);
}

} // namespace xp2::GameEffects::Requirements
