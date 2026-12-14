#include "xp2/GameCore/Player/PolicyFavor.hpp"

namespace xp2::GameCore::Player {

// XP2 pending 0x2a81880
PolicyFavor::PolicyFavor() {
    /* XP2 assembly
    0x2a81880: mov    eax,0xffffffff
    0x2a81885: mov    QWORD PTR [rdi],rax
    0x2a81888: ret
    */
    xp2::unimplemented(0x2a81880);
}

// XP2 pending 0x2a81d00
xp2::Type<"AutoVariableString"> PolicyFavor::toString() const {
    /* XP2 assembly
    0x2a81d00: push   r14
    0x2a81d02: push   rbx
    0x2a81d03: push   rax
    0x2a81d04: mov    r14,rsi
    0x2a81d07: mov    rbx,rdi
    0x2a81d0a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2a81d0f: mov    esi,0x100
    0x2a81d14: mov    rdi,rbx
    0x2a81d17: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2a81d1c: mov    edx,DWORD PTR [r14]
    0x2a81d1f: mov    ecx,DWORD PTR [r14+0x4]
    0x2a81d23: lea    rsi,[rip+0x4d7264]        # 2f58f8e <Serialization::CurrentVersion+0x1032>
    0x2a81d2a: xor    eax,eax
    0x2a81d2c: mov    rdi,rbx
    0x2a81d2f: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2a81d34: mov    rax,rbx
    0x2a81d37: add    rsp,0x8
    0x2a81d3b: pop    rbx
    0x2a81d3c: pop    r14
    0x2a81d3e: ret
    0x2a81d3f: mov    r14,rax
    0x2a81d42: mov    rdi,rbx
    0x2a81d45: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a81d4a: mov    rdi,r14
    0x2a81d4d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2a81d00);
}

} // namespace xp2::GameCore::Player
