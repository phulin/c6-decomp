#include "xp2/GameEffects/Requirements/TeamDominationVictory.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23c9040
const char * TeamDominationVictory::GetTypeName() {
    /* XP2 assembly
    0x23c9040: lea    rax,[rip+0xad7afb]        # 2ea0b42 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xb412>
    0x23c9047: ret
    */
    xp2::unimplemented(0x23c9040);
}

// XP2 pending 0x23c9050
void TeamDominationVictory::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23c9050: ret
    */
    xp2::unimplemented(0x23c9050);
}

// XP2 pending 0x23c95d0
TeamDominationVictory::~TeamDominationVictory() {
    /* XP2 assembly
    0x23c95d0: push   rbx
    0x23c95d1: mov    rbx,rdi
    0x23c95d4: call   1e573f0 <GameEffects::Requirements::TeamDominationVictory::~TeamDominationVictory()@plt>
    0x23c95d9: mov    rdi,rbx
    0x23c95dc: pop    rbx
    0x23c95dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23c95d0);
}

} // namespace xp2::GameEffects::Requirements
