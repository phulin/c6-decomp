#include "xp2/GameCore/AI/CityPlotReservationInfo.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x1fe3ee0
CityPlotReservationInfo::CityPlotReservationInfo() {
    /* XP2 assembly
    0x1fe3ee0: push   rbx
    0x1fe3ee1: mov    rbx,rdi
    0x1fe3ee4: mov    DWORD PTR [rbx],0xffffffff
    0x1fe3eea: lea    rdi,[rbx+0x4]
    0x1fe3eee: xor    esi,esi
    0x1fe3ef0: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fe3ef5: mov    DWORD PTR [rbx+0x8],0x0
    0x1fe3efc: pop    rbx
    0x1fe3efd: ret
    */
    xp2::unimplemented(0x1fe3ee0);
}

// XP2 pending 0x1fe59f0
GameCore::AI::CityPlotReservationInfo & CityPlotReservationInfo::operator=(GameCore::AI::CityPlotReservationInfo &&) {
    /* XP2 assembly
    0x1fe59f0: push   r14
    0x1fe59f2: push   rbx
    0x1fe59f3: push   rax
    0x1fe59f4: mov    r14,rsi
    0x1fe59f7: mov    rbx,rdi
    0x1fe59fa: mov    eax,DWORD PTR [r14]
    0x1fe59fd: mov    DWORD PTR [rbx],eax
    0x1fe59ff: lea    rdi,[rbx+0x4]
    0x1fe5a03: lea    rsi,[r14+0x4]
    0x1fe5a07: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x1fe5a0c: mov    eax,DWORD PTR [r14+0x8]
    0x1fe5a10: mov    DWORD PTR [rbx+0x8],eax
    0x1fe5a13: mov    rax,rbx
    0x1fe5a16: add    rsp,0x8
    0x1fe5a1a: pop    rbx
    0x1fe5a1b: pop    r14
    0x1fe5a1d: ret
    */
    xp2::unimplemented(0x1fe59f0);
}

// XP2 pending 0x1ff3cc0
CityPlotReservationInfo::CityPlotReservationInfo(GameCore::AI::CityPlotReservationInfo &&) {
    /* XP2 assembly
    0x1ff3cc0: push   r14
    0x1ff3cc2: push   rbx
    0x1ff3cc3: push   rax
    0x1ff3cc4: mov    rbx,rsi
    0x1ff3cc7: mov    r14,rdi
    0x1ff3cca: mov    eax,DWORD PTR [rbx]
    0x1ff3ccc: mov    DWORD PTR [r14],eax
    0x1ff3ccf: lea    rdi,[r14+0x4]
    0x1ff3cd3: lea    rsi,[rbx+0x4]
    0x1ff3cd7: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x1ff3cdc: mov    eax,DWORD PTR [rbx+0x8]
    0x1ff3cdf: mov    DWORD PTR [r14+0x8],eax
    0x1ff3ce3: add    rsp,0x8
    0x1ff3ce7: pop    rbx
    0x1ff3ce8: pop    r14
    0x1ff3cea: ret
    */
    xp2::unimplemented(0x1ff3cc0);
}

// XP2 pending 0x1ff8fe0
GameCore::AI::CityPlotReservationInfo & CityPlotReservationInfo::operator=(const GameCore::AI::CityPlotReservationInfo &) {
    /* XP2 assembly
    0x1ff8fe0: push   r14
    0x1ff8fe2: push   rbx
    0x1ff8fe3: push   rax
    0x1ff8fe4: mov    r14,rsi
    0x1ff8fe7: mov    rbx,rdi
    0x1ff8fea: mov    eax,DWORD PTR [r14]
    0x1ff8fed: mov    DWORD PTR [rbx],eax
    0x1ff8fef: lea    rdi,[rbx+0x4]
    0x1ff8ff3: lea    rsi,[r14+0x4]
    0x1ff8ff7: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x1ff8ffc: mov    eax,DWORD PTR [r14+0x8]
    0x1ff9000: mov    DWORD PTR [rbx+0x8],eax
    0x1ff9003: mov    rax,rbx
    0x1ff9006: add    rsp,0x8
    0x1ff900a: pop    rbx
    0x1ff900b: pop    r14
    0x1ff900d: ret
    */
    xp2::unimplemented(0x1ff8fe0);
}

// XP2 pending 0x1ff9010
CityPlotReservationInfo::CityPlotReservationInfo(const GameCore::AI::CityPlotReservationInfo &) {
    /* XP2 assembly
    0x1ff9010: push   r14
    0x1ff9012: push   rbx
    0x1ff9013: push   rax
    0x1ff9014: mov    rbx,rsi
    0x1ff9017: mov    r14,rdi
    0x1ff901a: mov    eax,DWORD PTR [rbx]
    0x1ff901c: mov    DWORD PTR [r14],eax
    0x1ff901f: lea    rdi,[r14+0x4]
    0x1ff9023: lea    rsi,[rbx+0x4]
    0x1ff9027: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x1ff902c: mov    eax,DWORD PTR [rbx+0x8]
    0x1ff902f: mov    DWORD PTR [r14+0x8],eax
    0x1ff9033: add    rsp,0x8
    0x1ff9037: pop    rbx
    0x1ff9038: pop    r14
    0x1ff903a: ret
    */
    xp2::unimplemented(0x1ff9010);
}

} // namespace xp2::GameCore::AI
