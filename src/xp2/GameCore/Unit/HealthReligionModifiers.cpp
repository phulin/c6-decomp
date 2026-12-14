#include "xp2/GameCore/Unit/HealthReligionModifiers.hpp"

namespace xp2::GameCore::Unit {

// XP2 pending 0x2c2ca60
xp2::Type<"AutoVariableString"> HealthReligionModifiers::toString() const {
    /* XP2 assembly
    0x2c2ca60: push   r14
    0x2c2ca62: push   rbx
    0x2c2ca63: push   rax
    0x2c2ca64: mov    rbx,rsi
    0x2c2ca67: mov    r14,rdi
    0x2c2ca6a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2c2ca6f: mov    esi,0x80
    0x2c2ca74: mov    rdi,r14
    0x2c2ca77: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2c2ca7c: mov    edx,DWORD PTR [rbx]
    0x2c2ca7e: mov    ecx,DWORD PTR [rbx+0x4]
    0x2c2ca81: mov    r8d,DWORD PTR [rbx+0x8]
    0x2c2ca85: movzx  r9d,BYTE PTR [rbx+0xc]
    0x2c2ca8a: lea    rsi,[rip+0x345cce]        # 2f7275f <typeinfo name for GameCore::Unit::Instance+0x96f>
    0x2c2ca91: xor    eax,eax
    0x2c2ca93: mov    rdi,r14
    0x2c2ca96: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2c2ca9b: mov    rax,r14
    0x2c2ca9e: add    rsp,0x8
    0x2c2caa2: pop    rbx
    0x2c2caa3: pop    r14
    0x2c2caa5: ret
    0x2c2caa6: mov    rbx,rax
    0x2c2caa9: mov    rdi,r14
    0x2c2caac: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2c2cab1: mov    rdi,rbx
    0x2c2cab4: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c2ca60);
}

} // namespace xp2::GameCore::Unit
