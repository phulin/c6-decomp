#include "xp2/GameCore/District/AppealYieldChange.hpp"

namespace xp2::GameCore::District {

// XP2 pending 0x291d450
xp2::Type<"AutoVariableString"> AppealYieldChange::toString() const {
    /* XP2 assembly
    0x291d450: push   r14
    0x291d452: push   rbx
    0x291d453: push   rax
    0x291d454: mov    rbx,rsi
    0x291d457: mov    r14,rdi
    0x291d45a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x291d45f: mov    esi,0x100
    0x291d464: mov    rdi,r14
    0x291d467: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x291d46c: mov    edx,DWORD PTR [rbx]
    0x291d46e: mov    ecx,DWORD PTR [rbx+0x4]
    0x291d471: mov    r8d,DWORD PTR [rbx+0x8]
    0x291d475: lea    rsi,[rip+0x6136cb]        # 2f30b47 <Serialization::CurrentVersion+0x3f>
    0x291d47c: xor    eax,eax
    0x291d47e: mov    rdi,r14
    0x291d481: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x291d486: mov    rax,r14
    0x291d489: add    rsp,0x8
    0x291d48d: pop    rbx
    0x291d48e: pop    r14
    0x291d490: ret
    0x291d491: mov    rbx,rax
    0x291d494: mov    rdi,r14
    0x291d497: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x291d49c: mov    rdi,rbx
    0x291d49f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x291d450);
}

} // namespace xp2::GameCore::District
