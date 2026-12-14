#include "xp2/GameEffects/Requirements/GameVictoryEnabled.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x237a9f0
const char * GameVictoryEnabled::GetTypeName() {
    /* XP2 assembly
    0x237a9f0: lea    rax,[rip+0xb2158b]        # 2e9bf82 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6852>
    0x237a9f7: ret
    */
    xp2::unimplemented(0x237a9f0);
}

// XP2 pending 0x237aa00
void GameVictoryEnabled::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x237aa00: ret
    */
    xp2::unimplemented(0x237aa00);
}

// XP2 pending 0x24350c0
GameVictoryEnabled::~GameVictoryEnabled() {
    /* XP2 assembly
    0x24350c0: push   rbx
    0x24350c1: mov    rbx,rdi
    0x24350c4: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x24350c9: mov    rdi,rbx
    0x24350cc: pop    rbx
    0x24350cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24350c0);
}

// XP2 pending 0x2510df0
GameVictoryEnabled::GameVictoryEnabled() {
    /* XP2 assembly
    0x2510df0: push   rbx
    0x2510df1: mov    rbx,rdi
    0x2510df4: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x2510df9: mov    rax,QWORD PTR [rip+0x1607728]        # 3b18528 <vtable for GameEffects::Requirements::GameVictoryEnabled+0xcc9c0>
    0x2510e00: add    rax,0x10
    0x2510e04: mov    QWORD PTR [rbx],rax
    0x2510e07: pop    rbx
    0x2510e08: ret
    */
    xp2::unimplemented(0x2510df0);
}

} // namespace xp2::GameEffects::Requirements
