#include "xp2/GameCore/City/HappinessModifiers.hpp"

namespace xp2::GameCore::City {

// XP2 pending 0x289cdc0
xp2::Type<"AutoVariableString"> HappinessModifiers::toString() const {
    /* XP2 assembly
    0x289cdc0: push   r14
    0x289cdc2: push   rbx
    0x289cdc3: push   rax
    0x289cdc4: mov    rbx,rsi
    0x289cdc7: mov    r14,rdi
    0x289cdca: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x289cdcf: mov    esi,0x100
    0x289cdd4: mov    rdi,r14
    0x289cdd7: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x289cddc: mov    edx,DWORD PTR [rbx]
    0x289cdde: mov    ecx,DWORD PTR [rbx+0x4]
    0x289cde1: mov    r8d,DWORD PTR [rbx+0x8]
    0x289cde5: mov    r9d,DWORD PTR [rbx+0xc]
    0x289cde9: mov    eax,DWORD PTR [rbx+0x10]
    0x289cdec: mov    DWORD PTR [rsp],eax
    0x289cdef: lea    rsi,[rip+0x686b96]        # 2f2398c <typeinfo name for GameCore::City::Instance::SubscribeToSignals()::$_5+0xb7c>
    0x289cdf6: xor    eax,eax
    0x289cdf8: mov    rdi,r14
    0x289cdfb: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x289ce00: mov    rax,r14
    0x289ce03: add    rsp,0x8
    0x289ce07: pop    rbx
    0x289ce08: pop    r14
    0x289ce0a: ret
    0x289ce0b: mov    rbx,rax
    0x289ce0e: mov    rdi,r14
    0x289ce11: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x289ce16: mov    rdi,rbx
    0x289ce19: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x289cdc0);
}

} // namespace xp2::GameCore::City
