#include "xp2/GameEffects/Requirements/PlayerIsEmergencyMemberWithScore.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23f3b40
const char * PlayerIsEmergencyMemberWithScore::GetTypeName() {
    /* XP2 assembly
    0x23f3b40: lea    rax,[rip+0xab1a5a]        # 2ea55a1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xfe71>
    0x23f3b47: ret
    */
    xp2::unimplemented(0x23f3b40);
}

// XP2 pending 0x23f3b50
void PlayerIsEmergencyMemberWithScore::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23f3b50: ret
    */
    xp2::unimplemented(0x23f3b50);
}

// XP2 pending 0x2438dc0
PlayerIsEmergencyMemberWithScore::~PlayerIsEmergencyMemberWithScore() {
    /* XP2 assembly
    0x2438dc0: push   rbx
    0x2438dc1: mov    rbx,rdi
    0x2438dc4: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2438dc9: mov    rdi,rbx
    0x2438dcc: pop    rbx
    0x2438dcd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2438dc0);
}

// XP2 pending 0x2632cc0
PlayerIsEmergencyMemberWithScore::PlayerIsEmergencyMemberWithScore() {
    /* XP2 assembly
    0x2632cc0: push   rbx
    0x2632cc1: mov    rbx,rdi
    0x2632cc4: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x2632cc9: mov    rax,QWORD PTR [rip+0x14e7ff0]        # 3b1acc0 <vtable for GameEffects::Requirements::PlayerIsEmergencyMemberWithScore+0xbaed8>
    0x2632cd0: add    rax,0x10
    0x2632cd4: mov    QWORD PTR [rbx],rax
    0x2632cd7: pop    rbx
    0x2632cd8: ret
    */
    xp2::unimplemented(0x2632cc0);
}

} // namespace xp2::GameEffects::Requirements
