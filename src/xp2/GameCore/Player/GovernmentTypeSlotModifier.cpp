#include "xp2/GameCore/Player/GovernmentTypeSlotModifier.hpp"

namespace xp2::GameCore::Player {

// XP2 pending 0x2a81a60
xp2::Type<"AutoVariableString"> GovernmentTypeSlotModifier::toString() const {
    /* XP2 assembly
    0x2a81a60: push   r14
    0x2a81a62: push   rbx
    0x2a81a63: push   rax
    0x2a81a64: mov    rbx,rsi
    0x2a81a67: mov    r14,rdi
    0x2a81a6a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2a81a6f: mov    esi,0x20
    0x2a81a74: mov    rdi,r14
    0x2a81a77: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2a81a7c: mov    edx,DWORD PTR [rbx]
    0x2a81a7e: mov    ecx,DWORD PTR [rbx+0x4]
    0x2a81a81: mov    r8d,DWORD PTR [rbx+0x8]
    0x2a81a85: lea    rsi,[rip+0x4d73f7]        # 2f58e83 <Serialization::CurrentVersion+0xf27>
    0x2a81a8c: xor    eax,eax
    0x2a81a8e: mov    rdi,r14
    0x2a81a91: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2a81a96: mov    rax,r14
    0x2a81a99: add    rsp,0x8
    0x2a81a9d: pop    rbx
    0x2a81a9e: pop    r14
    0x2a81aa0: ret
    0x2a81aa1: mov    rbx,rax
    0x2a81aa4: mov    rdi,r14
    0x2a81aa7: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a81aac: mov    rdi,rbx
    0x2a81aaf: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2a81a60);
}

} // namespace xp2::GameCore::Player
