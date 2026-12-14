#include "xp2/GameCore/Player/GreatWorkObjectTourismModifier.hpp"

namespace xp2::GameCore::Player {

// XP2 pending 0x2a81ca0
xp2::Type<"AutoVariableString"> GreatWorkObjectTourismModifier::toString() const {
    /* XP2 assembly
    0x2a81ca0: push   r14
    0x2a81ca2: push   rbx
    0x2a81ca3: push   rax
    0x2a81ca4: mov    r14,rsi
    0x2a81ca7: mov    rbx,rdi
    0x2a81caa: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2a81caf: mov    esi,0x100
    0x2a81cb4: mov    rdi,rbx
    0x2a81cb7: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2a81cbc: mov    edx,DWORD PTR [r14]
    0x2a81cbf: mov    ecx,DWORD PTR [r14+0x4]
    0x2a81cc3: lea    rsi,[rip+0x4d72a3]        # 2f58f6d <Serialization::CurrentVersion+0x1011>
    0x2a81cca: xor    eax,eax
    0x2a81ccc: mov    rdi,rbx
    0x2a81ccf: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2a81cd4: mov    rax,rbx
    0x2a81cd7: add    rsp,0x8
    0x2a81cdb: pop    rbx
    0x2a81cdc: pop    r14
    0x2a81cde: ret
    0x2a81cdf: mov    r14,rax
    0x2a81ce2: mov    rdi,rbx
    0x2a81ce5: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a81cea: mov    rdi,r14
    0x2a81ced: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2a81ca0);
}

} // namespace xp2::GameCore::Player
