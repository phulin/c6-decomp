#include "xp2/GameCore/Player/GovernmentSlotReplacement.hpp"

namespace xp2::GameCore::Player {

// XP2 pending 0x2a81a00
xp2::Type<"AutoVariableString"> GovernmentSlotReplacement::toString() const {
    /* XP2 assembly
    0x2a81a00: push   r14
    0x2a81a02: push   rbx
    0x2a81a03: push   rax
    0x2a81a04: mov    r14,rsi
    0x2a81a07: mov    rbx,rdi
    0x2a81a0a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2a81a0f: mov    esi,0x20
    0x2a81a14: mov    rdi,rbx
    0x2a81a17: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2a81a1c: mov    edx,DWORD PTR [r14]
    0x2a81a1f: mov    ecx,DWORD PTR [r14+0x4]
    0x2a81a23: lea    rsi,[rip+0x4d7437]        # 2f58e61 <Serialization::CurrentVersion+0xf05>
    0x2a81a2a: xor    eax,eax
    0x2a81a2c: mov    rdi,rbx
    0x2a81a2f: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2a81a34: mov    rax,rbx
    0x2a81a37: add    rsp,0x8
    0x2a81a3b: pop    rbx
    0x2a81a3c: pop    r14
    0x2a81a3e: ret
    0x2a81a3f: mov    r14,rax
    0x2a81a42: mov    rdi,rbx
    0x2a81a45: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a81a4a: mov    rdi,r14
    0x2a81a4d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2a81a00);
}

} // namespace xp2::GameCore::Player
