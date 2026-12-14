#include "xp2/GameEffects/Effects/AdjustCityNationalParkTourism.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23cf000
const char * AdjustCityNationalParkTourism::GetTypeName() {
    /* XP2 assembly
    0x23cf000: lea    rax,[rip+0xad32ee]        # 2ea22f5 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xcbc5>
    0x23cf007: ret
    */
    xp2::unimplemented(0x23cf000);
}

// XP2 pending 0x23cf010
void AdjustCityNationalParkTourism::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23cf010: ret
    */
    xp2::unimplemented(0x23cf010);
}

// XP2 pending 0x24376b0
AdjustCityNationalParkTourism::~AdjustCityNationalParkTourism() {
    /* XP2 assembly
    0x24376b0: push   rbx
    0x24376b1: mov    rbx,rdi
    0x24376b4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24376b9: mov    rdi,rbx
    0x24376bc: pop    rbx
    0x24376bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24376b0);
}

// XP2 pending 0x25ebfc0
AdjustCityNationalParkTourism::AdjustCityNationalParkTourism() {
    /* XP2 assembly
    0x25ebfc0: push   rbx
    0x25ebfc1: mov    rbx,rdi
    0x25ebfc4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x25ebfc9: mov    rax,QWORD PTR [rip+0x1533c70]        # 3b1fc40 <vtable for GameEffects::Effects::AdjustCityNationalParkTourism+0xc6ea8>
    0x25ebfd0: add    rax,0x10
    0x25ebfd4: mov    QWORD PTR [rbx],rax
    0x25ebfd7: pop    rbx
    0x25ebfd8: ret
    */
    xp2::unimplemented(0x25ebfc0);
}

} // namespace xp2::GameEffects::Effects
