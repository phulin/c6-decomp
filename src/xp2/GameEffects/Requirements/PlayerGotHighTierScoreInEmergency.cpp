#include "xp2/GameEffects/Requirements/PlayerGotHighTierScoreInEmergency.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23f2f10
const char * PlayerGotHighTierScoreInEmergency::GetTypeName() {
    /* XP2 assembly
    0x23f2f10: lea    rax,[rip+0xab2576]        # 2ea548d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xfd5d>
    0x23f2f17: ret
    */
    xp2::unimplemented(0x23f2f10);
}

// XP2 pending 0x23f2f20
void PlayerGotHighTierScoreInEmergency::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23f2f20: ret
    */
    xp2::unimplemented(0x23f2f20);
}

// XP2 pending 0x2438d80
PlayerGotHighTierScoreInEmergency::~PlayerGotHighTierScoreInEmergency() {
    /* XP2 assembly
    0x2438d80: push   rbx
    0x2438d81: mov    rbx,rdi
    0x2438d84: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2438d89: mov    rdi,rbx
    0x2438d8c: pop    rbx
    0x2438d8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2438d80);
}

// XP2 pending 0x26304a0
PlayerGotHighTierScoreInEmergency::PlayerGotHighTierScoreInEmergency() {
    /* XP2 assembly
    0x26304a0: push   rbx
    0x26304a1: mov    rbx,rdi
    0x26304a4: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x26304a9: mov    rax,QWORD PTR [rip+0x14d76d0]        # 3b07b80 <vtable for GameEffects::Requirements::PlayerGotHighTierScoreInEmergency+0xa7fb8>
    0x26304b0: add    rax,0x10
    0x26304b4: mov    QWORD PTR [rbx],rax
    0x26304b7: pop    rbx
    0x26304b8: ret
    */
    xp2::unimplemented(0x26304a0);
}

} // namespace xp2::GameEffects::Requirements
