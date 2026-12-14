#include "xp2/GameCore/City/YieldChangeFromFeatures.hpp"

namespace xp2::GameCore::City {

// XP2 pending 0x2863440
xp2::Type<"AutoVariableString"> YieldChangeFromFeatures::toString() const {
    /* XP2 assembly
    0x2863440: push   r14
    0x2863442: push   rbx
    0x2863443: push   rax
    0x2863444: mov    rbx,rsi
    0x2863447: mov    r14,rdi
    0x286344a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x286344f: mov    esi,0x20
    0x2863454: mov    rdi,r14
    0x2863457: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x286345c: mov    edx,DWORD PTR [rbx]
    0x286345e: mov    ecx,DWORD PTR [rbx+0x4]
    0x2863461: mov    r8d,DWORD PTR [rbx+0x8]
    0x2863465: lea    rsi,[rip+0x6bdddd]        # 2f21249 <Serialization::CurrentVersion+0x59>
    0x286346c: xor    eax,eax
    0x286346e: mov    rdi,r14
    0x2863471: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2863476: mov    rax,r14
    0x2863479: add    rsp,0x8
    0x286347d: pop    rbx
    0x286347e: pop    r14
    0x2863480: ret
    0x2863481: mov    rbx,rax
    0x2863484: mov    rdi,r14
    0x2863487: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x286348c: mov    rdi,rbx
    0x286348f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2863440);
}

} // namespace xp2::GameCore::City
