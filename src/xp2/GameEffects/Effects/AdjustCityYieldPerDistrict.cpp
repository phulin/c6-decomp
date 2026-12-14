#include "xp2/GameEffects/Effects/AdjustCityYieldPerDistrict.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2349590
const char * AdjustCityYieldPerDistrict::GetTypeName() {
    /* XP2 assembly
    0x2349590: lea    rax,[rip+0xac8cdc]        # 2e12273 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x7c3>
    0x2349597: ret
    */
    xp2::unimplemented(0x2349590);
}

// XP2 pending 0x23495a0
void AdjustCityYieldPerDistrict::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23495a0: ret
    */
    xp2::unimplemented(0x23495a0);
}

// XP2 pending 0x2431720
AdjustCityYieldPerDistrict::~AdjustCityYieldPerDistrict() {
    /* XP2 assembly
    0x2431720: push   rbx
    0x2431721: mov    rbx,rdi
    0x2431724: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431729: mov    rdi,rbx
    0x243172c: pop    rbx
    0x243172d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2431720);
}

// XP2 pending 0x247e790
AdjustCityYieldPerDistrict::AdjustCityYieldPerDistrict() {
    /* XP2 assembly
    0x247e790: push   rbx
    0x247e791: mov    rbx,rdi
    0x247e794: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x247e799: mov    rax,QWORD PTR [rip+0x169f190]        # 3b1d930 <vtable for GameEffects::Effects::AdjustCityYieldPerDistrict+0xe17f8>
    0x247e7a0: add    rax,0x10
    0x247e7a4: mov    QWORD PTR [rbx],rax
    0x247e7a7: pop    rbx
    0x247e7a8: ret
    */
    xp2::unimplemented(0x247e790);
}

} // namespace xp2::GameEffects::Effects
