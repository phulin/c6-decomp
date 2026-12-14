#include "xp2/GameEffects/Effects/AdjustCityProductionUnit.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23475d0
const char * AdjustCityProductionUnit::GetTypeName() {
    /* XP2 assembly
    0x23475d0: lea    rax,[rip+0xacaa55]        # 2e1202c <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x57c>
    0x23475d7: ret
    */
    xp2::unimplemented(0x23475d0);
}

// XP2 pending 0x23475e0
void AdjustCityProductionUnit::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23475e0: ret
    */
    xp2::unimplemented(0x23475e0);
}

// XP2 pending 0x2431400
AdjustCityProductionUnit::~AdjustCityProductionUnit() {
    /* XP2 assembly
    0x2431400: push   rbx
    0x2431401: mov    rbx,rdi
    0x2431404: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431409: mov    rdi,rbx
    0x243140c: pop    rbx
    0x243140d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2431400);
}

// XP2 pending 0x2476da0
AdjustCityProductionUnit::AdjustCityProductionUnit() {
    /* XP2 assembly
    0x2476da0: push   rbx
    0x2476da1: mov    rbx,rdi
    0x2476da4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2476da9: mov    rax,QWORD PTR [rip+0x169a5f0]        # 3b113a0 <vtable for GameEffects::Effects::AdjustCityProductionUnit+0xd6028>
    0x2476db0: add    rax,0x10
    0x2476db4: mov    QWORD PTR [rbx],rax
    0x2476db7: pop    rbx
    0x2476db8: ret
    */
    xp2::unimplemented(0x2476da0);
}

} // namespace xp2::GameEffects::Effects
