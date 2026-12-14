#include "xp2/GameCore/Player/BasePromotion.hpp"

namespace xp2::GameCore::Player {

// XP2 pending 0x2ba8790
xp2::Type<"AutoVariableString"> BasePromotion::toString() const {
    /* XP2 assembly
    0x2ba8790: push   r14
    0x2ba8792: push   rbx
    0x2ba8793: push   rax
    0x2ba8794: mov    rbx,rsi
    0x2ba8797: mov    r14,rdi
    0x2ba879a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2ba879f: mov    esi,0x200
    0x2ba87a4: mov    rdi,r14
    0x2ba87a7: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2ba87ac: mov    edx,DWORD PTR [rbx]
    0x2ba87ae: mov    ecx,DWORD PTR [rbx+0x4]
    0x2ba87b1: mov    r8d,DWORD PTR [rbx+0x8]
    0x2ba87b5: lea    rsi,[rip+0x3c1b69]        # 2f6a325 <RecycledIDContainerVersion_Current+0x711>
    0x2ba87bc: xor    eax,eax
    0x2ba87be: mov    rdi,r14
    0x2ba87c1: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2ba87c6: mov    rax,r14
    0x2ba87c9: add    rsp,0x8
    0x2ba87cd: pop    rbx
    0x2ba87ce: pop    r14
    0x2ba87d0: ret
    0x2ba87d1: mov    rbx,rax
    0x2ba87d4: mov    rdi,r14
    0x2ba87d7: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2ba87dc: mov    rdi,rbx
    0x2ba87df: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2ba8790);
}

} // namespace xp2::GameCore::Player
