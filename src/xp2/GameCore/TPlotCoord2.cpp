#include "xp2/GameCore/TPlotCoord2.hpp"

namespace xp2::GameCore {

// XP2 pending 0x2cfbc20
TPlotCoord2<xp2::Type<"FixedPointT<8>">>::TPlotCoord2() {
    /* XP2 assembly
    0x2cfbc20: push   r14
    0x2cfbc22: push   rbx
    0x2cfbc23: push   rax
    0x2cfbc24: mov    rbx,rdi
    0x2cfbc27: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x2cfbc2c: lea    r14,[rbx+0x4]
    0x2cfbc30: mov    rdi,r14
    0x2cfbc33: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x2cfbc38: xor    esi,esi
    0x2cfbc3a: mov    rdi,r14
    0x2cfbc3d: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x2cfbc42: mov    rdi,rbx
    0x2cfbc45: mov    rsi,rax
    0x2cfbc48: add    rsp,0x8
    0x2cfbc4c: pop    rbx
    0x2cfbc4d: pop    r14
    0x2cfbc4f: jmp    1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    */
    xp2::unimplemented(0x2cfbc20);
}

// XP2 pending 0x2cfbe10
TPlotCoord2<xp2::Type<"FixedPointT<8>">>::TPlotCoord2(xp2::Type<"FixedPointT<8>"> ii, xp2::Type<"FixedPointT<8>"> jj) {
    /* XP2 assembly
    0x2cfbe10: push   r15
    0x2cfbe12: push   r14
    0x2cfbe14: push   r12
    0x2cfbe16: push   rbx
    0x2cfbe17: push   rax
    0x2cfbe18: mov    r14,rdx
    0x2cfbe1b: mov    r15,rsi
    0x2cfbe1e: mov    rbx,rdi
    0x2cfbe21: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x2cfbe26: lea    r12,[rbx+0x4]
    0x2cfbe2a: mov    rdi,r12
    0x2cfbe2d: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x2cfbe32: mov    rdi,rbx
    0x2cfbe35: mov    rsi,r15
    0x2cfbe38: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2cfbe3d: mov    rdi,r12
    0x2cfbe40: mov    rsi,r14
    0x2cfbe43: add    rsp,0x8
    0x2cfbe47: pop    rbx
    0x2cfbe48: pop    r12
    0x2cfbe4a: pop    r14
    0x2cfbe4c: pop    r15
    0x2cfbe4e: jmp    1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    */
    xp2::unimplemented(0x2cfbe10);
}

// XP2 pending 0x2cfbe60
TPlotCoord2<xp2::Type<"FixedPointT<8>">> & TPlotCoord2<xp2::Type<"FixedPointT<8>">>::operator=(const TPlotCoord2<xp2::Type<"FixedPointT<8>">> &) {
    /* XP2 assembly
    0x2cfbe60: push   r14
    0x2cfbe62: push   rbx
    0x2cfbe63: push   rax
    0x2cfbe64: mov    rbx,rsi
    0x2cfbe67: mov    r14,rdi
    0x2cfbe6a: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2cfbe6f: lea    rdi,[r14+0x4]
    0x2cfbe73: add    rbx,0x4
    0x2cfbe77: mov    rsi,rbx
    0x2cfbe7a: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2cfbe7f: mov    rax,r14
    0x2cfbe82: add    rsp,0x8
    0x2cfbe86: pop    rbx
    0x2cfbe87: pop    r14
    0x2cfbe89: ret
    */
    xp2::unimplemented(0x2cfbe60);
}

// XP2 pending 0x2cfc510
bool TPlotCoord2<xp2::Type<"FixedPointT<8>">>::operator==(const TPlotCoord2<xp2::Type<"FixedPointT<8>">> & rhs) const {
    /* XP2 assembly
    0x2cfc510: push   r14
    0x2cfc512: push   rbx
    0x2cfc513: push   rax
    0x2cfc514: mov    rbx,rsi
    0x2cfc517: mov    r14,rdi
    0x2cfc51a: mov    rdi,rbx
    0x2cfc51d: mov    rsi,r14
    0x2cfc520: call   1f24c70 <FixedPointT<8u>::operator==(FixedPointT<8u> const&) const@plt>
    0x2cfc525: test   al,al
    0x2cfc527: je     2cfc543
    0x2cfc529: add    rbx,0x4
    0x2cfc52d: add    r14,0x4
    0x2cfc531: mov    rdi,rbx
    0x2cfc534: mov    rsi,r14
    0x2cfc537: add    rsp,0x8
    0x2cfc53b: pop    rbx
    0x2cfc53c: pop    r14
    0x2cfc53e: jmp    1f24c70 <FixedPointT<8u>::operator==(FixedPointT<8u> const&) const@plt>
    0x2cfc543: xor    eax,eax
    0x2cfc545: add    rsp,0x8
    0x2cfc549: pop    rbx
    0x2cfc54a: pop    r14
    0x2cfc54c: ret
    */
    xp2::unimplemented(0x2cfc510);
}

// XP2 pending 0x1fcda00
TPlotCoord2<xp2::Type<"int">>::TPlotCoord2(int ii, int jj) {
    /* XP2 assembly
    0x1fcda00: mov    DWORD PTR [rdi],esi
    0x1fcda02: mov    DWORD PTR [rdi+0x4],edx
    0x1fcda05: ret
    */
    xp2::unimplemented(0x1fcda00);
}

// XP2 pending 0x24249e0
TPlotCoord2<xp2::Type<"int">>::operator const int *() const {
    /* XP2 assembly
    0x24249e0: mov    rax,rdi
    0x24249e3: ret
    */
    xp2::unimplemented(0x24249e0);
}

// XP2 pending 0x2ca81a0
TPlotCoord2<xp2::Type<"int">>::operator int *() {
    /* XP2 assembly
    0x2ca81a0: mov    rax,rdi
    0x2ca81a3: ret
    */
    xp2::unimplemented(0x2ca81a0);
}

} // namespace xp2::GameCore
