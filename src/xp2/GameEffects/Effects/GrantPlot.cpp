#include "xp2/GameEffects/Effects/GrantPlot.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x236c540
const char * GrantPlot::GetTypeName() {
    /* XP2 assembly
    0x236c540: lea    rax,[rip+0xb2ebef]        # 2e9b136 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5a06>
    0x236c547: ret
    */
    xp2::unimplemented(0x236c540);
}

// XP2 pending 0x236c550
void GrantPlot::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236c550: ret
    */
    xp2::unimplemented(0x236c550);
}

// XP2 pending 0x2434750
GrantPlot::~GrantPlot() {
    /* XP2 assembly
    0x2434750: push   rbx
    0x2434751: mov    rbx,rdi
    0x2434754: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434759: mov    rdi,rbx
    0x243475c: pop    rbx
    0x243475d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2434750);
}

// XP2 pending 0x24ec210
GrantPlot::GrantPlot() {
    /* XP2 assembly
    0x24ec210: push   rbx
    0x24ec211: mov    rbx,rdi
    0x24ec214: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24ec219: mov    rax,QWORD PTR [rip+0x1629fe0]        # 3b16200 <vtable for GameEffects::Effects::GrantPlot+0xcd3f8>
    0x24ec220: add    rax,0x10
    0x24ec224: mov    QWORD PTR [rbx],rax
    0x24ec227: pop    rbx
    0x24ec228: ret
    */
    xp2::unimplemented(0x24ec210);
}

} // namespace xp2::GameEffects::Effects
