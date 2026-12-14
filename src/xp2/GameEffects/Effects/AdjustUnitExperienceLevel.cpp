#include "xp2/GameEffects/Effects/AdjustUnitExperienceLevel.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2357490
const char * AdjustUnitExperienceLevel::GetTypeName() {
    /* XP2 assembly
    0x2357490: lea    rax,[rip+0xb418ef]        # 2e98d86 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3656>
    0x2357497: ret
    */
    xp2::unimplemented(0x2357490);
}

// XP2 pending 0x23574a0
void AdjustUnitExperienceLevel::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23574a0: ret
    */
    xp2::unimplemented(0x23574a0);
}

// XP2 pending 0x2432f30
AdjustUnitExperienceLevel::~AdjustUnitExperienceLevel() {
    /* XP2 assembly
    0x2432f30: push   rbx
    0x2432f31: mov    rbx,rdi
    0x2432f34: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432f39: mov    rdi,rbx
    0x2432f3c: pop    rbx
    0x2432f3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2432f30);
}

// XP2 pending 0x24b8250
AdjustUnitExperienceLevel::AdjustUnitExperienceLevel() {
    /* XP2 assembly
    0x24b8250: push   rbx
    0x24b8251: mov    rbx,rdi
    0x24b8254: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24b8259: mov    rax,QWORD PTR [rip+0x1657578]        # 3b0f7d8 <vtable for GameEffects::Effects::AdjustUnitExperienceLevel+0xccd40>
    0x24b8260: add    rax,0x10
    0x24b8264: mov    QWORD PTR [rbx],rax
    0x24b8267: pop    rbx
    0x24b8268: ret
    */
    xp2::unimplemented(0x24b8250);
}

} // namespace xp2::GameEffects::Effects
