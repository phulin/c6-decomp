#include "xp2/GameEffects/Requirements/TeamHasHighestScore.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23932b0
const char * TeamHasHighestScore::GetTypeName() {
    /* XP2 assembly
    0x23932b0: lea    rax,[rip+0xb0a1e6]        # 2e9d49d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7d6d>
    0x23932b7: ret
    */
    xp2::unimplemented(0x23932b0);
}

// XP2 pending 0x23932c0
void TeamHasHighestScore::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23932c0: ret
    */
    xp2::unimplemented(0x23932c0);
}

// XP2 pending 0x2393520
TeamHasHighestScore::~TeamHasHighestScore() {
    /* XP2 assembly
    0x2393520: push   rbx
    0x2393521: mov    rbx,rdi
    0x2393524: call   1f88800 <GameEffects::Requirements::TeamHasHighestScore::~TeamHasHighestScore()@plt>
    0x2393529: mov    rdi,rbx
    0x239352c: pop    rbx
    0x239352d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2393520);
}

} // namespace xp2::GameEffects::Requirements
