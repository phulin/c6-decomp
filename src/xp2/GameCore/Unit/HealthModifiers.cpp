#include "xp2/GameCore/Unit/HealthModifiers.hpp"

namespace xp2::GameCore::Unit {

// XP2 pending 0x2c2ca00
xp2::Type<"AutoVariableString"> HealthModifiers::toString() const {
    /* XP2 assembly
    0x2c2ca00: push   r14
    0x2c2ca02: push   rbx
    0x2c2ca03: push   rax
    0x2c2ca04: mov    rbx,rsi
    0x2c2ca07: mov    r14,rdi
    0x2c2ca0a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2c2ca0f: mov    esi,0x80
    0x2c2ca14: mov    rdi,r14
    0x2c2ca17: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2c2ca1c: mov    edx,DWORD PTR [rbx]
    0x2c2ca1e: mov    ecx,DWORD PTR [rbx+0x4]
    0x2c2ca21: mov    r8d,DWORD PTR [rbx+0x8]
    0x2c2ca25: movzx  r9d,BYTE PTR [rbx+0xc]
    0x2c2ca2a: lea    rsi,[rip+0x345cca]        # 2f726fb <typeinfo name for GameCore::Unit::Instance+0x90b>
    0x2c2ca31: xor    eax,eax
    0x2c2ca33: mov    rdi,r14
    0x2c2ca36: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2c2ca3b: mov    rax,r14
    0x2c2ca3e: add    rsp,0x8
    0x2c2ca42: pop    rbx
    0x2c2ca43: pop    r14
    0x2c2ca45: ret
    0x2c2ca46: mov    rbx,rax
    0x2c2ca49: mov    rdi,r14
    0x2c2ca4c: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2c2ca51: mov    rdi,rbx
    0x2c2ca54: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c2ca00);
}

} // namespace xp2::GameCore::Unit
