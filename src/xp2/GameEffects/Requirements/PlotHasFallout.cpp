#include "xp2/GameEffects/Requirements/PlotHasFallout.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x238d650
const char * PlotHasFallout::GetTypeName() {
    /* XP2 assembly
    0x238d650: lea    rax,[rip+0xb0fa4e]        # 2e9d0a5 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7975>
    0x238d657: ret
    */
    xp2::unimplemented(0x238d650);
}

// XP2 pending 0x238d660
void PlotHasFallout::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x238d660: ret
    */
    xp2::unimplemented(0x238d660);
}

// XP2 pending 0x238d830
PlotHasFallout::~PlotHasFallout() {
    /* XP2 assembly
    0x238d830: push   rbx
    0x238d831: mov    rbx,rdi
    0x238d834: call   1f41440 <GameEffects::Requirements::PlotHasFallout::~PlotHasFallout()@plt>
    0x238d839: mov    rdi,rbx
    0x238d83c: pop    rbx
    0x238d83d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x238d830);
}

} // namespace xp2::GameEffects::Requirements
