#include "xp2/GameEffects/Effects/AdjustDistrictExtraRegionalYield.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x234a660
const char * AdjustDistrictExtraRegionalYield::GetTypeName() {
    /* XP2 assembly
    0x234a660: lea    rax,[rip+0xb4d2ee]        # 2e97955 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2225>
    0x234a667: ret
    */
    xp2::unimplemented(0x234a660);
}

// XP2 pending 0x234a670
void AdjustDistrictExtraRegionalYield::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234a670: ret
    */
    xp2::unimplemented(0x234a670);
}

// XP2 pending 0x2431920
AdjustDistrictExtraRegionalYield::~AdjustDistrictExtraRegionalYield() {
    /* XP2 assembly
    0x2431920: push   rbx
    0x2431921: mov    rbx,rdi
    0x2431924: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431929: mov    rdi,rbx
    0x243192c: pop    rbx
    0x243192d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2431920);
}

// XP2 pending 0x2482e90
AdjustDistrictExtraRegionalYield::AdjustDistrictExtraRegionalYield() {
    /* XP2 assembly
    0x2482e90: push   rbx
    0x2482e91: mov    rbx,rdi
    0x2482e94: call   1f9d890 <GameEffects::Effects::DistrictEffect::DistrictEffect()@plt>
    0x2482e99: mov    rax,QWORD PTR [rip+0x1683aa0]        # 3b06940 <vtable for GameEffects::Effects::AdjustDistrictExtraRegionalYield+0xc9fd8>
    0x2482ea0: add    rax,0x10
    0x2482ea4: mov    QWORD PTR [rbx],rax
    0x2482ea7: pop    rbx
    0x2482ea8: ret
    */
    xp2::unimplemented(0x2482e90);
}

} // namespace xp2::GameEffects::Effects
