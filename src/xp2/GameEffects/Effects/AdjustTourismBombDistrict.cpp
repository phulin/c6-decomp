#include "xp2/GameEffects/Effects/AdjustTourismBombDistrict.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d7080
const char * AdjustTourismBombDistrict::GetTypeName() {
    /* XP2 assembly
    0x23d7080: lea    rax,[rip+0xacca0d]        # 2ea3a94 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe364>
    0x23d7087: ret
    */
    xp2::unimplemented(0x23d7080);
}

// XP2 pending 0x23d7090
void AdjustTourismBombDistrict::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d7090: ret
    */
    xp2::unimplemented(0x23d7090);
}

// XP2 pending 0x24383a0
AdjustTourismBombDistrict::~AdjustTourismBombDistrict() {
    /* XP2 assembly
    0x24383a0: push   rbx
    0x24383a1: mov    rbx,rdi
    0x24383a4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24383a9: mov    rdi,rbx
    0x24383ac: pop    rbx
    0x24383ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24383a0);
}

// XP2 pending 0x260e2a0
AdjustTourismBombDistrict::AdjustTourismBombDistrict() {
    /* XP2 assembly
    0x260e2a0: push   rbx
    0x260e2a1: mov    rbx,rdi
    0x260e2a4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x260e2a9: mov    rax,QWORD PTR [rip+0x14fd9f8]        # 3b0bca8 <vtable for GameEffects::Effects::AdjustTourismBombDistrict+0xaefe0>
    0x260e2b0: add    rax,0x10
    0x260e2b4: mov    QWORD PTR [rbx],rax
    0x260e2b7: pop    rbx
    0x260e2b8: ret
    */
    xp2::unimplemented(0x260e2a0);
}

} // namespace xp2::GameEffects::Effects
