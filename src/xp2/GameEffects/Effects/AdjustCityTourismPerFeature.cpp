#include "xp2/GameEffects/Effects/AdjustCityTourismPerFeature.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23cf4f0
const char * AdjustCityTourismPerFeature::GetTypeName() {
    /* XP2 assembly
    0x23cf4f0: lea    rax,[rip+0xa42c62]        # 2e12159 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x6a9>
    0x23cf4f7: ret
    */
    xp2::unimplemented(0x23cf4f0);
}

// XP2 pending 0x23cf500
void AdjustCityTourismPerFeature::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23cf500: ret
    */
    xp2::unimplemented(0x23cf500);
}

// XP2 pending 0x2437770
AdjustCityTourismPerFeature::~AdjustCityTourismPerFeature() {
    /* XP2 assembly
    0x2437770: push   rbx
    0x2437771: mov    rbx,rdi
    0x2437774: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437779: mov    rdi,rbx
    0x243777c: pop    rbx
    0x243777d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437770);
}

// XP2 pending 0x25edfc0
AdjustCityTourismPerFeature::AdjustCityTourismPerFeature() {
    /* XP2 assembly
    0x25edfc0: push   rbx
    0x25edfc1: mov    rbx,rdi
    0x25edfc4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x25edfc9: mov    rax,QWORD PTR [rip+0x151da38]        # 3b0ba08 <vtable for GameEffects::Effects::AdjustCityTourismPerFeature+0xb28b0>
    0x25edfd0: add    rax,0x10
    0x25edfd4: mov    QWORD PTR [rbx],rax
    0x25edfd7: pop    rbx
    0x25edfd8: ret
    */
    xp2::unimplemented(0x25edfc0);
}

} // namespace xp2::GameEffects::Effects
