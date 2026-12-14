#include "xp2/GameCore/Player/FeatureUnlock.hpp"

namespace xp2::GameCore::Player {

// XP2 pending 0x2a812a0
FeatureUnlock::FeatureUnlock() {
    /* XP2 assembly
    0x2a812a0: mov    QWORD PTR [rdi],0xffffffffffffffff
    0x2a812a7: ret
    */
    xp2::unimplemented(0x2a812a0);
}

// XP2 pending 0x2a81be0
xp2::Type<"AutoVariableString"> FeatureUnlock::toString() const {
    /* XP2 assembly
    0x2a81be0: push   r14
    0x2a81be2: push   rbx
    0x2a81be3: push   rax
    0x2a81be4: mov    r14,rsi
    0x2a81be7: mov    rbx,rdi
    0x2a81bea: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2a81bef: mov    esi,0x100
    0x2a81bf4: mov    rdi,rbx
    0x2a81bf7: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2a81bfc: mov    edx,DWORD PTR [r14]
    0x2a81bff: mov    ecx,DWORD PTR [r14+0x4]
    0x2a81c03: lea    rsi,[rip+0x4d732b]        # 2f58f35 <Serialization::CurrentVersion+0xfd9>
    0x2a81c0a: xor    eax,eax
    0x2a81c0c: mov    rdi,rbx
    0x2a81c0f: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2a81c14: mov    rax,rbx
    0x2a81c17: add    rsp,0x8
    0x2a81c1b: pop    rbx
    0x2a81c1c: pop    r14
    0x2a81c1e: ret
    0x2a81c1f: mov    r14,rax
    0x2a81c22: mov    rdi,rbx
    0x2a81c25: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a81c2a: mov    rdi,r14
    0x2a81c2d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2a81be0);
}

} // namespace xp2::GameCore::Player
