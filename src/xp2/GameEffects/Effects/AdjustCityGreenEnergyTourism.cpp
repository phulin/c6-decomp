#include "xp2/GameEffects/Effects/AdjustCityGreenEnergyTourism.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23cee50
void AdjustCityGreenEnergyTourism::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23cee50: ret
    */
    xp2::unimplemented(0x23cee50);
}

// XP2 pending 0x2437670
AdjustCityGreenEnergyTourism::~AdjustCityGreenEnergyTourism() {
    /* XP2 assembly
    0x2437670: push   rbx
    0x2437671: mov    rbx,rdi
    0x2437674: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437679: mov    rdi,rbx
    0x243767c: pop    rbx
    0x243767d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437670);
}

// XP2 pending 0x25eb500
AdjustCityGreenEnergyTourism::AdjustCityGreenEnergyTourism() {
    /* XP2 assembly
    0x25eb500: push   rbx
    0x25eb501: mov    rbx,rdi
    0x25eb504: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x25eb509: mov    rax,QWORD PTR [rip+0x152cba0]        # 3b180b0 <vtable for GameEffects::Effects::AdjustCityGreenEnergyTourism+0xbf458>
    0x25eb510: add    rax,0x10
    0x25eb514: mov    QWORD PTR [rbx],rax
    0x25eb517: pop    rbx
    0x25eb518: ret
    */
    xp2::unimplemented(0x25eb500);
}

} // namespace xp2::GameEffects::Effects
