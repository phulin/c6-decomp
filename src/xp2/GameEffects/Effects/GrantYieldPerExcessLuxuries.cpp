#include "xp2/GameEffects/Effects/GrantYieldPerExcessLuxuries.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x236ef10
const char * GrantYieldPerExcessLuxuries::GetTypeName() {
    /* XP2 assembly
    0x236ef10: lea    rax,[rip+0xb2c4ef]        # 2e9b406 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5cd6>
    0x236ef17: ret
    */
    xp2::unimplemented(0x236ef10);
}

// XP2 pending 0x236ef20
void GrantYieldPerExcessLuxuries::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236ef20: ret
    */
    xp2::unimplemented(0x236ef20);
}

// XP2 pending 0x2434a70
GrantYieldPerExcessLuxuries::~GrantYieldPerExcessLuxuries() {
    /* XP2 assembly
    0x2434a70: push   rbx
    0x2434a71: mov    rbx,rdi
    0x2434a74: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434a79: mov    rdi,rbx
    0x2434a7c: pop    rbx
    0x2434a7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2434a70);
}

// XP2 pending 0x24f3060
GrantYieldPerExcessLuxuries::GrantYieldPerExcessLuxuries() {
    /* XP2 assembly
    0x24f3060: push   rbx
    0x24f3061: mov    rbx,rdi
    0x24f3064: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24f3069: mov    rax,QWORD PTR [rip+0x161e820]        # 3b11890 <vtable for GameEffects::Effects::GrantYieldPerExcessLuxuries+0xc7e28>
    0x24f3070: add    rax,0x10
    0x24f3074: mov    QWORD PTR [rbx],rax
    0x24f3077: pop    rbx
    0x24f3078: ret
    */
    xp2::unimplemented(0x24f3060);
}

} // namespace xp2::GameEffects::Effects
