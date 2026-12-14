#include "xp2/GameCore/Player/ProposedPromotion.hpp"

namespace xp2::GameCore::Player {

// XP2 pending 0x2ba8730
xp2::Type<"AutoVariableString"> ProposedPromotion::toString() const {
    /* XP2 assembly
    0x2ba8730: push   r14
    0x2ba8732: push   rbx
    0x2ba8733: push   rax
    0x2ba8734: mov    r14,rsi
    0x2ba8737: mov    rbx,rdi
    0x2ba873a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2ba873f: mov    esi,0x200
    0x2ba8744: mov    rdi,rbx
    0x2ba8747: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2ba874c: mov    edx,DWORD PTR [r14]
    0x2ba874f: mov    ecx,DWORD PTR [r14+0x4]
    0x2ba8753: lea    rsi,[rip+0x3c1ba9]        # 2f6a303 <RecycledIDContainerVersion_Current+0x6ef>
    0x2ba875a: xor    eax,eax
    0x2ba875c: mov    rdi,rbx
    0x2ba875f: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2ba8764: mov    rax,rbx
    0x2ba8767: add    rsp,0x8
    0x2ba876b: pop    rbx
    0x2ba876c: pop    r14
    0x2ba876e: ret
    0x2ba876f: mov    r14,rax
    0x2ba8772: mov    rdi,rbx
    0x2ba8775: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2ba877a: mov    rdi,r14
    0x2ba877d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2ba8730);
}

} // namespace xp2::GameCore::Player
