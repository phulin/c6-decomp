#include "xp2/GameCore/Player/ChopFeatureBehavior.hpp"

namespace xp2::GameCore::Player {

// XP2 pending 0x2b35a90
xp2::Type<"AutoVariableString"> ChopFeatureBehavior::toString() const {
    /* XP2 assembly
    0x2b35a90: push   r14
    0x2b35a92: push   rbx
    0x2b35a93: push   rax
    0x2b35a94: mov    rbx,rsi
    0x2b35a97: mov    r14,rdi
    0x2b35a9a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2b35a9f: mov    esi,0x100
    0x2b35aa4: mov    rdi,r14
    0x2b35aa7: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2b35aac: movzx  ecx,BYTE PTR [rbx+0x4]
    0x2b35ab0: mov    edx,DWORD PTR [rbx]
    0x2b35ab2: mov    r8d,DWORD PTR [rbx+0x8]
    0x2b35ab6: mov    r9d,DWORD PTR [rbx+0xc]
    0x2b35aba: lea    rsi,[rip+0x42cfa6]        # 2f62a67 <typeinfo name for FAutoVariable<GameCore::PlayerTypes, GameCore::Player::Influence>+0x487>
    0x2b35ac1: xor    eax,eax
    0x2b35ac3: mov    rdi,r14
    0x2b35ac6: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2b35acb: mov    rax,r14
    0x2b35ace: add    rsp,0x8
    0x2b35ad2: pop    rbx
    0x2b35ad3: pop    r14
    0x2b35ad5: ret
    0x2b35ad6: mov    rbx,rax
    0x2b35ad9: mov    rdi,r14
    0x2b35adc: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2b35ae1: mov    rdi,rbx
    0x2b35ae4: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2b35a90);
}

} // namespace xp2::GameCore::Player
