#include "xp2/GameEffects/Effects/AdjustDistrictExtraRegionalEntertainment.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x234a4a0
const char * AdjustDistrictExtraRegionalEntertainment::GetTypeName() {
    /* XP2 assembly
    0x234a4a0: lea    rax,[rip+0xb4d44e]        # 2e978f5 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x21c5>
    0x234a4a7: ret
    */
    xp2::unimplemented(0x234a4a0);
}

// XP2 pending 0x234a4b0
void AdjustDistrictExtraRegionalEntertainment::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234a4b0: ret
    */
    xp2::unimplemented(0x234a4b0);
}

// XP2 pending 0x24318e0
AdjustDistrictExtraRegionalEntertainment::~AdjustDistrictExtraRegionalEntertainment() {
    /* XP2 assembly
    0x24318e0: push   rbx
    0x24318e1: mov    rbx,rdi
    0x24318e4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24318e9: mov    rdi,rbx
    0x24318ec: pop    rbx
    0x24318ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24318e0);
}

// XP2 pending 0x24823d0
AdjustDistrictExtraRegionalEntertainment::AdjustDistrictExtraRegionalEntertainment() {
    /* XP2 assembly
    0x24823d0: push   rbx
    0x24823d1: mov    rbx,rdi
    0x24823d4: call   1f9d890 <GameEffects::Effects::DistrictEffect::DistrictEffect()@plt>
    0x24823d9: mov    rax,QWORD PTR [rip+0x1699c10]        # 3b1bff0 <vtable for GameEffects::Effects::AdjustDistrictExtraRegionalEntertainment+0xdf7c8>
    0x24823e0: add    rax,0x10
    0x24823e4: mov    QWORD PTR [rbx],rax
    0x24823e7: pop    rbx
    0x24823e8: ret
    */
    xp2::unimplemented(0x24823d0);
}

} // namespace xp2::GameEffects::Effects
