#include "xp2/GameEffects/Requirements/PlayerGotLowTierScoreInEmergency.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23f2fd0
const char * PlayerGotLowTierScoreInEmergency::GetTypeName() {
    /* XP2 assembly
    0x23f2fd0: lea    rax,[rip+0xab24ea]        # 2ea54c1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xfd91>
    0x23f2fd7: ret
    */
    xp2::unimplemented(0x23f2fd0);
}

// XP2 pending 0x23f2fe0
void PlayerGotLowTierScoreInEmergency::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23f2fe0: ret
    */
    xp2::unimplemented(0x23f2fe0);
}

// XP2 pending 0x2438da0
PlayerGotLowTierScoreInEmergency::~PlayerGotLowTierScoreInEmergency() {
    /* XP2 assembly
    0x2438da0: push   rbx
    0x2438da1: mov    rbx,rdi
    0x2438da4: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2438da9: mov    rdi,rbx
    0x2438dac: pop    rbx
    0x2438dad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2438da0);
}

// XP2 pending 0x2630c80
PlayerGotLowTierScoreInEmergency::PlayerGotLowTierScoreInEmergency() {
    /* XP2 assembly
    0x2630c80: push   rbx
    0x2630c81: mov    rbx,rdi
    0x2630c84: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x2630c89: mov    rax,QWORD PTR [rip+0x14e5678]        # 3b16308 <vtable for GameEffects::Requirements::PlayerGotLowTierScoreInEmergency+0xb6660>
    0x2630c90: add    rax,0x10
    0x2630c94: mov    QWORD PTR [rbx],rax
    0x2630c97: pop    rbx
    0x2630c98: ret
    */
    xp2::unimplemented(0x2630c80);
}

} // namespace xp2::GameEffects::Requirements
