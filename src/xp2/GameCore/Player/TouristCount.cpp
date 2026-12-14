#include "xp2/GameCore/Player/TouristCount.hpp"

namespace xp2::GameCore::Player {

// XP2 pending 0x2a81ac0
xp2::Type<"AutoVariableString"> TouristCount::toString() const {
    /* XP2 assembly
    0x2a81ac0: push   r14
    0x2a81ac2: push   rbx
    0x2a81ac3: push   rax
    0x2a81ac4: mov    r14,rsi
    0x2a81ac7: mov    rbx,rdi
    0x2a81aca: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2a81acf: mov    esi,0x20
    0x2a81ad4: mov    rdi,rbx
    0x2a81ad7: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2a81adc: mov    edx,DWORD PTR [r14]
    0x2a81adf: mov    ecx,DWORD PTR [r14+0x4]
    0x2a81ae3: lea    rsi,[rip+0x4d73c0]        # 2f58eaa <Serialization::CurrentVersion+0xf4e>
    0x2a81aea: xor    eax,eax
    0x2a81aec: mov    rdi,rbx
    0x2a81aef: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2a81af4: mov    rax,rbx
    0x2a81af7: add    rsp,0x8
    0x2a81afb: pop    rbx
    0x2a81afc: pop    r14
    0x2a81afe: ret
    0x2a81aff: mov    r14,rax
    0x2a81b02: mov    rdi,rbx
    0x2a81b05: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a81b0a: mov    rdi,r14
    0x2a81b0d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2a81ac0);
}

} // namespace xp2::GameCore::Player
