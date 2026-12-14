#include "xp2/GameCore/Player/BuildingFavor.hpp"

namespace xp2::GameCore::Player {

// XP2 pending 0x2a81900
BuildingFavor::BuildingFavor() {
    /* XP2 assembly
    0x2a81900: mov    eax,0xffffffff
    0x2a81905: mov    QWORD PTR [rdi],rax
    0x2a81908: ret
    */
    xp2::unimplemented(0x2a81900);
}

// XP2 pending 0x2a81d60
xp2::Type<"AutoVariableString"> BuildingFavor::toString() const {
    /* XP2 assembly
    0x2a81d60: push   r14
    0x2a81d62: push   rbx
    0x2a81d63: push   rax
    0x2a81d64: mov    r14,rsi
    0x2a81d67: mov    rbx,rdi
    0x2a81d6a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2a81d6f: mov    esi,0x100
    0x2a81d74: mov    rdi,rbx
    0x2a81d77: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2a81d7c: mov    edx,DWORD PTR [r14]
    0x2a81d7f: mov    ecx,DWORD PTR [r14+0x4]
    0x2a81d83: lea    rsi,[rip+0x4d7227]        # 2f58fb1 <Serialization::CurrentVersion+0x1055>
    0x2a81d8a: xor    eax,eax
    0x2a81d8c: mov    rdi,rbx
    0x2a81d8f: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2a81d94: mov    rax,rbx
    0x2a81d97: add    rsp,0x8
    0x2a81d9b: pop    rbx
    0x2a81d9c: pop    r14
    0x2a81d9e: ret
    0x2a81d9f: mov    r14,rax
    0x2a81da2: mov    rdi,rbx
    0x2a81da5: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a81daa: mov    rdi,r14
    0x2a81dad: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2a81d60);
}

} // namespace xp2::GameCore::Player
