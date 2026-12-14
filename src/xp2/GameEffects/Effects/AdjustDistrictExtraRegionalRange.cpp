#include "xp2/GameEffects/Effects/AdjustDistrictExtraRegionalRange.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x234a580
const char * AdjustDistrictExtraRegionalRange::GetTypeName() {
    /* XP2 assembly
    0x234a580: lea    rax,[rip+0xb4d3a2]        # 2e97929 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x21f9>
    0x234a587: ret
    */
    xp2::unimplemented(0x234a580);
}

// XP2 pending 0x234a590
void AdjustDistrictExtraRegionalRange::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234a590: ret
    */
    xp2::unimplemented(0x234a590);
}

// XP2 pending 0x2431900
AdjustDistrictExtraRegionalRange::~AdjustDistrictExtraRegionalRange() {
    /* XP2 assembly
    0x2431900: push   rbx
    0x2431901: mov    rbx,rdi
    0x2431904: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431909: mov    rdi,rbx
    0x243190c: pop    rbx
    0x243190d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2431900);
}

// XP2 pending 0x2482930
AdjustDistrictExtraRegionalRange::AdjustDistrictExtraRegionalRange() {
    /* XP2 assembly
    0x2482930: push   rbx
    0x2482931: mov    rbx,rdi
    0x2482934: call   1f9d890 <GameEffects::Effects::DistrictEffect::DistrictEffect()@plt>
    0x2482939: mov    rax,QWORD PTR [rip+0x168d7e8]        # 3b10128 <vtable for GameEffects::Effects::AdjustDistrictExtraRegionalRange+0xd3860>
    0x2482940: add    rax,0x10
    0x2482944: mov    QWORD PTR [rbx],rax
    0x2482947: pop    rbx
    0x2482948: ret
    */
    xp2::unimplemented(0x2482930);
}

} // namespace xp2::GameEffects::Effects
