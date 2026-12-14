#include "xp2/GameEffects/Effects/AdjustPlayerFreeResourceImport.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x234e880
const char * AdjustPlayerFreeResourceImport::GetTypeName() {
    /* XP2 assembly
    0x234e880: lea    rax,[rip+0xb49732]        # 2e97fb9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2889>
    0x234e887: ret
    */
    xp2::unimplemented(0x234e880);
}

// XP2 pending 0x234e890
void AdjustPlayerFreeResourceImport::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234e890: ret
    */
    xp2::unimplemented(0x234e890);
}

// XP2 pending 0x24320a0
AdjustPlayerFreeResourceImport::~AdjustPlayerFreeResourceImport() {
    /* XP2 assembly
    0x24320a0: push   rbx
    0x24320a1: mov    rbx,rdi
    0x24320a4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24320a9: mov    rdi,rbx
    0x24320ac: pop    rbx
    0x24320ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24320a0);
}

// XP2 pending 0x2495700
AdjustPlayerFreeResourceImport::AdjustPlayerFreeResourceImport() {
    /* XP2 assembly
    0x2495700: push   rbx
    0x2495701: mov    rbx,rdi
    0x2495704: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2495709: mov    rax,QWORD PTR [rip+0x1682430]        # 3b17b40 <vtable for GameEffects::Effects::AdjustPlayerFreeResourceImport+0xd8f88>
    0x2495710: add    rax,0x10
    0x2495714: mov    QWORD PTR [rbx],rax
    0x2495717: pop    rbx
    0x2495718: ret
    */
    xp2::unimplemented(0x2495700);
}

} // namespace xp2::GameEffects::Effects
