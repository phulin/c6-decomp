#include "xp2/GameEffects/Effects/AdjustCityAirDefenseBonus.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a24c0
const char * AdjustCityAirDefenseBonus::GetTypeName() {
    /* XP2 assembly
    0x23a24c0: lea    rax,[rip+0xa6f807]        # 2e11cce <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x21e>
    0x23a24c7: ret
    */
    xp2::unimplemented(0x23a24c0);
}

// XP2 pending 0x23a24d0
void AdjustCityAirDefenseBonus::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a24d0: ret
    */
    xp2::unimplemented(0x23a24d0);
}

// XP2 pending 0x2435970
AdjustCityAirDefenseBonus::~AdjustCityAirDefenseBonus() {
    /* XP2 assembly
    0x2435970: push   rbx
    0x2435971: mov    rbx,rdi
    0x2435974: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435979: mov    rdi,rbx
    0x243597c: pop    rbx
    0x243597d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2435970);
}

// XP2 pending 0x2576730
AdjustCityAirDefenseBonus::AdjustCityAirDefenseBonus() {
    /* XP2 assembly
    0x2576730: push   rbx
    0x2576731: mov    rbx,rdi
    0x2576734: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2576739: mov    rax,QWORD PTR [rip+0x159ceb0]        # 3b135f0 <vtable for GameEffects::Effects::AdjustCityAirDefenseBonus+0xc3298>
    0x2576740: add    rax,0x10
    0x2576744: mov    QWORD PTR [rbx],rax
    0x2576747: pop    rbx
    0x2576748: ret
    */
    xp2::unimplemented(0x2576730);
}

} // namespace xp2::GameEffects::Effects
