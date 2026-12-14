#include "xp2/GameCore/CachedValue.hpp"

namespace xp2::GameCore {

// XP2 pending 0x289bdf0
void CachedValue<xp2::Type<"FixedPointT<8>">>::Reset() {
    /* XP2 assembly
    0x289bdf0: mov    BYTE PTR [rdi+0x4],0x0
    0x289bdf4: ret
    */
    xp2::unimplemented(0x289bdf0);
}

// XP2 pending 0x289be60
CachedValue<xp2::Type<"FixedPointT<8>">>::CachedValue() {
    /* XP2 assembly
    0x289be60: push   rbx
    0x289be61: mov    rbx,rdi
    0x289be64: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x289be69: mov    BYTE PTR [rbx+0x4],0x0
    0x289be6d: pop    rbx
    0x289be6e: ret
    */
    xp2::unimplemented(0x289be60);
}

// XP2 pending 0x289c3e0
bool CachedValue<xp2::Type<"FixedPointT<8>">>::IsCached() const {
    /* XP2 assembly
    0x289c3e0: mov    al,BYTE PTR [rdi+0x4]
    0x289c3e3: ret
    */
    xp2::unimplemented(0x289c3e0);
}

// XP2 pending 0x289c3f0
const xp2::Type<"FixedPointT<8>"> & CachedValue<xp2::Type<"FixedPointT<8>">>::Get() const {
    /* XP2 assembly
    0x289c3f0: mov    rax,rdi
    0x289c3f3: ret
    */
    xp2::unimplemented(0x289c3f0);
}

// XP2 pending 0x289c400
const xp2::Type<"FixedPointT<8>"> & CachedValue<xp2::Type<"FixedPointT<8>">>::Set(const xp2::Type<"FixedPointT<8>"> & kValue) const {
    /* XP2 assembly
    0x289c400: push   rbx
    0x289c401: mov    rbx,rdi
    0x289c404: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x289c409: mov    BYTE PTR [rbx+0x4],0x1
    0x289c40d: mov    rax,rbx
    0x289c410: pop    rbx
    0x289c411: ret
    */
    xp2::unimplemented(0x289c400);
}

// XP2 pending 0x28b7db0
CachedValue<xp2::Type<"FixedPointT<8>">>::CachedValue(CachedValue<xp2::Type<"FixedPointT<8>">> &&) {
    /* XP2 assembly
    0x28b7db0: push   r14
    0x28b7db2: push   rbx
    0x28b7db3: push   rax
    0x28b7db4: mov    rbx,rsi
    0x28b7db7: mov    r14,rdi
    0x28b7dba: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x28b7dbf: mov    al,BYTE PTR [rbx+0x4]
    0x28b7dc2: mov    BYTE PTR [r14+0x4],al
    0x28b7dc6: add    rsp,0x8
    0x28b7dca: pop    rbx
    0x28b7dcb: pop    r14
    0x28b7dcd: ret
    */
    xp2::unimplemented(0x28b7db0);
}

// XP2 pending 0x28b7dd0
CachedValue<xp2::Type<"FixedPointT<8>">> & CachedValue<xp2::Type<"FixedPointT<8>">>::operator=(const CachedValue<xp2::Type<"FixedPointT<8>">> &) {
    /* XP2 assembly
    0x28b7dd0: push   r14
    0x28b7dd2: push   rbx
    0x28b7dd3: push   rax
    0x28b7dd4: mov    r14,rsi
    0x28b7dd7: mov    rbx,rdi
    0x28b7dda: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x28b7ddf: mov    al,BYTE PTR [r14+0x4]
    0x28b7de3: mov    BYTE PTR [rbx+0x4],al
    0x28b7de6: mov    rax,rbx
    0x28b7de9: add    rsp,0x8
    0x28b7ded: pop    rbx
    0x28b7dee: pop    r14
    0x28b7df0: ret
    */
    xp2::unimplemented(0x28b7dd0);
}

// XP2 pending 0x28b7e00
CachedValue<xp2::Type<"FixedPointT<8>">>::CachedValue(const CachedValue<xp2::Type<"FixedPointT<8>">> &) {
    /* XP2 assembly
    0x28b7e00: push   r14
    0x28b7e02: push   rbx
    0x28b7e03: push   rax
    0x28b7e04: mov    rbx,rsi
    0x28b7e07: mov    r14,rdi
    0x28b7e0a: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x28b7e0f: mov    al,BYTE PTR [rbx+0x4]
    0x28b7e12: mov    BYTE PTR [r14+0x4],al
    0x28b7e16: add    rsp,0x8
    0x28b7e1a: pop    rbx
    0x28b7e1b: pop    r14
    0x28b7e1d: ret
    */
    xp2::unimplemented(0x28b7e00);
}

} // namespace xp2::GameCore
