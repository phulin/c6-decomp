#include "xp2/GameEffects/Effects/AdjustCityGoldFromCitizens.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a2d50
const char * AdjustCityGoldFromCitizens::GetTypeName() {
    /* XP2 assembly
    0x23a2d50: lea    rax,[rip+0xa6f1ad]        # 2e11f04 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x454>
    0x23a2d57: ret
    */
    xp2::unimplemented(0x23a2d50);
}

// XP2 pending 0x23a2d60
void AdjustCityGoldFromCitizens::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a2d60: ret
    */
    xp2::unimplemented(0x23a2d60);
}

// XP2 pending 0x2435a90
AdjustCityGoldFromCitizens::~AdjustCityGoldFromCitizens() {
    /* XP2 assembly
    0x2435a90: push   rbx
    0x2435a91: mov    rbx,rdi
    0x2435a94: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435a99: mov    rdi,rbx
    0x2435a9c: pop    rbx
    0x2435a9d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2435a90);
}

// XP2 pending 0x2579790
AdjustCityGoldFromCitizens::AdjustCityGoldFromCitizens() {
    /* XP2 assembly
    0x2579790: push   rbx
    0x2579791: mov    rbx,rdi
    0x2579794: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2579799: mov    rax,QWORD PTR [rip+0x15a0478]        # 3b19c18 <vtable for GameEffects::Effects::AdjustCityGoldFromCitizens+0xc9320>
    0x25797a0: add    rax,0x10
    0x25797a4: mov    QWORD PTR [rbx],rax
    0x25797a7: pop    rbx
    0x25797a8: ret
    */
    xp2::unimplemented(0x2579790);
}

} // namespace xp2::GameEffects::Effects
