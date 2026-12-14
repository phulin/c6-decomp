#include "xp2/GameCore/Player/CounterSpyYieldAward.hpp"

namespace xp2::GameCore::Player {

// XP2 pending 0x2af54f0
xp2::Type<"AutoVariableString"> CounterSpyYieldAward::toString() const {
    /* XP2 assembly
    0x2af54f0: push   r14
    0x2af54f2: push   rbx
    0x2af54f3: push   rax
    0x2af54f4: mov    rbx,rsi
    0x2af54f7: mov    r14,rdi
    0x2af54fa: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2af54ff: mov    esi,0x100
    0x2af5504: mov    rdi,r14
    0x2af5507: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2af550c: mov    edx,DWORD PTR [rbx]
    0x2af550e: mov    ecx,DWORD PTR [rbx+0x4]
    0x2af5511: mov    r8d,DWORD PTR [rbx+0x8]
    0x2af5515: lea    rsi,[rip+0x468db7]        # 2f5e2d3 <GameCore::INVALID_ID+0x2ef>
    0x2af551c: xor    eax,eax
    0x2af551e: mov    rdi,r14
    0x2af5521: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2af5526: mov    rax,r14
    0x2af5529: add    rsp,0x8
    0x2af552d: pop    rbx
    0x2af552e: pop    r14
    0x2af5530: ret
    0x2af5531: mov    rbx,rax
    0x2af5534: mov    rdi,r14
    0x2af5537: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2af553c: mov    rdi,rbx
    0x2af553f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2af54f0);
}

} // namespace xp2::GameCore::Player
