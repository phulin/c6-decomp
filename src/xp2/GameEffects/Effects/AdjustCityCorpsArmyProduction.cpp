#include "xp2/GameEffects/Effects/AdjustCityCorpsArmyProduction.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23463a0
const char * AdjustCityCorpsArmyProduction::GetTypeName() {
    /* XP2 assembly
    0x23463a0: lea    rax,[rip+0xacba3d]        # 2e11de4 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x334>
    0x23463a7: ret
    */
    xp2::unimplemented(0x23463a0);
}

// XP2 pending 0x23463b0
void AdjustCityCorpsArmyProduction::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23463b0: ret
    */
    xp2::unimplemented(0x23463b0);
}

// XP2 pending 0x2431210
// XP2 pending 0x2431240
AdjustCityCorpsArmyProduction::~AdjustCityCorpsArmyProduction() {
    /* XP2 assembly
    0x2431210: push   rbx
    0x2431211: mov    rbx,rdi
    0x2431214: mov    rax,QWORD PTR [rip+0x16d8765]        # 3b09980 <vtable for GameEffects::Effects::AdjustCityCorpsArmyProduction+0xceec8>
    0x243121b: add    rax,0x10
    0x243121f: mov    QWORD PTR [rbx],rax
    0x2431222: lea    rdi,[rbx+0x10]
    0x2431226: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x243122b: mov    rdi,rbx
    0x243122e: pop    rbx
    0x243122f: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    /* XP2 assembly
    0x2431240: push   rbx
    0x2431241: mov    rbx,rdi
    0x2431244: call   1f5ecc0 <GameEffects::Effects::AdjustCityCorpsArmyProduction::~AdjustCityCorpsArmyProduction()@plt>
    0x2431249: mov    rdi,rbx
    0x243124c: pop    rbx
    0x243124d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2431210);
}

// XP2 pending 0x2472220
AdjustCityCorpsArmyProduction::AdjustCityCorpsArmyProduction() {
    /* XP2 assembly
    0x2472220: push   rbx
    0x2472221: mov    rbx,rdi
    0x2472224: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2472229: mov    rax,QWORD PTR [rip+0x1697750]        # 3b09980 <vtable for GameEffects::Effects::AdjustCityCorpsArmyProduction+0xceec8>
    0x2472230: add    rax,0x10
    0x2472234: mov    QWORD PTR [rbx],rax
    0x2472237: xorps  xmm0,xmm0
    0x247223a: movups XMMWORD PTR [rbx+0x10],xmm0
    0x247223e: mov    QWORD PTR [rbx+0x20],0x0
    0x2472246: pop    rbx
    0x2472247: ret
    */
    xp2::unimplemented(0x2472220);
}

} // namespace xp2::GameEffects::Effects
