#include "xp2/GameEffects/PlotYieldData.hpp"

namespace xp2::GameEffects {

// XP2 pending 0x23f1c80
PlotYieldData::PlotYieldData(const GameCore::Map::Plot::Instance * pPlot, const GameCore::City::Instance * pCity, GameCore::ImprovementTypes eImprovementOverride) {
    /* XP2 assembly
    0x23f1c80: mov    QWORD PTR [rdi],rdx
    0x23f1c83: mov    QWORD PTR [rdi+0x8],rsi
    0x23f1c87: mov    DWORD PTR [rdi+0x10],ecx
    0x23f1c8a: xorps  xmm0,xmm0
    0x23f1c8d: movups XMMWORD PTR [rdi+0x18],xmm0
    0x23f1c91: mov    QWORD PTR [rdi+0x28],0x0
    0x23f1c99: ret
    */
    xp2::unimplemented(0x23f1c80);
}

// XP2 pending 0x23f1ca0
const GameCore::City::Instance * PlotYieldData::GetCity() const {
    /* XP2 assembly
    0x23f1ca0: mov    rax,QWORD PTR [rdi]
    0x23f1ca3: ret
    */
    xp2::unimplemented(0x23f1ca0);
}

// XP2 pending 0x243d770
PlotYieldData::~PlotYieldData() {
    /* XP2 assembly
    0x243d770: add    rdi,0x18
    0x243d774: jmp    1fa5020 <std::__1::__vector_base<std::__1::tuple<GameCore::YieldTypes, int>, std::__1::allocator<std::__1::tuple<GameCore::YieldTypes, int> > >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x243d770);
}

} // namespace xp2::GameEffects
