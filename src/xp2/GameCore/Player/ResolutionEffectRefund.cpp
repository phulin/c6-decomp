#include "xp2/GameCore/Player/ResolutionEffectRefund.hpp"

namespace xp2::GameCore::Player {

// XP2 pending 0x2a67840
xp2::Type<"AutoVariableString"> ResolutionEffectRefund::toString() const {
    /* XP2 assembly
    0x2a67840: push   r14
    0x2a67842: push   rbx
    0x2a67843: push   rax
    0x2a67844: mov    rbx,rsi
    0x2a67847: mov    r14,rdi
    0x2a6784a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2a6784f: mov    esi,0x80
    0x2a67854: mov    rdi,r14
    0x2a67857: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2a6785c: mov    edx,DWORD PTR [rbx]
    0x2a6785e: mov    ecx,DWORD PTR [rbx+0x4]
    0x2a67861: mov    r8d,DWORD PTR [rbx+0x8]
    0x2a67865: lea    rsi,[rip+0x4eff7c]        # 2f577e8 <typeinfo name for GameCore::Player::Congress+0x5e8>
    0x2a6786c: xor    eax,eax
    0x2a6786e: mov    rdi,r14
    0x2a67871: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2a67876: mov    rax,r14
    0x2a67879: add    rsp,0x8
    0x2a6787d: pop    rbx
    0x2a6787e: pop    r14
    0x2a67880: ret
    0x2a67881: mov    rbx,rax
    0x2a67884: mov    rdi,r14
    0x2a67887: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a6788c: mov    rdi,rbx
    0x2a6788f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2a67840);
}

} // namespace xp2::GameCore::Player
