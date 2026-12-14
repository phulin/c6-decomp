#include "xp2/GameCore/Cache/PlayerDiplomacy/EventStream/Entry.hpp"

namespace xp2::GameCore::Cache::PlayerDiplomacy::EventStream {

// XP2 pending 0x27cfb90
Entry::Entry() {
    /* XP2 assembly
    0x27cfb90: add    rdi,0x8
    0x27cfb94: jmp    1e5cec0 <GameCore::PlayerDiplomacy::Reflection::Variants1::Variants1()@plt>
    */
    xp2::unimplemented(0x27cfb90);
}

// XP2 pending 0x27cfc10
Entry::~Entry() {
    /* XP2 assembly
    0x27cfc10: add    rdi,0x8
    0x27cfc14: jmp    1f5d340 <GameCore::PlayerDiplomacy::Reflection::Variants1::~Variants1()@plt>
    */
    xp2::unimplemented(0x27cfc10);
}

// XP2 pending 0x27d0130
Entry::Entry(GameCore::Cache::PlayerDiplomacy::EventStream::Entry &&) {
    /* XP2 assembly
    0x27d0130: push   r14
    0x27d0132: push   rbx
    0x27d0133: push   rax
    0x27d0134: mov    r14,rsi
    0x27d0137: mov    rbx,rdi
    0x27d013a: mov    eax,DWORD PTR [r14]
    0x27d013d: mov    DWORD PTR [rbx],eax
    0x27d013f: lea    rdi,[rbx+0x8]
    0x27d0143: lea    rsi,[r14+0x8]
    0x27d0147: call   1fb78e0 <GameCore::PlayerDiplomacy::Reflection::Variants1::Variants1(GameCore::PlayerDiplomacy::Reflection::Variants1&&)@plt>
    0x27d014c: add    rbx,0xd50
    0x27d0153: add    r14,0xd50
    0x27d015a: mov    edx,0x400
    0x27d015f: mov    rdi,rbx
    0x27d0162: mov    rsi,r14
    0x27d0165: add    rsp,0x8
    0x27d0169: pop    rbx
    0x27d016a: pop    r14
    0x27d016c: jmp    1e25e30 <memcpy@plt>
    */
    xp2::unimplemented(0x27d0130);
}

// XP2 pending 0x27d0800
Entry::Entry(const GameCore::Cache::PlayerDiplomacy::EventStream::Entry &) {
    /* XP2 assembly
    0x27d0800: push   r14
    0x27d0802: push   rbx
    0x27d0803: push   rax
    0x27d0804: mov    r14,rsi
    0x27d0807: mov    rbx,rdi
    0x27d080a: mov    eax,DWORD PTR [r14]
    0x27d080d: mov    DWORD PTR [rbx],eax
    0x27d080f: lea    rdi,[rbx+0x8]
    0x27d0813: lea    rsi,[r14+0x8]
    0x27d0817: call   1e40220 <GameCore::PlayerDiplomacy::Reflection::Variants1::Variants1(GameCore::PlayerDiplomacy::Reflection::Variants1 const&)@plt>
    0x27d081c: add    rbx,0xd50
    0x27d0823: add    r14,0xd50
    0x27d082a: mov    edx,0x400
    0x27d082f: mov    rdi,rbx
    0x27d0832: mov    rsi,r14
    0x27d0835: add    rsp,0x8
    0x27d0839: pop    rbx
    0x27d083a: pop    r14
    0x27d083c: jmp    1e25e30 <memcpy@plt>
    */
    xp2::unimplemented(0x27d0800);
}

} // namespace xp2::GameCore::Cache::PlayerDiplomacy::EventStream
