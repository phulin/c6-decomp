#include "xp2/GameCore/Player/TourismIntoFavor.hpp"

namespace xp2::GameCore::Player {

// XP2 pending 0x2a81760
TourismIntoFavor::TourismIntoFavor() {
    /* XP2 assembly
    0x2a81760: mov    QWORD PTR [rdi],0x0
    0x2a81767: ret
    */
    xp2::unimplemented(0x2a81760);
}

// XP2 pending 0x2a81c40
xp2::Type<"AutoVariableString"> TourismIntoFavor::toString() const {
    /* XP2 assembly
    0x2a81c40: push   r14
    0x2a81c42: push   rbx
    0x2a81c43: push   rax
    0x2a81c44: mov    r14,rsi
    0x2a81c47: mov    rbx,rdi
    0x2a81c4a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2a81c4f: mov    esi,0x20
    0x2a81c54: mov    rdi,rbx
    0x2a81c57: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2a81c5c: mov    edx,DWORD PTR [r14]
    0x2a81c5f: mov    ecx,DWORD PTR [r14+0x4]
    0x2a81c63: lea    rsi,[rip+0x4d72e6]        # 2f58f50 <Serialization::CurrentVersion+0xff4>
    0x2a81c6a: xor    eax,eax
    0x2a81c6c: mov    rdi,rbx
    0x2a81c6f: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2a81c74: mov    rax,rbx
    0x2a81c77: add    rsp,0x8
    0x2a81c7b: pop    rbx
    0x2a81c7c: pop    r14
    0x2a81c7e: ret
    0x2a81c7f: mov    r14,rax
    0x2a81c82: mov    rdi,rbx
    0x2a81c85: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a81c8a: mov    rdi,r14
    0x2a81c8d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2a81c40);
}

} // namespace xp2::GameCore::Player
