#include "xp2/GameCore/AI/CombatOrders.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x21a7330
CombatOrders::CombatOrders() {
    /* XP2 assembly
    0x21a7330: push   rbx
    0x21a7331: mov    rbx,rdi
    0x21a7334: call   1f3c1d0 <GameCore::Player::UnitID::UnitID()@plt>
    0x21a7339: lea    rdi,[rbx+0x8]
    0x21a733d: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x21a7342: lea    rdi,[rbx+0x10]
    0x21a7346: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x21a734b: lea    rdi,[rbx+0x18]
    0x21a734f: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x21a7354: mov    QWORD PTR [rbx+0x20],0x0
    0x21a735c: mov    DWORD PTR [rbx+0x2c],0xffffffff
    0x21a7363: mov    WORD PTR [rbx+0x30],0x0
    0x21a7369: mov    WORD PTR [rbx+0x33],0x0
    0x21a736f: pop    rbx
    0x21a7370: ret
    */
    xp2::unimplemented(0x21a7330);
}

// XP2 pending 0x21a73f0
CombatOrders::CombatOrders(GameCore::AI::CombatOrders &&) {
    /* XP2 assembly
    0x21a73f0: push   r14
    0x21a73f2: push   rbx
    0x21a73f3: push   rax
    0x21a73f4: mov    rbx,rsi
    0x21a73f7: mov    r14,rdi
    0x21a73fa: call   1e253c0 <GameCore::Player::UnitID::UnitID(GameCore::Player::UnitID&&)@plt>
    0x21a73ff: lea    rdi,[r14+0x8]
    0x21a7403: lea    rsi,[rbx+0x8]
    0x21a7407: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x21a740c: lea    rdi,[r14+0x10]
    0x21a7410: lea    rsi,[rbx+0x10]
    0x21a7414: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x21a7419: lea    rdi,[r14+0x18]
    0x21a741d: lea    rsi,[rbx+0x18]
    0x21a7421: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x21a7426: mov    rax,QWORD PTR [rbx+0x2d]
    0x21a742a: mov    QWORD PTR [r14+0x2d],rax
    0x21a742e: movups xmm0,XMMWORD PTR [rbx+0x20]
    0x21a7432: movups XMMWORD PTR [r14+0x20],xmm0
    0x21a7437: add    rsp,0x8
    0x21a743b: pop    rbx
    0x21a743c: pop    r14
    0x21a743e: ret
    */
    xp2::unimplemented(0x21a73f0);
}

// XP2 pending 0x21a75e0
CombatOrders::CombatOrders(const GameCore::AI::CombatOrders &) {
    /* XP2 assembly
    0x21a75e0: push   r14
    0x21a75e2: push   rbx
    0x21a75e3: push   rax
    0x21a75e4: mov    rbx,rsi
    0x21a75e7: mov    r14,rdi
    0x21a75ea: call   1f2d3a0 <GameCore::Player::UnitID::UnitID(GameCore::Player::UnitID const&)@plt>
    0x21a75ef: lea    rdi,[r14+0x8]
    0x21a75f3: lea    rsi,[rbx+0x8]
    0x21a75f7: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x21a75fc: lea    rdi,[r14+0x10]
    0x21a7600: lea    rsi,[rbx+0x10]
    0x21a7604: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x21a7609: lea    rdi,[r14+0x18]
    0x21a760d: lea    rsi,[rbx+0x18]
    0x21a7611: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x21a7616: mov    rax,QWORD PTR [rbx+0x2d]
    0x21a761a: mov    QWORD PTR [r14+0x2d],rax
    0x21a761e: movups xmm0,XMMWORD PTR [rbx+0x20]
    0x21a7622: movups XMMWORD PTR [r14+0x20],xmm0
    0x21a7627: add    rsp,0x8
    0x21a762b: pop    rbx
    0x21a762c: pop    r14
    0x21a762e: ret
    */
    xp2::unimplemented(0x21a75e0);
}

// XP2 pending 0x21a7640
GameCore::AI::CombatOrders & CombatOrders::operator=(const GameCore::AI::CombatOrders &) {
    /* XP2 assembly
    0x21a7640: push   r14
    0x21a7642: push   rbx
    0x21a7643: push   rax
    0x21a7644: mov    r14,rsi
    0x21a7647: mov    rbx,rdi
    0x21a764a: call   1ee1df0 <GameCore::Player::UnitID::operator=(GameCore::Player::UnitID const&)@plt>
    0x21a764f: movups xmm0,XMMWORD PTR [r14+0x8]
    0x21a7654: movups xmm1,XMMWORD PTR [r14+0x18]
    0x21a7659: movups xmm2,XMMWORD PTR [r14+0x25]
    0x21a765e: movups XMMWORD PTR [rbx+0x8],xmm0
    0x21a7662: movups XMMWORD PTR [rbx+0x18],xmm1
    0x21a7666: movups XMMWORD PTR [rbx+0x25],xmm2
    0x21a766a: mov    rax,rbx
    0x21a766d: add    rsp,0x8
    0x21a7671: pop    rbx
    0x21a7672: pop    r14
    0x21a7674: ret
    */
    xp2::unimplemented(0x21a7640);
}

} // namespace xp2::GameCore::AI
