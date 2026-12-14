#include "xp2/GameCore/Unit/MovementModifiers.hpp"

namespace xp2::GameCore::Unit {

// XP2 pending 0x2c2cac0
xp2::Type<"AutoVariableString"> MovementModifiers::toString() const {
    /* XP2 assembly
    0x2c2cac0: push   rbp
    0x2c2cac1: push   r15
    0x2c2cac3: push   r14
    0x2c2cac5: push   r13
    0x2c2cac7: push   r12
    0x2c2cac9: push   rbx
    0x2c2caca: push   rax
    0x2c2cacb: mov    rbx,rsi
    0x2c2cace: mov    r14,rdi
    0x2c2cad1: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2c2cad6: mov    esi,0x40
    0x2c2cadb: mov    rdi,r14
    0x2c2cade: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2c2cae3: mov    r9d,DWORD PTR [rbx]
    0x2c2cae6: mov    edx,DWORD PTR [rbx+0x4]
    0x2c2cae9: mov    ecx,DWORD PTR [rbx+0x8]
    0x2c2caec: mov    r8d,DWORD PTR [rbx+0xc]
    0x2c2caf0: movzx  r10d,BYTE PTR [rbx+0x14]
    0x2c2caf5: movzx  r11d,BYTE PTR [rbx+0x15]
    0x2c2cafa: movzx  r15d,BYTE PTR [rbx+0x16]
    0x2c2caff: movzx  r12d,BYTE PTR [rbx+0x17]
    0x2c2cb04: movzx  r13d,BYTE PTR [rbx+0x18]
    0x2c2cb09: movzx  ebp,BYTE PTR [rbx+0x19]
    0x2c2cb0d: mov    ebx,DWORD PTR [rbx+0x10]
    0x2c2cb10: sub    rsp,0x8
    0x2c2cb14: lea    rsi,[rip+0x345cc8]        # 2f727e3 <typeinfo name for GameCore::Unit::Instance+0x9f3>
    0x2c2cb1b: mov    eax,0x0
    0x2c2cb20: mov    rdi,r14
    0x2c2cb23: push   rbx
    0x2c2cb24: push   rbp
    0x2c2cb25: push   r13
    0x2c2cb27: push   r12
    0x2c2cb29: push   r15
    0x2c2cb2b: push   r11
    0x2c2cb2d: push   r10
    0x2c2cb2f: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2c2cb34: add    rsp,0x40
    0x2c2cb38: mov    rax,r14
    0x2c2cb3b: add    rsp,0x8
    0x2c2cb3f: pop    rbx
    0x2c2cb40: pop    r12
    0x2c2cb42: pop    r13
    0x2c2cb44: pop    r14
    0x2c2cb46: pop    r15
    0x2c2cb48: pop    rbp
    0x2c2cb49: ret
    0x2c2cb4a: mov    rbx,rax
    0x2c2cb4d: mov    rdi,r14
    0x2c2cb50: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2c2cb55: mov    rdi,rbx
    0x2c2cb58: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c2cac0);
}

} // namespace xp2::GameCore::Unit
