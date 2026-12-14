#include "xp2/GameCore/Operations/Operation.hpp"

namespace xp2::GameCore::Operations {

// XP2 pending 0x2a500c0
xp2::Type<"AutoVariableString"> Operation::toString() const {
    /* XP2 assembly
    0x2a500c0: push   r14
    0x2a500c2: push   rbx
    0x2a500c3: sub    rsp,0x28
    0x2a500c7: mov    rbx,rsi
    0x2a500ca: mov    r14,rdi
    0x2a500cd: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2a500d2: mov    esi,0x80
    0x2a500d7: mov    rdi,r14
    0x2a500da: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2a500df: mov    edx,DWORD PTR [rbx]
    0x2a500e1: mov    ecx,DWORD PTR [rbx+0x4]
    0x2a500e4: lea    rsi,[rip+0x5064c3]        # 2f565ae <GameCore::Map::SparseComponentIDGrid_CurrentVersion+0x62>
    0x2a500eb: xor    eax,eax
    0x2a500ed: mov    rdi,r14
    0x2a500f0: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2a500f5: add    rbx,0x8
    0x2a500f9: lea    rdi,[rsp+0x8]
    0x2a500fe: mov    rsi,rbx
    0x2a50101: call   1f02e00 <GameCore::Operations::CustomParameters::toString() const@plt>
    0x2a50106: lea    rsi,[rsp+0x8]
    0x2a5010b: mov    rdi,r14
    0x2a5010e: call   1ef1860 <eastl::basic_string<char, eastl::allocator>::operator+=(eastl::basic_string<char, eastl::allocator> const&)@plt>
    0x2a50113: lea    rdi,[rsp+0x8]
    0x2a50118: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a5011d: mov    rax,r14
    0x2a50120: add    rsp,0x28
    0x2a50124: pop    rbx
    0x2a50125: pop    r14
    0x2a50127: ret
    0x2a50128: mov    rbx,rax
    0x2a5012b: lea    rdi,[rsp+0x8]
    0x2a50130: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a50135: jmp    2a5013c
    0x2a50137: jmp    2a50139
    0x2a50139: mov    rbx,rax
    0x2a5013c: mov    rdi,r14
    0x2a5013f: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a50144: mov    rdi,rbx
    0x2a50147: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2a500c0);
}

} // namespace xp2::GameCore::Operations
