#include "xp2/GameEffects/Effects/AdjustCityGreatPersonPointsModifier.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a2e30
const char * AdjustCityGreatPersonPointsModifier::GetTypeName() {
    /* XP2 assembly
    0x23a2e30: lea    rax,[rip+0xa6f09d]        # 2e11ed4 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x424>
    0x23a2e37: ret
    */
    xp2::unimplemented(0x23a2e30);
}

// XP2 pending 0x23a2e40
void AdjustCityGreatPersonPointsModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a2e40: ret
    */
    xp2::unimplemented(0x23a2e40);
}

// XP2 pending 0x2435ab0
AdjustCityGreatPersonPointsModifier::~AdjustCityGreatPersonPointsModifier() {
    /* XP2 assembly
    0x2435ab0: push   rbx
    0x2435ab1: mov    rbx,rdi
    0x2435ab4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435ab9: mov    rdi,rbx
    0x2435abc: pop    rbx
    0x2435abd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2435ab0);
}

// XP2 pending 0x2579cf0
AdjustCityGreatPersonPointsModifier::AdjustCityGreatPersonPointsModifier() {
    /* XP2 assembly
    0x2579cf0: push   rbx
    0x2579cf1: mov    rbx,rdi
    0x2579cf4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2579cf9: mov    rax,QWORD PTR [rip+0x15a6670]        # 3b20370 <vtable for GameEffects::Effects::AdjustCityGreatPersonPointsModifier+0xcf9d8>
    0x2579d00: add    rax,0x10
    0x2579d04: mov    QWORD PTR [rbx],rax
    0x2579d07: pop    rbx
    0x2579d08: ret
    */
    xp2::unimplemented(0x2579cf0);
}

} // namespace xp2::GameEffects::Effects
