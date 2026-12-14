#include "xp2/GameCore/District/AdjacencyBonusMirror.hpp"

namespace xp2::GameCore::District {

// XP2 pending 0x291d3f0
xp2::Type<"AutoVariableString"> AdjacencyBonusMirror::toString() const {
    /* XP2 assembly
    0x291d3f0: push   r14
    0x291d3f2: push   rbx
    0x291d3f3: push   rax
    0x291d3f4: mov    rbx,rsi
    0x291d3f7: mov    r14,rdi
    0x291d3fa: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x291d3ff: mov    esi,0x100
    0x291d404: mov    rdi,r14
    0x291d407: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x291d40c: mov    edx,DWORD PTR [rbx]
    0x291d40e: mov    ecx,DWORD PTR [rbx+0x4]
    0x291d411: mov    r8d,DWORD PTR [rbx+0x8]
    0x291d415: lea    rsi,[rip+0x6136f0]        # 2f30b0c <Serialization::CurrentVersion+0x4>
    0x291d41c: xor    eax,eax
    0x291d41e: mov    rdi,r14
    0x291d421: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x291d426: mov    rax,r14
    0x291d429: add    rsp,0x8
    0x291d42d: pop    rbx
    0x291d42e: pop    r14
    0x291d430: ret
    0x291d431: mov    rbx,rax
    0x291d434: mov    rdi,r14
    0x291d437: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x291d43c: mov    rdi,rbx
    0x291d43f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x291d3f0);
}

} // namespace xp2::GameCore::District
