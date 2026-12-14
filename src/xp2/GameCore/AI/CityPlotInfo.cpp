#include "xp2/GameCore/AI/CityPlotInfo.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x1fd5890
CityPlotInfo::CityPlotInfo() {
    /* XP2 assembly
    0x1fd5890: push   rbx
    0x1fd5891: mov    rbx,rdi
    0x1fd5894: mov    QWORD PTR [rbx],0xffffffffffffffff
    0x1fd589b: lea    rdi,[rbx+0x8]
    0x1fd589f: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x1fd58a4: mov    DWORD PTR [rbx+0x18],0x0
    0x1fd58ab: mov    QWORD PTR [rbx+0x10],0x0
    0x1fd58b3: xorps  xmm0,xmm0
    0x1fd58b6: movups XMMWORD PTR [rbx+0x40],xmm0
    0x1fd58ba: movups XMMWORD PTR [rbx+0x30],xmm0
    0x1fd58be: mov    BYTE PTR [rbx+0x50],0x0
    0x1fd58c2: movups XMMWORD PTR [rbx+0x20],xmm0
    0x1fd58c6: mov    WORD PTR [rbx+0x5a],0x0
    0x1fd58cc: mov    QWORD PTR [rbx+0x52],0x0
    0x1fd58d4: pop    rbx
    0x1fd58d5: ret
    */
    xp2::unimplemented(0x1fd5890);
}

// XP2 pending 0x1ff8e20
CityPlotInfo::CityPlotInfo(GameCore::AI::CityPlotInfo &&) {
    /* XP2 assembly
    0x1ff8e20: push   r14
    0x1ff8e22: push   rbx
    0x1ff8e23: push   rax
    0x1ff8e24: mov    rbx,rsi
    0x1ff8e27: mov    r14,rdi
    0x1ff8e2a: mov    rax,QWORD PTR [rbx]
    0x1ff8e2d: mov    QWORD PTR [r14],rax
    0x1ff8e30: lea    rdi,[r14+0x8]
    0x1ff8e34: lea    rsi,[rbx+0x8]
    0x1ff8e38: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x1ff8e3d: movups xmm0,XMMWORD PTR [rbx+0x4c]
    0x1ff8e41: movups XMMWORD PTR [r14+0x4c],xmm0
    0x1ff8e46: movups xmm0,XMMWORD PTR [rbx+0x10]
    0x1ff8e4a: movups xmm1,XMMWORD PTR [rbx+0x20]
    0x1ff8e4e: movups xmm2,XMMWORD PTR [rbx+0x30]
    0x1ff8e52: movups xmm3,XMMWORD PTR [rbx+0x40]
    0x1ff8e56: movups XMMWORD PTR [r14+0x40],xmm3
    0x1ff8e5b: movups XMMWORD PTR [r14+0x30],xmm2
    0x1ff8e60: movups XMMWORD PTR [r14+0x20],xmm1
    0x1ff8e65: movups XMMWORD PTR [r14+0x10],xmm0
    0x1ff8e6a: add    rsp,0x8
    0x1ff8e6e: pop    rbx
    0x1ff8e6f: pop    r14
    0x1ff8e71: ret
    */
    xp2::unimplemented(0x1ff8e20);
}

// XP2 pending 0x1ffb730
CityPlotInfo::CityPlotInfo(const GameCore::AI::CityPlotInfo &) {
    /* XP2 assembly
    0x1ffb730: push   r14
    0x1ffb732: push   rbx
    0x1ffb733: push   rax
    0x1ffb734: mov    rbx,rsi
    0x1ffb737: mov    r14,rdi
    0x1ffb73a: mov    rax,QWORD PTR [rbx]
    0x1ffb73d: mov    QWORD PTR [r14],rax
    0x1ffb740: lea    rdi,[r14+0x8]
    0x1ffb744: lea    rsi,[rbx+0x8]
    0x1ffb748: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x1ffb74d: movups xmm0,XMMWORD PTR [rbx+0x4c]
    0x1ffb751: movups XMMWORD PTR [r14+0x4c],xmm0
    0x1ffb756: movups xmm0,XMMWORD PTR [rbx+0x10]
    0x1ffb75a: movups xmm1,XMMWORD PTR [rbx+0x20]
    0x1ffb75e: movups xmm2,XMMWORD PTR [rbx+0x30]
    0x1ffb762: movups xmm3,XMMWORD PTR [rbx+0x40]
    0x1ffb766: movups XMMWORD PTR [r14+0x40],xmm3
    0x1ffb76b: movups XMMWORD PTR [r14+0x30],xmm2
    0x1ffb770: movups XMMWORD PTR [r14+0x20],xmm1
    0x1ffb775: movups XMMWORD PTR [r14+0x10],xmm0
    0x1ffb77a: add    rsp,0x8
    0x1ffb77e: pop    rbx
    0x1ffb77f: pop    r14
    0x1ffb781: ret
    */
    xp2::unimplemented(0x1ffb730);
}

} // namespace xp2::GameCore::AI
