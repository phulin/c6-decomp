#include "xp2/GameEffects/Effects/AdjustAllUnitsPurchaseCost.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23cd490
const char * AdjustAllUnitsPurchaseCost::GetTypeName() {
    /* XP2 assembly
    0x23cd490: lea    rax,[rip+0xa45ff7]        # 2e1348e <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x19de>
    0x23cd497: ret
    */
    xp2::unimplemented(0x23cd490);
}

// XP2 pending 0x23cd4a0
void AdjustAllUnitsPurchaseCost::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23cd4a0: ret
    */
    xp2::unimplemented(0x23cd4a0);
}

// XP2 pending 0x24373e0
// XP2 pending 0x2437410
AdjustAllUnitsPurchaseCost::~AdjustAllUnitsPurchaseCost() {
    /* XP2 assembly
    0x24373e0: push   rbx
    0x24373e1: mov    rbx,rdi
    0x24373e4: mov    rax,QWORD PTR [rip+0x16d53ed]        # 3b0c7d8 <vtable for GameEffects::Effects::AdjustAllUnitsPurchaseCost+0xb4740>
    0x24373eb: add    rax,0x10
    0x24373ef: mov    QWORD PTR [rbx],rax
    0x24373f2: lea    rdi,[rbx+0x10]
    0x24373f6: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x24373fb: mov    rdi,rbx
    0x24373fe: pop    rbx
    0x24373ff: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    /* XP2 assembly
    0x2437410: push   rbx
    0x2437411: mov    rbx,rdi
    0x2437414: call   1e24020 <GameEffects::Effects::AdjustAllUnitsPurchaseCost::~AdjustAllUnitsPurchaseCost()@plt>
    0x2437419: mov    rdi,rbx
    0x243741c: pop    rbx
    0x243741d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24373e0);
}

// XP2 pending 0x25e4ec0
AdjustAllUnitsPurchaseCost::AdjustAllUnitsPurchaseCost() {
    /* XP2 assembly
    0x25e4ec0: push   rbx
    0x25e4ec1: mov    rbx,rdi
    0x25e4ec4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x25e4ec9: mov    rax,QWORD PTR [rip+0x1527908]        # 3b0c7d8 <vtable for GameEffects::Effects::AdjustAllUnitsPurchaseCost+0xb4740>
    0x25e4ed0: add    rax,0x10
    0x25e4ed4: mov    QWORD PTR [rbx],rax
    0x25e4ed7: xorps  xmm0,xmm0
    0x25e4eda: movups XMMWORD PTR [rbx+0x10],xmm0
    0x25e4ede: mov    QWORD PTR [rbx+0x20],0x0
    0x25e4ee6: pop    rbx
    0x25e4ee7: ret
    */
    xp2::unimplemented(0x25e4ec0);
}

} // namespace xp2::GameEffects::Effects
