#include "xp2/GameEffects/Requirements/PlayerHandicapAtOrAbove.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x237f450
const char * PlayerHandicapAtOrAbove::GetTypeName() {
    /* XP2 assembly
    0x237f450: lea    rax,[rip+0xb1d0f6]        # 2e9c54d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6e1d>
    0x237f457: ret
    */
    xp2::unimplemented(0x237f450);
}

// XP2 pending 0x237f460
void PlayerHandicapAtOrAbove::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x237f460: ret
    */
    xp2::unimplemented(0x237f460);
}

// XP2 pending 0x2435220
PlayerHandicapAtOrAbove::~PlayerHandicapAtOrAbove() {
    /* XP2 assembly
    0x2435220: push   rbx
    0x2435221: mov    rbx,rdi
    0x2435224: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2435229: mov    rdi,rbx
    0x243522c: pop    rbx
    0x243522d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2435220);
}

// XP2 pending 0x251e450
PlayerHandicapAtOrAbove::PlayerHandicapAtOrAbove() {
    /* XP2 assembly
    0x251e450: push   rbx
    0x251e451: mov    rbx,rdi
    0x251e454: call   1ec2360 <GameEffects::Requirements::SimpleRequirement::SimpleRequirement()@plt>
    0x251e459: mov    rax,QWORD PTR [rip+0x1602b40]        # 3b20fa0 <vtable for GameEffects::Requirements::PlayerHandicapAtOrAbove+0xd48b8>
    0x251e460: add    rax,0x10
    0x251e464: mov    QWORD PTR [rbx],rax
    0x251e467: pop    rbx
    0x251e468: ret
    */
    xp2::unimplemented(0x251e450);
}

} // namespace xp2::GameEffects::Requirements
