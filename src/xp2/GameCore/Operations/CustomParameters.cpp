#include "xp2/GameCore/Operations/CustomParameters.hpp"

namespace xp2::GameCore::Operations {

// XP2 pending 0x2a50150
xp2::Type<"AutoVariableString"> CustomParameters::toString() const {
    /* XP2 assembly
    0x2a50150: push   r14
    0x2a50152: push   rbx
    0x2a50153: push   rax
    0x2a50154: mov    rbx,rsi
    0x2a50157: mov    r14,rdi
    0x2a5015a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2a5015f: mov    esi,0x80
    0x2a50164: mov    rdi,r14
    0x2a50167: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2a5016c: mov    edx,DWORD PTR [rbx]
    0x2a5016e: mov    ecx,DWORD PTR [rbx+0x4]
    0x2a50171: mov    r8d,DWORD PTR [rbx+0x10]
    0x2a50175: lea    rsi,[rip+0x506453]        # 2f565cf <GameCore::Map::SparseComponentIDGrid_CurrentVersion+0x83>
    0x2a5017c: xor    eax,eax
    0x2a5017e: mov    rdi,r14
    0x2a50181: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2a50186: mov    rax,r14
    0x2a50189: add    rsp,0x8
    0x2a5018d: pop    rbx
    0x2a5018e: pop    r14
    0x2a50190: ret
    0x2a50191: mov    rbx,rax
    0x2a50194: mov    rdi,r14
    0x2a50197: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a5019c: mov    rdi,rbx
    0x2a5019f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2a50150);
}

} // namespace xp2::GameCore::Operations
