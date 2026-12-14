#include "xp2/GameEffects/Requirements/PlayerGotFirstPlaceInEmergency.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23f2e50
const char * PlayerGotFirstPlaceInEmergency::GetTypeName() {
    /* XP2 assembly
    0x23f2e50: lea    rax,[rip+0xab2606]        # 2ea545d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xfd2d>
    0x23f2e57: ret
    */
    xp2::unimplemented(0x23f2e50);
}

// XP2 pending 0x23f2e60
void PlayerGotFirstPlaceInEmergency::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23f2e60: ret
    */
    xp2::unimplemented(0x23f2e60);
}

// XP2 pending 0x2438d60
PlayerGotFirstPlaceInEmergency::~PlayerGotFirstPlaceInEmergency() {
    /* XP2 assembly
    0x2438d60: push   rbx
    0x2438d61: mov    rbx,rdi
    0x2438d64: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2438d69: mov    rdi,rbx
    0x2438d6c: pop    rbx
    0x2438d6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2438d60);
}

// XP2 pending 0x262fcc0
PlayerGotFirstPlaceInEmergency::PlayerGotFirstPlaceInEmergency() {
    /* XP2 assembly
    0x262fcc0: push   rbx
    0x262fcc1: mov    rbx,rdi
    0x262fcc4: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x262fcc9: mov    rax,QWORD PTR [rip+0x14ee5e0]        # 3b1e2b0 <vtable for GameEffects::Requirements::PlayerGotFirstPlaceInEmergency+0xbe7c8>
    0x262fcd0: add    rax,0x10
    0x262fcd4: mov    QWORD PTR [rbx],rax
    0x262fcd7: pop    rbx
    0x262fcd8: ret
    */
    xp2::unimplemented(0x262fcc0);
}

} // namespace xp2::GameEffects::Requirements
