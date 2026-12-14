#include "xp2/GameEffects/Effects/AdjustCityAllMilitaryUnitsProduction.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23459d0
const char * AdjustCityAllMilitaryUnitsProduction::GetTypeName() {
    /* XP2 assembly
    0x23459d0: lea    rax,[rip+0xacc31c]        # 2e11cf3 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x243>
    0x23459d7: ret
    */
    xp2::unimplemented(0x23459d0);
}

// XP2 pending 0x23459e0
void AdjustCityAllMilitaryUnitsProduction::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23459e0: ret
    */
    xp2::unimplemented(0x23459e0);
}

// XP2 pending 0x2431140
// XP2 pending 0x2431170
AdjustCityAllMilitaryUnitsProduction::~AdjustCityAllMilitaryUnitsProduction() {
    /* XP2 assembly
    0x2431140: push   rbx
    0x2431141: mov    rbx,rdi
    0x2431144: mov    rax,QWORD PTR [rip+0x16e06c5]        # 3b11810 <vtable for GameEffects::Effects::AdjustCityAllMilitaryUnitsProduction+0xd7078>
    0x243114b: add    rax,0x10
    0x243114f: mov    QWORD PTR [rbx],rax
    0x2431152: lea    rdi,[rbx+0x18]
    0x2431156: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x243115b: mov    rdi,rbx
    0x243115e: pop    rbx
    0x243115f: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    /* XP2 assembly
    0x2431170: push   rbx
    0x2431171: mov    rbx,rdi
    0x2431174: call   1f9d640 <GameEffects::Effects::AdjustCityAllMilitaryUnitsProduction::~AdjustCityAllMilitaryUnitsProduction()@plt>
    0x2431179: mov    rdi,rbx
    0x243117c: pop    rbx
    0x243117d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2431140);
}

// XP2 pending 0x2470710
AdjustCityAllMilitaryUnitsProduction::AdjustCityAllMilitaryUnitsProduction() {
    /* XP2 assembly
    0x2470710: push   rbx
    0x2470711: mov    rbx,rdi
    0x2470714: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2470719: mov    rax,QWORD PTR [rip+0x16a10f0]        # 3b11810 <vtable for GameEffects::Effects::AdjustCityAllMilitaryUnitsProduction+0xd7078>
    0x2470720: add    rax,0x10
    0x2470724: mov    QWORD PTR [rbx],rax
    0x2470727: xorps  xmm0,xmm0
    0x247072a: movups XMMWORD PTR [rbx+0x18],xmm0
    0x247072e: mov    QWORD PTR [rbx+0x28],0x0
    0x2470736: pop    rbx
    0x2470737: ret
    */
    xp2::unimplemented(0x2470710);
}

} // namespace xp2::GameEffects::Effects
