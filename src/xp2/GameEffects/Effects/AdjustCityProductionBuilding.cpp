#include "xp2/GameEffects/Effects/AdjustCityProductionBuilding.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2347410
const char * AdjustCityProductionBuilding::GetTypeName() {
    /* XP2 assembly
    0x2347410: lea    rax,[rip+0xacabc7]        # 2e11fde <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x52e>
    0x2347417: ret
    */
    xp2::unimplemented(0x2347410);
}

// XP2 pending 0x23474a0
void AdjustCityProductionBuilding::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23474a0: ret
    */
    xp2::unimplemented(0x23474a0);
}

// XP2 pending 0x24313c0
AdjustCityProductionBuilding::~AdjustCityProductionBuilding() {
    /* XP2 assembly
    0x24313c0: push   rbx
    0x24313c1: mov    rbx,rdi
    0x24313c4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24313c9: mov    rdi,rbx
    0x24313cc: pop    rbx
    0x24313cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24313c0);
}

// XP2 pending 0x24762e0
AdjustCityProductionBuilding::AdjustCityProductionBuilding() {
    /* XP2 assembly
    0x24762e0: push   rbx
    0x24762e1: mov    rbx,rdi
    0x24762e4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24762e9: mov    rax,QWORD PTR [rip+0x1698998]        # 3b0ec88 <vtable for GameEffects::Effects::AdjustCityProductionBuilding+0xd3a50>
    0x24762f0: add    rax,0x10
    0x24762f4: mov    QWORD PTR [rbx],rax
    0x24762f7: pop    rbx
    0x24762f8: ret
    */
    xp2::unimplemented(0x24762e0);
}

} // namespace xp2::GameEffects::Effects
