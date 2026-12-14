#include "xp2/GameCore/Player/RandomPromotionSelection.hpp"

namespace xp2::GameCore::Player {

// XP2 pending 0x2ba86d0
xp2::Type<"AutoVariableString"> RandomPromotionSelection::toString() const {
    /* XP2 assembly
    0x2ba86d0: push   r14
    0x2ba86d2: push   rbx
    0x2ba86d3: push   rax
    0x2ba86d4: mov    r14,rsi
    0x2ba86d7: mov    rbx,rdi
    0x2ba86da: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2ba86df: mov    esi,0x200
    0x2ba86e4: mov    rdi,rbx
    0x2ba86e7: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2ba86ec: mov    edx,DWORD PTR [r14]
    0x2ba86ef: mov    ecx,DWORD PTR [r14+0x4]
    0x2ba86f3: lea    rsi,[rip+0x3c1be0]        # 2f6a2da <RecycledIDContainerVersion_Current+0x6c6>
    0x2ba86fa: xor    eax,eax
    0x2ba86fc: mov    rdi,rbx
    0x2ba86ff: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2ba8704: mov    rax,rbx
    0x2ba8707: add    rsp,0x8
    0x2ba870b: pop    rbx
    0x2ba870c: pop    r14
    0x2ba870e: ret
    0x2ba870f: mov    r14,rax
    0x2ba8712: mov    rdi,rbx
    0x2ba8715: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2ba871a: mov    rdi,r14
    0x2ba871d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2ba86d0);
}

} // namespace xp2::GameCore::Player
