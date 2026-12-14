#include "xp2/GameCore/City/WonderYieldModifier.hpp"

namespace xp2::GameCore::City {

// XP2 pending 0x2863380
xp2::Type<"AutoVariableString"> WonderYieldModifier::toString() const {
    /* XP2 assembly
    0x2863380: push   r14
    0x2863382: push   rbx
    0x2863383: push   rax
    0x2863384: mov    r14,rsi
    0x2863387: mov    rbx,rdi
    0x286338a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x286338f: mov    esi,0x20
    0x2863394: mov    rdi,rbx
    0x2863397: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x286339c: mov    edx,DWORD PTR [r14]
    0x286339f: mov    ecx,DWORD PTR [r14+0x4]
    0x28633a3: lea    rsi,[rip+0x6bde5a]        # 2f21204 <Serialization::CurrentVersion+0x14>
    0x28633aa: xor    eax,eax
    0x28633ac: mov    rdi,rbx
    0x28633af: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x28633b4: mov    rax,rbx
    0x28633b7: add    rsp,0x8
    0x28633bb: pop    rbx
    0x28633bc: pop    r14
    0x28633be: ret
    0x28633bf: mov    r14,rax
    0x28633c2: mov    rdi,rbx
    0x28633c5: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x28633ca: mov    rdi,r14
    0x28633cd: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2863380);
}

} // namespace xp2::GameCore::City
