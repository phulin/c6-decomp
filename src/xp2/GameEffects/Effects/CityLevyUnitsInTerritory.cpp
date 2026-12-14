#include "xp2/GameEffects/Effects/CityLevyUnitsInTerritory.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x235eec0
const char * CityLevyUnitsInTerritory::GetTypeName() {
    /* XP2 assembly
    0x235eec0: lea    rax,[rip+0xb3aa20]        # 2e998e7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x41b7>
    0x235eec7: ret
    */
    xp2::unimplemented(0x235eec0);
}

// XP2 pending 0x235eed0
void CityLevyUnitsInTerritory::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x235eed0: ret
    */
    xp2::unimplemented(0x235eed0);
}

// XP2 pending 0x2433be0
CityLevyUnitsInTerritory::~CityLevyUnitsInTerritory() {
    /* XP2 assembly
    0x2433be0: push   rbx
    0x2433be1: mov    rbx,rdi
    0x2433be4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2433be9: mov    rdi,rbx
    0x2433bec: pop    rbx
    0x2433bed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2433be0);
}

// XP2 pending 0x24d2a70
CityLevyUnitsInTerritory::CityLevyUnitsInTerritory() {
    /* XP2 assembly
    0x24d2a70: push   rbx
    0x24d2a71: mov    rbx,rdi
    0x24d2a74: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24d2a79: mov    rax,QWORD PTR [rip+0x1636b00]        # 3b09580 <vtable for GameEffects::Effects::CityLevyUnitsInTerritory+0xc3928>
    0x24d2a80: add    rax,0x10
    0x24d2a84: mov    QWORD PTR [rbx],rax
    0x24d2a87: pop    rbx
    0x24d2a88: ret
    */
    xp2::unimplemented(0x24d2a70);
}

} // namespace xp2::GameEffects::Effects
