#include "xp2/GameEffects/Effects/AdjustPopulationFromPlot.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23534e0
const char * AdjustPopulationFromPlot::GetTypeName() {
    /* XP2 assembly
    0x23534e0: lea    rax,[rip+0xb4526b]        # 2e98752 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3022>
    0x23534e7: ret
    */
    xp2::unimplemented(0x23534e0);
}

// XP2 pending 0x23534f0
void AdjustPopulationFromPlot::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23534f0: ret
    */
    xp2::unimplemented(0x23534f0);
}

// XP2 pending 0x2432830
// XP2 pending 0x2432860
AdjustPopulationFromPlot::~AdjustPopulationFromPlot() {
    /* XP2 assembly
    0x2432830: push   rbx
    0x2432831: mov    rbx,rdi
    0x2432834: mov    rax,QWORD PTR [rip+0x16eee35]        # 3b21670 <vtable for GameEffects::Effects::AdjustPopulationFromPlot+0xe0918>
    0x243283b: add    rax,0x10
    0x243283f: mov    QWORD PTR [rbx],rax
    0x2432842: lea    rdi,[rbx+0x10]
    0x2432846: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x243284b: mov    rdi,rbx
    0x243284e: pop    rbx
    0x243284f: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    /* XP2 assembly
    0x2432860: push   rbx
    0x2432861: mov    rbx,rdi
    0x2432864: call   1f643b0 <GameEffects::Effects::AdjustPopulationFromPlot::~AdjustPopulationFromPlot()@plt>
    0x2432869: mov    rdi,rbx
    0x243286c: pop    rbx
    0x243286d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2432830);
}

// XP2 pending 0x24a8420
AdjustPopulationFromPlot::AdjustPopulationFromPlot() {
    /* XP2 assembly
    0x24a8420: push   rbx
    0x24a8421: mov    rbx,rdi
    0x24a8424: call   1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>
    0x24a8429: mov    rax,QWORD PTR [rip+0x1679240]        # 3b21670 <vtable for GameEffects::Effects::AdjustPopulationFromPlot+0xe0918>
    0x24a8430: add    rax,0x10
    0x24a8434: mov    QWORD PTR [rbx],rax
    0x24a8437: xorps  xmm0,xmm0
    0x24a843a: movups XMMWORD PTR [rbx+0x10],xmm0
    0x24a843e: pop    rbx
    0x24a843f: ret
    */
    xp2::unimplemented(0x24a8420);
}

} // namespace xp2::GameEffects::Effects
