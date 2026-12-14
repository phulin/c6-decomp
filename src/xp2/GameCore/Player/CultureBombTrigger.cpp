#include "xp2/GameCore/Player/CultureBombTrigger.hpp"

namespace xp2::GameCore::Player {

// XP2 pending 0x2a81340
CultureBombTrigger::CultureBombTrigger() {
    /* XP2 assembly
    0x2a81340: mov    QWORD PTR [rdi],0xffffffffffffffff
    0x2a81347: mov    DWORD PTR [rdi+0x8],0xffffffff
    0x2a8134e: mov    BYTE PTR [rdi+0xc],0x1
    0x2a81352: ret
    */
    xp2::unimplemented(0x2a81340);
}

// XP2 pending 0x2a81b80
xp2::Type<"AutoVariableString"> CultureBombTrigger::toString() const {
    /* XP2 assembly
    0x2a81b80: push   r14
    0x2a81b82: push   rbx
    0x2a81b83: push   rax
    0x2a81b84: mov    rbx,rsi
    0x2a81b87: mov    r14,rdi
    0x2a81b8a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2a81b8f: mov    esi,0x20
    0x2a81b94: mov    rdi,r14
    0x2a81b97: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2a81b9c: mov    edx,DWORD PTR [rbx]
    0x2a81b9e: mov    ecx,DWORD PTR [rbx+0x4]
    0x2a81ba1: mov    r8d,DWORD PTR [rbx+0x8]
    0x2a81ba5: movzx  r9d,BYTE PTR [rbx+0xc]
    0x2a81baa: lea    rsi,[rip+0x4d733c]        # 2f58eed <Serialization::CurrentVersion+0xf91>
    0x2a81bb1: xor    eax,eax
    0x2a81bb3: mov    rdi,r14
    0x2a81bb6: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2a81bbb: mov    rax,r14
    0x2a81bbe: add    rsp,0x8
    0x2a81bc2: pop    rbx
    0x2a81bc3: pop    r14
    0x2a81bc5: ret
    0x2a81bc6: mov    rbx,rax
    0x2a81bc9: mov    rdi,r14
    0x2a81bcc: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a81bd1: mov    rdi,rbx
    0x2a81bd4: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2a81b80);
}

} // namespace xp2::GameCore::Player
