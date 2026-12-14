#include "xp2/GameEffects/Effects/AdjustCityExtraAmenityForLuxuryDiversity.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23ce9d0
const char * AdjustCityExtraAmenityForLuxuryDiversity::GetTypeName() {
    /* XP2 assembly
    0x23ce9d0: lea    rax,[rip+0xa434a9]        # 2e11e80 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x3d0>
    0x23ce9d7: ret
    */
    xp2::unimplemented(0x23ce9d0);
}

// XP2 pending 0x23ce9e0
void AdjustCityExtraAmenityForLuxuryDiversity::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23ce9e0: ret
    */
    xp2::unimplemented(0x23ce9e0);
}

// XP2 pending 0x2437610
AdjustCityExtraAmenityForLuxuryDiversity::~AdjustCityExtraAmenityForLuxuryDiversity() {
    /* XP2 assembly
    0x2437610: push   rbx
    0x2437611: mov    rbx,rdi
    0x2437614: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437619: mov    rdi,rbx
    0x243761c: pop    rbx
    0x243761d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437610);
}

// XP2 pending 0x25ea4e0
AdjustCityExtraAmenityForLuxuryDiversity::AdjustCityExtraAmenityForLuxuryDiversity() {
    /* XP2 assembly
    0x25ea4e0: push   rbx
    0x25ea4e1: mov    rbx,rdi
    0x25ea4e4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x25ea4e9: mov    rax,QWORD PTR [rip+0x151d8c8]        # 3b07db8 <vtable for GameEffects::Effects::AdjustCityExtraAmenityForLuxuryDiversity+0xaf330>
    0x25ea4f0: add    rax,0x10
    0x25ea4f4: mov    QWORD PTR [rbx],rax
    0x25ea4f7: pop    rbx
    0x25ea4f8: ret
    */
    xp2::unimplemented(0x25ea4e0);
}

} // namespace xp2::GameEffects::Effects
