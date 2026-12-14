#include "xp2/GameEffects/Effects/AdjustUnitsReligiousStrengthByRelionType.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d8740
const char * AdjustUnitsReligiousStrengthByRelionType::GetTypeName() {
    /* XP2 assembly
    0x23d8740: lea    rax,[rip+0xacb75e]        # 2ea3ea5 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe775>
    0x23d8747: ret
    */
    xp2::unimplemented(0x23d8740);
}

// XP2 pending 0x23d8750
void AdjustUnitsReligiousStrengthByRelionType::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d8750: ret
    */
    xp2::unimplemented(0x23d8750);
}

// XP2 pending 0x24386c0
AdjustUnitsReligiousStrengthByRelionType::~AdjustUnitsReligiousStrengthByRelionType() {
    /* XP2 assembly
    0x24386c0: push   rbx
    0x24386c1: mov    rbx,rdi
    0x24386c4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24386c9: mov    rdi,rbx
    0x24386cc: pop    rbx
    0x24386cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24386c0);
}

// XP2 pending 0x2615900
AdjustUnitsReligiousStrengthByRelionType::AdjustUnitsReligiousStrengthByRelionType() {
    /* XP2 assembly
    0x2615900: push   rbx
    0x2615901: mov    rbx,rdi
    0x2615904: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2615909: mov    rax,QWORD PTR [rip+0x1501858]        # 3b17168 <vtable for GameEffects::Effects::AdjustUnitsReligiousStrengthByRelionType+0xb96f0>
    0x2615910: add    rax,0x10
    0x2615914: mov    QWORD PTR [rbx],rax
    0x2615917: pop    rbx
    0x2615918: ret
    */
    xp2::unimplemented(0x2615900);
}

} // namespace xp2::GameEffects::Effects
