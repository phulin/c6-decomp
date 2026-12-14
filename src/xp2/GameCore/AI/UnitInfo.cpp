#include "xp2/GameCore/AI/UnitInfo.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20045b0
UnitInfo::UnitInfo(const GameCore::AI::UnitInfo &) {
    /* XP2 assembly
    0x20045b0: push   r14
    0x20045b2: push   rbx
    0x20045b3: push   rax
    0x20045b4: mov    rbx,rsi
    0x20045b7: mov    r14,rdi
    0x20045ba: movups xmm0,XMMWORD PTR [rbx]
    0x20045bd: movups XMMWORD PTR [r14],xmm0
    0x20045c1: lea    rdi,[r14+0x10]
    0x20045c5: lea    rsi,[rbx+0x10]
    0x20045c9: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x20045ce: mov    rax,QWORD PTR [rbx+0x18]
    0x20045d2: mov    QWORD PTR [r14+0x18],rax
    0x20045d6: add    rsp,0x8
    0x20045da: pop    rbx
    0x20045db: pop    r14
    0x20045dd: ret
    */
    xp2::unimplemented(0x20045b0);
}

// XP2 pending 0x2005c20
UnitInfo::UnitInfo(GameCore::AI::UnitInfo &&) {
    /* XP2 assembly
    0x2005c20: push   r14
    0x2005c22: push   rbx
    0x2005c23: push   rax
    0x2005c24: mov    rbx,rsi
    0x2005c27: mov    r14,rdi
    0x2005c2a: movups xmm0,XMMWORD PTR [rbx]
    0x2005c2d: movups XMMWORD PTR [r14],xmm0
    0x2005c31: lea    rdi,[r14+0x10]
    0x2005c35: lea    rsi,[rbx+0x10]
    0x2005c39: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2005c3e: mov    rax,QWORD PTR [rbx+0x18]
    0x2005c42: mov    QWORD PTR [r14+0x18],rax
    0x2005c46: add    rsp,0x8
    0x2005c4a: pop    rbx
    0x2005c4b: pop    r14
    0x2005c4d: ret
    */
    xp2::unimplemented(0x2005c20);
}

// XP2 pending 0x2007160
UnitInfo::UnitInfo() {
    /* XP2 assembly
    0x2007160: add    rdi,0x10
    0x2007164: jmp    1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    */
    xp2::unimplemented(0x2007160);
}

} // namespace xp2::GameCore::AI
