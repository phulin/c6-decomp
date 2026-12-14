#include "xp2/GameCore/Player/GreatPersonEarnedBoost.hpp"

namespace xp2::GameCore::Player {

// XP2 pending 0x2b14a90
xp2::Type<"AutoVariableString"> GreatPersonEarnedBoost::toString() const {
    /* XP2 assembly
    0x2b14a90: push   r14
    0x2b14a92: push   rbx
    0x2b14a93: push   rax
    0x2b14a94: mov    rbx,rsi
    0x2b14a97: mov    r14,rdi
    0x2b14a9a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2b14a9f: mov    esi,0x100
    0x2b14aa4: mov    rdi,r14
    0x2b14aa7: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2b14aac: mov    edx,DWORD PTR [rbx]
    0x2b14aae: movzx  ecx,BYTE PTR [rbx+0x4]
    0x2b14ab2: movzx  r8d,BYTE PTR [rbx+0x5]
    0x2b14ab7: lea    rsi,[rip+0x44cea0]        # 2f6195e <Serialization::CurrentVersion+0x19a>
    0x2b14abe: xor    eax,eax
    0x2b14ac0: mov    rdi,r14
    0x2b14ac3: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2b14ac8: mov    rax,r14
    0x2b14acb: add    rsp,0x8
    0x2b14acf: pop    rbx
    0x2b14ad0: pop    r14
    0x2b14ad2: ret
    0x2b14ad3: mov    rbx,rax
    0x2b14ad6: mov    rdi,r14
    0x2b14ad9: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2b14ade: mov    rdi,rbx
    0x2b14ae1: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2b14a90);
}

} // namespace xp2::GameCore::Player
