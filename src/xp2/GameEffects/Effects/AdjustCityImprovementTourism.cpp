#include "xp2/GameEffects/Effects/AdjustCityImprovementTourism.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23cef20
const char * AdjustCityImprovementTourism::GetTypeName() {
    /* XP2 assembly
    0x23cef20: lea    rax,[rip+0xa431e6]        # 2e1210d <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x65d>
    0x23cef27: ret
    */
    xp2::unimplemented(0x23cef20);
}

// XP2 pending 0x23cef30
void AdjustCityImprovementTourism::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23cef30: ret
    */
    xp2::unimplemented(0x23cef30);
}

// XP2 pending 0x2437690
AdjustCityImprovementTourism::~AdjustCityImprovementTourism() {
    /* XP2 assembly
    0x2437690: push   rbx
    0x2437691: mov    rbx,rdi
    0x2437694: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437699: mov    rdi,rbx
    0x243769c: pop    rbx
    0x243769d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437690);
}

// XP2 pending 0x25eba60
AdjustCityImprovementTourism::AdjustCityImprovementTourism() {
    /* XP2 assembly
    0x25eba60: push   rbx
    0x25eba61: mov    rbx,rdi
    0x25eba64: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x25eba69: mov    rax,QWORD PTR [rip+0x152f8f8]        # 3b1b368 <vtable for GameEffects::Effects::AdjustCityImprovementTourism+0xc2670>
    0x25eba70: add    rax,0x10
    0x25eba74: mov    QWORD PTR [rbx],rax
    0x25eba77: pop    rbx
    0x25eba78: ret
    */
    xp2::unimplemented(0x25eba60);
}

} // namespace xp2::GameEffects::Effects
