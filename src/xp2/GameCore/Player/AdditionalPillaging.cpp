#include "xp2/GameCore/Player/AdditionalPillaging.hpp"

namespace xp2::GameCore::Player {

// XP2 pending 0x2b35af0
xp2::Type<"AutoVariableString"> AdditionalPillaging::toString() const {
    /* XP2 assembly
    0x2b35af0: push   r14
    0x2b35af2: push   rbx
    0x2b35af3: push   rax
    0x2b35af4: mov    rbx,rsi
    0x2b35af7: mov    r14,rdi
    0x2b35afa: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2b35aff: mov    esi,0x100
    0x2b35b04: mov    rdi,r14
    0x2b35b07: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2b35b0c: mov    edx,DWORD PTR [rbx]
    0x2b35b0e: mov    ecx,DWORD PTR [rbx+0x4]
    0x2b35b11: mov    r8d,DWORD PTR [rbx+0x8]
    0x2b35b15: mov    r9d,DWORD PTR [rbx+0xc]
    0x2b35b19: lea    rsi,[rip+0x42cf81]        # 2f62aa1 <typeinfo name for FAutoVariable<GameCore::PlayerTypes, GameCore::Player::Influence>+0x4c1>
    0x2b35b20: xor    eax,eax
    0x2b35b22: mov    rdi,r14
    0x2b35b25: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2b35b2a: mov    rax,r14
    0x2b35b2d: add    rsp,0x8
    0x2b35b31: pop    rbx
    0x2b35b32: pop    r14
    0x2b35b34: ret
    0x2b35b35: mov    rbx,rax
    0x2b35b38: mov    rdi,r14
    0x2b35b3b: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2b35b40: mov    rdi,rbx
    0x2b35b43: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2b35af0);
}

} // namespace xp2::GameCore::Player
