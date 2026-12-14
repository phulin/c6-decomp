#include "xp2/GameCore/LayeredPlotCoord.hpp"

namespace xp2::GameCore {

// XP2 pending 0x2807b20
LayeredPlotCoord::LayeredPlotCoord(const GameCore::LayeredPlotCoord & rhs) {
    /* XP2 assembly
    0x2807b20: push   r14
    0x2807b22: push   rbx
    0x2807b23: push   rax
    0x2807b24: mov    rbx,rsi
    0x2807b27: mov    r14,rdi
    0x2807b2a: mov    esi,DWORD PTR [rbx]
    0x2807b2c: mov    edx,DWORD PTR [rbx+0x4]
    0x2807b2f: call   1e00330 <GameCore::PlotCoord::PlotCoord(int, int)@plt>
    0x2807b34: mov    eax,DWORD PTR [rbx+0x8]
    0x2807b37: mov    DWORD PTR [r14+0x8],eax
    0x2807b3b: add    rsp,0x8
    0x2807b3f: pop    rbx
    0x2807b40: pop    r14
    0x2807b42: ret
    */
    xp2::unimplemented(0x2807b20);
}

} // namespace xp2::GameCore
