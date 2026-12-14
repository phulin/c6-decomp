#include "xp2/GameEffects/Effects/AdjustCityInnerDefense.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2347170
const char * AdjustCityInnerDefense::GetTypeName() {
    /* XP2 assembly
    0x2347170: lea    rax,[rip+0xacae07]        # 2e11f7e <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x4ce>
    0x2347177: ret
    */
    xp2::unimplemented(0x2347170);
}

// XP2 pending 0x2347180
void AdjustCityInnerDefense::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2347180: ret
    */
    xp2::unimplemented(0x2347180);
}

// XP2 pending 0x2431360
AdjustCityInnerDefense::~AdjustCityInnerDefense() {
    /* XP2 assembly
    0x2431360: push   rbx
    0x2431361: mov    rbx,rdi
    0x2431364: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431369: mov    rdi,rbx
    0x243136c: pop    rbx
    0x243136d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2431360);
}

// XP2 pending 0x24752c0
AdjustCityInnerDefense::AdjustCityInnerDefense() {
    /* XP2 assembly
    0x24752c0: push   rbx
    0x24752c1: mov    rbx,rdi
    0x24752c4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24752c9: mov    rax,QWORD PTR [rip+0x1699a90]        # 3b0ed60 <vtable for GameEffects::Effects::AdjustCityInnerDefense+0xd3d08>
    0x24752d0: add    rax,0x10
    0x24752d4: mov    QWORD PTR [rbx],rax
    0x24752d7: pop    rbx
    0x24752d8: ret
    */
    xp2::unimplemented(0x24752c0);
}

} // namespace xp2::GameEffects::Effects
