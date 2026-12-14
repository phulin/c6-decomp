#include "xp2/GameCore/Cache/PlayerReligion/EventStream/Entry.hpp"

namespace xp2::GameCore::Cache::PlayerReligion::EventStream {

// XP2 pending 0x27e6ae0
Entry::Entry() {
    /* XP2 assembly
    0x27e6ae0: push   r15
    0x27e6ae2: push   r14
    0x27e6ae4: push   rbx
    0x27e6ae5: sub    rsp,0x10
    0x27e6ae9: mov    rbx,rdi
    0x27e6aec: lea    rdi,[rbx+0x8]
    0x27e6af0: call   1e56fb0 <GameCore::PlayerReligion::Reflection::Variants1::Variants1()@plt>
    0x27e6af5: add    rbx,0x38
    0x27e6af9: lea    r14,[rsp+0x8]
    0x27e6afe: xor    esi,esi
    0x27e6b00: mov    rdi,r14
    0x27e6b03: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x27e6b08: mov    r15,rsp
    0x27e6b0b: xor    esi,esi
    0x27e6b0d: mov    rdi,r15
    0x27e6b10: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x27e6b15: mov    esi,0x1
    0x27e6b1a: mov    rdi,rbx
    0x27e6b1d: mov    rdx,r14
    0x27e6b20: mov    rcx,r15
    0x27e6b23: call   1fa8c80 <GameAttribute::GameAttribute(bool, FixedPointT<8u>, FixedPointT<8u>)@plt>
    0x27e6b28: add    rsp,0x10
    0x27e6b2c: pop    rbx
    0x27e6b2d: pop    r14
    0x27e6b2f: pop    r15
    0x27e6b31: ret
    */
    xp2::unimplemented(0x27e6ae0);
}

// XP2 pending 0x27e74f0
Entry::~Entry() {
    /* XP2 assembly
    0x27e74f0: add    rdi,0x38
    0x27e74f4: jmp    1e5eba0 <GameAttribute::~GameAttribute()@plt>
    */
    xp2::unimplemented(0x27e74f0);
}

} // namespace xp2::GameCore::Cache::PlayerReligion::EventStream
