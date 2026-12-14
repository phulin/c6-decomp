#include "xp2/GameEffects/Effects/AdjustCityProductionDistrict.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23474f0
const char * AdjustCityProductionDistrict::GetTypeName() {
    /* XP2 assembly
    0x23474f0: lea    rax,[rip+0xacab0e]        # 2e12005 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x555>
    0x23474f7: ret
    */
    xp2::unimplemented(0x23474f0);
}

// XP2 pending 0x2347500
void AdjustCityProductionDistrict::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2347500: ret
    */
    xp2::unimplemented(0x2347500);
}

// XP2 pending 0x24313e0
AdjustCityProductionDistrict::~AdjustCityProductionDistrict() {
    /* XP2 assembly
    0x24313e0: push   rbx
    0x24313e1: mov    rbx,rdi
    0x24313e4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24313e9: mov    rdi,rbx
    0x24313ec: pop    rbx
    0x24313ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24313e0);
}

// XP2 pending 0x2476840
AdjustCityProductionDistrict::AdjustCityProductionDistrict() {
    /* XP2 assembly
    0x2476840: push   rbx
    0x2476841: mov    rbx,rdi
    0x2476844: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2476849: mov    rax,QWORD PTR [rip+0x1695258]        # 3b0baa8 <vtable for GameEffects::Effects::AdjustCityProductionDistrict+0xd07d0>
    0x2476850: add    rax,0x10
    0x2476854: mov    QWORD PTR [rbx],rax
    0x2476857: pop    rbx
    0x2476858: ret
    */
    xp2::unimplemented(0x2476840);
}

} // namespace xp2::GameEffects::Effects
