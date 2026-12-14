#include "xp2/GameCore/City/ExtraGreatWorkSlots.hpp"

namespace xp2::GameCore::City {

// XP2 pending 0x28633e0
xp2::Type<"AutoVariableString"> ExtraGreatWorkSlots::toString() const {
    /* XP2 assembly
    0x28633e0: push   r14
    0x28633e2: push   rbx
    0x28633e3: push   rax
    0x28633e4: mov    rbx,rsi
    0x28633e7: mov    r14,rdi
    0x28633ea: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x28633ef: mov    esi,0x20
    0x28633f4: mov    rdi,r14
    0x28633f7: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x28633fc: mov    edx,DWORD PTR [rbx]
    0x28633fe: mov    ecx,DWORD PTR [rbx+0x4]
    0x2863401: mov    r8d,DWORD PTR [rbx+0x8]
    0x2863405: lea    rsi,[rip+0x6bde14]        # 2f21220 <Serialization::CurrentVersion+0x30>
    0x286340c: xor    eax,eax
    0x286340e: mov    rdi,r14
    0x2863411: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2863416: mov    rax,r14
    0x2863419: add    rsp,0x8
    0x286341d: pop    rbx
    0x286341e: pop    r14
    0x2863420: ret
    0x2863421: mov    rbx,rax
    0x2863424: mov    rdi,r14
    0x2863427: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x286342c: mov    rdi,rbx
    0x286342f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x28633e0);
}

} // namespace xp2::GameCore::City
