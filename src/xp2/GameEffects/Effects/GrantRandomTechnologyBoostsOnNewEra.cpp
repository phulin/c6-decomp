#include "xp2/GameEffects/Effects/GrantRandomTechnologyBoostsOnNewEra.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x236ce10
const char * GrantRandomTechnologyBoostsOnNewEra::GetTypeName() {
    /* XP2 assembly
    0x236ce10: lea    rax,[rip+0xb2e3cd]        # 2e9b1e4 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5ab4>
    0x236ce17: ret
    */
    xp2::unimplemented(0x236ce10);
}

// XP2 pending 0x236ce20
void GrantRandomTechnologyBoostsOnNewEra::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236ce20: ret
    */
    xp2::unimplemented(0x236ce20);
}

// XP2 pending 0x2434840
GrantRandomTechnologyBoostsOnNewEra::~GrantRandomTechnologyBoostsOnNewEra() {
    /* XP2 assembly
    0x2434840: push   rbx
    0x2434841: mov    rbx,rdi
    0x2434844: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434849: mov    rdi,rbx
    0x243484c: pop    rbx
    0x243484d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2434840);
}

// XP2 pending 0x24ee480
GrantRandomTechnologyBoostsOnNewEra::GrantRandomTechnologyBoostsOnNewEra() {
    /* XP2 assembly
    0x24ee480: push   rbx
    0x24ee481: mov    rbx,rdi
    0x24ee484: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24ee489: mov    rax,QWORD PTR [rip+0x162d4a0]        # 3b1b930 <vtable for GameEffects::Effects::GrantRandomTechnologyBoostsOnNewEra+0xd2768>
    0x24ee490: add    rax,0x10
    0x24ee494: mov    QWORD PTR [rbx],rax
    0x24ee497: pop    rbx
    0x24ee498: ret
    */
    xp2::unimplemented(0x24ee480);
}

} // namespace xp2::GameEffects::Effects
