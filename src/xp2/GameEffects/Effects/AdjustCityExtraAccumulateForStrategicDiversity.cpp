#include "xp2/GameEffects/Effects/AdjustCityExtraAccumulateForStrategicDiversity.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23ce7d0
const char * AdjustCityExtraAccumulateForStrategicDiversity::GetTypeName() {
    /* XP2 assembly
    0x23ce7d0: lea    rax,[rip+0xad3a57]        # 2ea222e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xcafe>
    0x23ce7d7: ret
    */
    xp2::unimplemented(0x23ce7d0);
}

// XP2 pending 0x23ce7e0
void AdjustCityExtraAccumulateForStrategicDiversity::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23ce7e0: ret
    */
    xp2::unimplemented(0x23ce7e0);
}

// XP2 pending 0x24375d0
AdjustCityExtraAccumulateForStrategicDiversity::~AdjustCityExtraAccumulateForStrategicDiversity() {
    /* XP2 assembly
    0x24375d0: push   rbx
    0x24375d1: mov    rbx,rdi
    0x24375d4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24375d9: mov    rdi,rbx
    0x24375dc: pop    rbx
    0x24375dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24375d0);
}

// XP2 pending 0x25e9a20
AdjustCityExtraAccumulateForStrategicDiversity::AdjustCityExtraAccumulateForStrategicDiversity() {
    /* XP2 assembly
    0x25e9a20: push   rbx
    0x25e9a21: mov    rbx,rdi
    0x25e9a24: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x25e9a29: mov    rax,QWORD PTR [rip+0x1537030]        # 3b20a60 <vtable for GameEffects::Effects::AdjustCityExtraAccumulateForStrategicDiversity+0xc8118>
    0x25e9a30: add    rax,0x10
    0x25e9a34: mov    QWORD PTR [rbx],rax
    0x25e9a37: pop    rbx
    0x25e9a38: ret
    */
    xp2::unimplemented(0x25e9a20);
}

} // namespace xp2::GameEffects::Effects
