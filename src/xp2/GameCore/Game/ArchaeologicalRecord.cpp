#include "xp2/GameCore/Game/ArchaeologicalRecord.hpp"

namespace xp2::GameCore::Game {

// XP2 pending 0x295ec30
xp2::Type<"AutoVariableString"> ArchaeologicalRecord::toString() const {
    /* XP2 assembly
    0x295ec30: push   r14
    0x295ec32: push   rbx
    0x295ec33: push   rax
    0x295ec34: mov    rbx,rsi
    0x295ec37: mov    r14,rdi
    0x295ec3a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x295ec3f: mov    esi,0x100
    0x295ec44: mov    rdi,r14
    0x295ec47: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x295ec4c: mov    edx,DWORD PTR [rbx]
    0x295ec4e: mov    ecx,DWORD PTR [rbx+0x4]
    0x295ec51: mov    r8d,DWORD PTR [rbx+0x8]
    0x295ec55: mov    r9d,DWORD PTR [rbx+0xc]
    0x295ec59: mov    r10d,DWORD PTR [rbx+0x10]
    0x295ec5d: mov    r11d,DWORD PTR [rbx+0x14]
    0x295ec61: mov    ebx,DWORD PTR [rbx+0x18]
    0x295ec64: sub    rsp,0x8
    0x295ec68: lea    rsi,[rip+0x5d6f7f]        # 2f35bee <typeinfo name for GameCore::Game::Archaeology+0x1e>
    0x295ec6f: mov    eax,0x0
    0x295ec74: mov    rdi,r14
    0x295ec77: push   rbx
    0x295ec78: push   r11
    0x295ec7a: push   r10
    0x295ec7c: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x295ec81: add    rsp,0x20
    0x295ec85: mov    rax,r14
    0x295ec88: add    rsp,0x8
    0x295ec8c: pop    rbx
    0x295ec8d: pop    r14
    0x295ec8f: ret
    0x295ec90: mov    rbx,rax
    0x295ec93: mov    rdi,r14
    0x295ec96: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x295ec9b: mov    rdi,rbx
    0x295ec9e: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x295ec30);
}

} // namespace xp2::GameCore::Game
