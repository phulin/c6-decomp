#include "xp2/GameEffects/Effects/AdjustCityTourismLateEras.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2347f10
const char * AdjustCityTourismLateEras::GetTypeName() {
    /* XP2 assembly
    0x2347f10: lea    rax,[rip+0xaca21d]        # 2e12134 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x684>
    0x2347f17: ret
    */
    xp2::unimplemented(0x2347f10);
}

// XP2 pending 0x2347f20
void AdjustCityTourismLateEras::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2347f20: ret
    */
    xp2::unimplemented(0x2347f20);
}

// XP2 pending 0x2431500
AdjustCityTourismLateEras::~AdjustCityTourismLateEras() {
    /* XP2 assembly
    0x2431500: push   rbx
    0x2431501: mov    rbx,rdi
    0x2431504: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431509: mov    rdi,rbx
    0x243150c: pop    rbx
    0x243150d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2431500);
}

// XP2 pending 0x2479a10
AdjustCityTourismLateEras::AdjustCityTourismLateEras() {
    /* XP2 assembly
    0x2479a10: push   rbx
    0x2479a11: mov    rbx,rdi
    0x2479a14: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2479a19: mov    rax,QWORD PTR [rip+0x16a47a0]        # 3b1e1c0 <vtable for GameEffects::Effects::AdjustCityTourismLateEras+0xe2948>
    0x2479a20: add    rax,0x10
    0x2479a24: mov    QWORD PTR [rbx],rax
    0x2479a27: pop    rbx
    0x2479a28: ret
    */
    xp2::unimplemented(0x2479a10);
}

} // namespace xp2::GameEffects::Effects
