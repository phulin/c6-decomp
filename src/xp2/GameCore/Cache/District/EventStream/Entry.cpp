#include "xp2/GameCore/Cache/District/EventStream/Entry.hpp"

namespace xp2::GameCore::Cache::District::EventStream {

// XP2 pending 0x27264b0
Entry::Entry() {
    /* XP2 assembly
    0x27264b0: push   rbx
    0x27264b1: mov    rbx,rdi
    0x27264b4: lea    rdi,[rbx+0x4]
    0x27264b8: call   1f82180 <GameCore::District::Reflection::Constants1::Constants1()@plt>
    0x27264bd: add    rbx,0x18
    0x27264c1: mov    rdi,rbx
    0x27264c4: pop    rbx
    0x27264c5: jmp    1ebcaa0 <GameCore::District::Reflection::Variants1::Variants1()@plt>
    */
    xp2::unimplemented(0x27264b0);
}

// XP2 pending 0x2726540
Entry::~Entry() {
    /* XP2 assembly
    0x2726540: add    rdi,0x18
    0x2726544: jmp    1e644d0 <GameCore::District::Reflection::Variants1::~Variants1()@plt>
    */
    xp2::unimplemented(0x2726540);
}

// XP2 pending 0x2726b20
Entry::Entry(GameCore::Cache::District::EventStream::Entry &&) {
    /* XP2 assembly
    0x2726b20: push   r14
    0x2726b22: push   rbx
    0x2726b23: push   rax
    0x2726b24: mov    r14,rsi
    0x2726b27: mov    rbx,rdi
    0x2726b2a: mov    eax,DWORD PTR [r14]
    0x2726b2d: mov    DWORD PTR [rbx],eax
    0x2726b2f: lea    rdi,[rbx+0x4]
    0x2726b33: lea    rsi,[r14+0x4]
    0x2726b37: call   1f04db0 <GameCore::District::Reflection::Constants1::Constants1(GameCore::District::Reflection::Constants1&&)@plt>
    0x2726b3c: add    rbx,0x18
    0x2726b40: add    r14,0x18
    0x2726b44: mov    rdi,rbx
    0x2726b47: mov    rsi,r14
    0x2726b4a: add    rsp,0x8
    0x2726b4e: pop    rbx
    0x2726b4f: pop    r14
    0x2726b51: jmp    1e48490 <GameCore::District::Reflection::Variants1::Variants1(GameCore::District::Reflection::Variants1&&)@plt>
    */
    xp2::unimplemented(0x2726b20);
}

// XP2 pending 0x27274b0
Entry::Entry(const GameCore::Cache::District::EventStream::Entry &) {
    /* XP2 assembly
    0x27274b0: push   r14
    0x27274b2: push   rbx
    0x27274b3: push   rax
    0x27274b4: mov    r14,rsi
    0x27274b7: mov    rbx,rdi
    0x27274ba: mov    eax,DWORD PTR [r14]
    0x27274bd: mov    DWORD PTR [rbx],eax
    0x27274bf: lea    rdi,[rbx+0x4]
    0x27274c3: lea    rsi,[r14+0x4]
    0x27274c7: call   1efbb70 <GameCore::District::Reflection::Constants1::Constants1(GameCore::District::Reflection::Constants1 const&)@plt>
    0x27274cc: add    rbx,0x18
    0x27274d0: add    r14,0x18
    0x27274d4: mov    rdi,rbx
    0x27274d7: mov    rsi,r14
    0x27274da: add    rsp,0x8
    0x27274de: pop    rbx
    0x27274df: pop    r14
    0x27274e1: jmp    1e92da0 <GameCore::District::Reflection::Variants1::Variants1(GameCore::District::Reflection::Variants1 const&)@plt>
    */
    xp2::unimplemented(0x27274b0);
}

} // namespace xp2::GameCore::Cache::District::EventStream
