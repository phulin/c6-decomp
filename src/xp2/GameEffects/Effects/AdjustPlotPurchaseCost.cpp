#include "xp2/GameEffects/Effects/AdjustPlotPurchaseCost.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2352df0
const char * AdjustPlotPurchaseCost::GetTypeName() {
    /* XP2 assembly
    0x2352df0: lea    rax,[rip+0xac001e]        # 2e12e15 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1365>
    0x2352df7: ret
    */
    xp2::unimplemented(0x2352df0);
}

// XP2 pending 0x2352e00
void AdjustPlotPurchaseCost::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2352e00: ret
    */
    xp2::unimplemented(0x2352e00);
}

// XP2 pending 0x2432780
AdjustPlotPurchaseCost::~AdjustPlotPurchaseCost() {
    /* XP2 assembly
    0x2432780: push   rbx
    0x2432781: mov    rbx,rdi
    0x2432784: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432789: mov    rdi,rbx
    0x243278c: pop    rbx
    0x243278d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2432780);
}

// XP2 pending 0x24a6b90
AdjustPlotPurchaseCost::AdjustPlotPurchaseCost() {
    /* XP2 assembly
    0x24a6b90: push   rbx
    0x24a6b91: mov    rbx,rdi
    0x24a6b94: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24a6b99: mov    rax,QWORD PTR [rip+0x1673bc0]        # 3b1a760 <vtable for GameEffects::Effects::AdjustPlotPurchaseCost+0xd9c78>
    0x24a6ba0: add    rax,0x10
    0x24a6ba4: mov    QWORD PTR [rbx],rax
    0x24a6ba7: pop    rbx
    0x24a6ba8: ret
    */
    xp2::unimplemented(0x24a6b90);
}

} // namespace xp2::GameEffects::Effects
