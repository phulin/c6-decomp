#include "xp2/GameCore/Unit/SightModifiers.hpp"

namespace xp2::GameCore::Unit {

// XP2 pending 0x2c2cb60
xp2::Type<"AutoVariableString"> SightModifiers::toString() const {
    /* XP2 assembly
    0x2c2cb60: push   r14
    0x2c2cb62: push   rbx
    0x2c2cb63: push   rax
    0x2c2cb64: mov    r14,rsi
    0x2c2cb67: mov    rbx,rdi
    0x2c2cb6a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2c2cb6f: mov    esi,0x40
    0x2c2cb74: mov    rdi,rbx
    0x2c2cb77: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2c2cb7c: mov    edx,DWORD PTR [r14]
    0x2c2cb7f: mov    ecx,DWORD PTR [r14+0x4]
    0x2c2cb83: lea    rsi,[rip+0x345d6e]        # 2f728f8 <typeinfo name for GameCore::Unit::Instance+0xb08>
    0x2c2cb8a: xor    eax,eax
    0x2c2cb8c: mov    rdi,rbx
    0x2c2cb8f: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2c2cb94: mov    rax,rbx
    0x2c2cb97: add    rsp,0x8
    0x2c2cb9b: pop    rbx
    0x2c2cb9c: pop    r14
    0x2c2cb9e: ret
    0x2c2cb9f: mov    r14,rax
    0x2c2cba2: mov    rdi,rbx
    0x2c2cba5: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2c2cbaa: mov    rdi,r14
    0x2c2cbad: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c2cb60);
}

} // namespace xp2::GameCore::Unit
