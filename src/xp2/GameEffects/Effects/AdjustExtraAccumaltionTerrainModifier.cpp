#include "xp2/GameEffects/Effects/AdjustExtraAccumaltionTerrainModifier.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d01c0
const char * AdjustExtraAccumaltionTerrainModifier::GetTypeName() {
    /* XP2 assembly
    0x23d01c0: lea    rax,[rip+0xad2498]        # 2ea265f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xcf2f>
    0x23d01c7: ret
    */
    xp2::unimplemented(0x23d01c0);
}

// XP2 pending 0x23d01d0
void AdjustExtraAccumaltionTerrainModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d01d0: ret
    */
    xp2::unimplemented(0x23d01d0);
}

// XP2 pending 0x24378d0
AdjustExtraAccumaltionTerrainModifier::~AdjustExtraAccumaltionTerrainModifier() {
    /* XP2 assembly
    0x24378d0: push   rbx
    0x24378d1: mov    rbx,rdi
    0x24378d4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24378d9: mov    rdi,rbx
    0x24378dc: pop    rbx
    0x24378dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24378d0);
}

// XP2 pending 0x25f1ae0
AdjustExtraAccumaltionTerrainModifier::AdjustExtraAccumaltionTerrainModifier() {
    /* XP2 assembly
    0x25f1ae0: push   rbx
    0x25f1ae1: mov    rbx,rdi
    0x25f1ae4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x25f1ae9: mov    rax,QWORD PTR [rip+0x152a1e8]        # 3b1bcd8 <vtable for GameEffects::Effects::AdjustExtraAccumaltionTerrainModifier+0xc24b0>
    0x25f1af0: add    rax,0x10
    0x25f1af4: mov    QWORD PTR [rbx],rax
    0x25f1af7: pop    rbx
    0x25f1af8: ret
    */
    xp2::unimplemented(0x25f1ae0);
}

} // namespace xp2::GameEffects::Effects
