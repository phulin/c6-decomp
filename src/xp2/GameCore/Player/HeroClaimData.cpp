#include "xp2/GameCore/Player/HeroClaimData.hpp"

namespace xp2::GameCore::Player {

// XP2 pending 0x269df60
xp2::Type<"AutoVariableString"> HeroClaimData::toString() const {
    /* XP2 assembly
    0x269df60: push   r14
    0x269df62: push   rbx
    0x269df63: push   rax
    0x269df64: mov    rbx,rsi
    0x269df67: mov    r14,rdi
    0x269df6a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x269df6f: mov    esi,0x200
    0x269df74: mov    rdi,r14
    0x269df77: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x269df7c: mov    edx,DWORD PTR [rbx]
    0x269df7e: mov    ecx,DWORD PTR [rbx+0x4]
    0x269df81: mov    r8d,DWORD PTR [rbx+0x8]
    0x269df85: lea    rsi,[rip+0x86476c]        # 2f026f8 <Serialization::CurrentVersion+0x34c>
    0x269df8c: xor    eax,eax
    0x269df8e: mov    rdi,r14
    0x269df91: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x269df96: mov    rax,r14
    0x269df99: add    rsp,0x8
    0x269df9d: pop    rbx
    0x269df9e: pop    r14
    0x269dfa0: ret
    0x269dfa1: mov    rbx,rax
    0x269dfa4: mov    rdi,r14
    0x269dfa7: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x269dfac: mov    rdi,rbx
    0x269dfaf: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x269df60);
}

} // namespace xp2::GameCore::Player
