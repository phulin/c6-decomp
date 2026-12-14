#include "xp2/GameCore/Map/Landmass/Instance.hpp"

namespace xp2::GameCore::Map::Landmass {

// XP2 pending 0x2cefaa0
Instance::Instance(const GameCore::Map::Landmass::Instance &) {
    /* XP2 assembly
    0x2cefaa0: push   r14
    0x2cefaa2: push   rbx
    0x2cefaa3: push   rax
    0x2cefaa4: mov    r14,rsi
    0x2cefaa7: mov    rbx,rdi
    0x2cefaaa: mov    al,BYTE PTR [r14+0x8]
    0x2cefaae: mov    BYTE PTR [rbx+0x8],al
    0x2cefab1: mov    rax,QWORD PTR [r14]
    0x2cefab4: mov    QWORD PTR [rbx],rax
    0x2cefab7: lea    rdi,[rbx+0xc]
    0x2cefabb: lea    rsi,[r14+0xc]
    0x2cefabf: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2cefac4: add    rbx,0x14
    0x2cefac8: add    r14,0x14
    0x2cefacc: mov    rdi,rbx
    0x2cefacf: mov    rsi,r14
    0x2cefad2: add    rsp,0x8
    0x2cefad6: pop    rbx
    0x2cefad7: pop    r14
    0x2cefad9: jmp    1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    */
    xp2::unimplemented(0x2cefaa0);
}

// XP2 pending 0x2d026c0
Instance::~Instance() {
    /* XP2 assembly
    0x2d026c0: ret
    */
    xp2::unimplemented(0x2d026c0);
}

} // namespace xp2::GameCore::Map::Landmass
