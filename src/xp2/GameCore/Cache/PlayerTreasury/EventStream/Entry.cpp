#include "xp2/GameCore/Cache/PlayerTreasury/EventStream/Entry.hpp"

namespace xp2::GameCore::Cache::PlayerTreasury::EventStream {

// XP2 pending 0x27f2090
Entry::Entry() {
    /* XP2 assembly
    0x27f2090: push   r15
    0x27f2092: push   r14
    0x27f2094: push   r12
    0x27f2096: push   rbx
    0x27f2097: sub    rsp,0x28
    0x27f209b: mov    rbx,rdi
    0x27f209e: lea    rdi,[rbx+0x4]
    0x27f20a2: call   1ed1970 <GameCore::PlayerTreasury::Reflection::Variants1::Variants1()@plt>
    0x27f20a7: lea    r14,[rbx+0x20]
    0x27f20ab: lea    r15,[rsp+0x20]
    0x27f20b0: xor    esi,esi
    0x27f20b2: mov    rdi,r15
    0x27f20b5: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x27f20ba: lea    r12,[rsp+0x18]
    0x27f20bf: xor    esi,esi
    0x27f20c1: mov    rdi,r12
    0x27f20c4: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x27f20c9: mov    esi,0x1
    0x27f20ce: mov    rdi,r14
    0x27f20d1: mov    rdx,r15
    0x27f20d4: mov    rcx,r12
    0x27f20d7: call   1fa8c80 <GameAttribute::GameAttribute(bool, FixedPointT<8u>, FixedPointT<8u>)@plt>
    0x27f20dc: lea    rdi,[rsp+0x10]
    0x27f20e1: xor    esi,esi
    0x27f20e3: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x27f20e8: lea    rdi,[rsp+0x8]
    0x27f20ed: xor    esi,esi
    0x27f20ef: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x27f20f4: sub    rbx,0xffffffffffffff80
    0x27f20f8: lea    rdx,[rsp+0x10]
    0x27f20fd: lea    rcx,[rsp+0x8]
    0x27f2102: mov    esi,0x1
    0x27f2107: mov    rdi,rbx
    0x27f210a: call   1fa8c80 <GameAttribute::GameAttribute(bool, FixedPointT<8u>, FixedPointT<8u>)@plt>
    0x27f210f: add    rsp,0x28
    0x27f2113: pop    rbx
    0x27f2114: pop    r12
    0x27f2116: pop    r14
    0x27f2118: pop    r15
    0x27f211a: ret
    0x27f211b: mov    rbx,rax
    0x27f211e: mov    rdi,r14
    0x27f2121: call   1e5eba0 <GameAttribute::~GameAttribute()@plt>
    0x27f2126: mov    rdi,rbx
    0x27f2129: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27f2090);
}

// XP2 pending 0x27f2ae0
Entry::~Entry() {
    /* XP2 assembly
    0x27f2ae0: push   rbx
    0x27f2ae1: mov    rbx,rdi
    0x27f2ae4: sub    rdi,0xffffffffffffff80
    0x27f2ae8: call   1e5eba0 <GameAttribute::~GameAttribute()@plt>
    0x27f2aed: add    rbx,0x20
    0x27f2af1: mov    rdi,rbx
    0x27f2af4: pop    rbx
    0x27f2af5: jmp    1e5eba0 <GameAttribute::~GameAttribute()@plt>
    */
    xp2::unimplemented(0x27f2ae0);
}

} // namespace xp2::GameCore::Cache::PlayerTreasury::EventStream
