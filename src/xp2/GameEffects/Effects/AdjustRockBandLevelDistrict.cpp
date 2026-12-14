#include "xp2/GameEffects/Effects/AdjustRockBandLevelDistrict.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d6660
const char * AdjustRockBandLevelDistrict::GetTypeName() {
    /* XP2 assembly
    0x23d6660: lea    rax,[rip+0xacd26f]        # 2ea38d6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe1a6>
    0x23d6667: ret
    */
    xp2::unimplemented(0x23d6660);
}

// XP2 pending 0x23d6670
void AdjustRockBandLevelDistrict::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d6670: ret
    */
    xp2::unimplemented(0x23d6670);
}

// XP2 pending 0x2438260
AdjustRockBandLevelDistrict::~AdjustRockBandLevelDistrict() {
    /* XP2 assembly
    0x2438260: push   rbx
    0x2438261: mov    rbx,rdi
    0x2438264: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438269: mov    rdi,rbx
    0x243826c: pop    rbx
    0x243826d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2438260);
}

// XP2 pending 0x260ace0
AdjustRockBandLevelDistrict::AdjustRockBandLevelDistrict() {
    /* XP2 assembly
    0x260ace0: push   rbx
    0x260ace1: mov    rbx,rdi
    0x260ace4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x260ace9: mov    rax,QWORD PTR [rip+0x1513c50]        # 3b1e940 <vtable for GameEffects::Effects::AdjustRockBandLevelDistrict+0xc22b8>
    0x260acf0: add    rax,0x10
    0x260acf4: mov    QWORD PTR [rbx],rax
    0x260acf7: pop    rbx
    0x260acf8: ret
    */
    xp2::unimplemented(0x260ace0);
}

} // namespace xp2::GameEffects::Effects
