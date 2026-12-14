#include "xp2/GameEffects/Effects/NoCultureBorderExpansion.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23dd460
const char * NoCultureBorderExpansion::GetTypeName() {
    /* XP2 assembly
    0x23dd460: lea    rax,[rip+0xac70f8]        # 2ea455f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xee2f>
    0x23dd467: ret
    */
    xp2::unimplemented(0x23dd460);
}

// XP2 pending 0x23dd470
void NoCultureBorderExpansion::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23dd470: ret
    */
    xp2::unimplemented(0x23dd470);
}

// XP2 pending 0x2438be0
NoCultureBorderExpansion::~NoCultureBorderExpansion() {
    /* XP2 assembly
    0x2438be0: push   rbx
    0x2438be1: mov    rbx,rdi
    0x2438be4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438be9: mov    rdi,rbx
    0x2438bec: pop    rbx
    0x2438bed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2438be0);
}

// XP2 pending 0x2620160
NoCultureBorderExpansion::NoCultureBorderExpansion() {
    /* XP2 assembly
    0x2620160: push   rbx
    0x2620161: mov    rbx,rdi
    0x2620164: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2620169: mov    rax,QWORD PTR [rip+0x14e8438]        # 3b085a8 <vtable for GameEffects::Effects::NoCultureBorderExpansion+0xa9700>
    0x2620170: add    rax,0x10
    0x2620174: mov    QWORD PTR [rbx],rax
    0x2620177: pop    rbx
    0x2620178: ret
    */
    xp2::unimplemented(0x2620160);
}

} // namespace xp2::GameEffects::Effects
