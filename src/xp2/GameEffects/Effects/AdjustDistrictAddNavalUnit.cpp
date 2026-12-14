#include "xp2/GameEffects/Effects/AdjustDistrictAddNavalUnit.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23cfbe0
const char * AdjustDistrictAddNavalUnit::GetTypeName() {
    /* XP2 assembly
    0x23cfbe0: lea    rax,[rip+0xad29b2]        # 2ea2599 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xce69>
    0x23cfbe7: ret
    */
    xp2::unimplemented(0x23cfbe0);
}

// XP2 pending 0x23cfbf0
void AdjustDistrictAddNavalUnit::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23cfbf0: ret
    */
    xp2::unimplemented(0x23cfbf0);
}

// XP2 pending 0x2437830
AdjustDistrictAddNavalUnit::~AdjustDistrictAddNavalUnit() {
    /* XP2 assembly
    0x2437830: push   rbx
    0x2437831: mov    rbx,rdi
    0x2437834: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437839: mov    rdi,rbx
    0x243783c: pop    rbx
    0x243783d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437830);
}

// XP2 pending 0x25f0000
AdjustDistrictAddNavalUnit::AdjustDistrictAddNavalUnit() {
    /* XP2 assembly
    0x25f0000: push   rbx
    0x25f0001: mov    rbx,rdi
    0x25f0004: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25f0009: mov    rax,QWORD PTR [rip+0x1528908]        # 3b18918 <vtable for GameEffects::Effects::AdjustDistrictAddNavalUnit+0xbf410>
    0x25f0010: add    rax,0x10
    0x25f0014: mov    QWORD PTR [rbx],rax
    0x25f0017: pop    rbx
    0x25f0018: ret
    */
    xp2::unimplemented(0x25f0000);
}

} // namespace xp2::GameEffects::Effects
