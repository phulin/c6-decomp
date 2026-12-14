#include "xp2/GameEffects/Effects/AdjustCityEntertainment.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23ce600
const char * AdjustCityEntertainment::GetTypeName() {
    /* XP2 assembly
    0x23ce600: lea    rax,[rip+0xa43832]        # 2e11e39 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x389>
    0x23ce607: ret
    */
    xp2::unimplemented(0x23ce600);
}

// XP2 pending 0x23ce610
void AdjustCityEntertainment::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23ce610: ret
    */
    xp2::unimplemented(0x23ce610);
}

// XP2 pending 0x2437590
AdjustCityEntertainment::~AdjustCityEntertainment() {
    /* XP2 assembly
    0x2437590: push   rbx
    0x2437591: mov    rbx,rdi
    0x2437594: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437599: mov    rdi,rbx
    0x243759c: pop    rbx
    0x243759d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437590);
}

// XP2 pending 0x25e8f60
AdjustCityEntertainment::AdjustCityEntertainment() {
    /* XP2 assembly
    0x25e8f60: push   rbx
    0x25e8f61: mov    rbx,rdi
    0x25e8f64: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x25e8f69: mov    rax,QWORD PTR [rip+0x1523f88]        # 3b0cef8 <vtable for GameEffects::Effects::AdjustCityEntertainment+0xb46f0>
    0x25e8f70: add    rax,0x10
    0x25e8f74: mov    QWORD PTR [rbx],rax
    0x25e8f77: pop    rbx
    0x25e8f78: ret
    */
    xp2::unimplemented(0x25e8f60);
}

} // namespace xp2::GameEffects::Effects
