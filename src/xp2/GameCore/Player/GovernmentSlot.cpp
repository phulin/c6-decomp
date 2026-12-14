#include "xp2/GameCore/Player/GovernmentSlot.hpp"

namespace xp2::GameCore::Player {

// XP2 pending 0x2a819a0
xp2::Type<"AutoVariableString"> GovernmentSlot::toString() const {
    /* XP2 assembly
    0x2a819a0: push   r14
    0x2a819a2: push   rbx
    0x2a819a3: push   rax
    0x2a819a4: mov    r14,rsi
    0x2a819a7: mov    rbx,rdi
    0x2a819aa: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2a819af: mov    esi,0x20
    0x2a819b4: mov    rdi,rbx
    0x2a819b7: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2a819bc: mov    edx,DWORD PTR [r14]
    0x2a819bf: mov    ecx,DWORD PTR [r14+0x4]
    0x2a819c3: lea    rsi,[rip+0x4d7479]        # 2f58e43 <Serialization::CurrentVersion+0xee7>
    0x2a819ca: xor    eax,eax
    0x2a819cc: mov    rdi,rbx
    0x2a819cf: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2a819d4: mov    rax,rbx
    0x2a819d7: add    rsp,0x8
    0x2a819db: pop    rbx
    0x2a819dc: pop    r14
    0x2a819de: ret
    0x2a819df: mov    r14,rax
    0x2a819e2: mov    rdi,rbx
    0x2a819e5: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a819ea: mov    rdi,r14
    0x2a819ed: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2a819a0);
}

} // namespace xp2::GameCore::Player
