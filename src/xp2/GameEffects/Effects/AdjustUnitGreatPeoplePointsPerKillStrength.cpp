#include "xp2/GameEffects/Effects/AdjustUnitGreatPeoplePointsPerKillStrength.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2357e60
const char * AdjustUnitGreatPeoplePointsPerKillStrength::GetTypeName() {
    /* XP2 assembly
    0x2357e60: lea    rax,[rip+0xb41068]        # 2e98ecf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x379f>
    0x2357e67: ret
    */
    xp2::unimplemented(0x2357e60);
}

// XP2 pending 0x2357e70
void AdjustUnitGreatPeoplePointsPerKillStrength::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2357e70: ret
    */
    xp2::unimplemented(0x2357e70);
}

// XP2 pending 0x24330a0
AdjustUnitGreatPeoplePointsPerKillStrength::~AdjustUnitGreatPeoplePointsPerKillStrength() {
    /* XP2 assembly
    0x24330a0: push   rbx
    0x24330a1: mov    rbx,rdi
    0x24330a4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24330a9: mov    rdi,rbx
    0x24330ac: pop    rbx
    0x24330ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24330a0);
}

// XP2 pending 0x24bb810
AdjustUnitGreatPeoplePointsPerKillStrength::AdjustUnitGreatPeoplePointsPerKillStrength() {
    /* XP2 assembly
    0x24bb810: push   rbx
    0x24bb811: mov    rbx,rdi
    0x24bb814: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24bb819: mov    rax,QWORD PTR [rip+0x164a4e0]        # 3b05d00 <vtable for GameEffects::Effects::AdjustUnitGreatPeoplePointsPerKillStrength+0xc2c28>
    0x24bb820: add    rax,0x10
    0x24bb824: mov    QWORD PTR [rbx],rax
    0x24bb827: pop    rbx
    0x24bb828: ret
    */
    xp2::unimplemented(0x24bb810);
}

} // namespace xp2::GameEffects::Effects
