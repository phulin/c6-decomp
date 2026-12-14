#include "xp2/GameEffects/Effects/AdjustUnitPostTourismBombLoyalty.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d8660
const char * AdjustUnitPostTourismBombLoyalty::GetTypeName() {
    /* XP2 assembly
    0x23d8660: lea    rax,[rip+0xacb811]        # 2ea3e78 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe748>
    0x23d8667: ret
    */
    xp2::unimplemented(0x23d8660);
}

// XP2 pending 0x23d8670
void AdjustUnitPostTourismBombLoyalty::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d8670: ret
    */
    xp2::unimplemented(0x23d8670);
}

// XP2 pending 0x24386a0
AdjustUnitPostTourismBombLoyalty::~AdjustUnitPostTourismBombLoyalty() {
    /* XP2 assembly
    0x24386a0: push   rbx
    0x24386a1: mov    rbx,rdi
    0x24386a4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24386a9: mov    rdi,rbx
    0x24386ac: pop    rbx
    0x24386ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24386a0);
}

// XP2 pending 0x26153a0
AdjustUnitPostTourismBombLoyalty::AdjustUnitPostTourismBombLoyalty() {
    /* XP2 assembly
    0x26153a0: push   rbx
    0x26153a1: mov    rbx,rdi
    0x26153a4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x26153a9: mov    rax,QWORD PTR [rip+0x15037d8]        # 3b18b88 <vtable for GameEffects::Effects::AdjustUnitPostTourismBombLoyalty+0xbb1b0>
    0x26153b0: add    rax,0x10
    0x26153b4: mov    QWORD PTR [rbx],rax
    0x26153b7: pop    rbx
    0x26153b8: ret
    */
    xp2::unimplemented(0x26153a0);
}

} // namespace xp2::GameEffects::Effects
