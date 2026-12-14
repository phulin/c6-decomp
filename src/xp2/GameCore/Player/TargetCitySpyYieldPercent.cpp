#include "xp2/GameCore/Player/TargetCitySpyYieldPercent.hpp"

namespace xp2::GameCore::Player {

// XP2 pending 0x2af5550
xp2::Type<"AutoVariableString"> TargetCitySpyYieldPercent::toString() const {
    /* XP2 assembly
    0x2af5550: push   r14
    0x2af5552: push   rbx
    0x2af5553: push   rax
    0x2af5554: mov    r14,rsi
    0x2af5557: mov    rbx,rdi
    0x2af555a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2af555f: mov    esi,0x100
    0x2af5564: mov    rdi,rbx
    0x2af5567: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2af556c: mov    edx,DWORD PTR [r14]
    0x2af556f: mov    ecx,DWORD PTR [r14+0x4]
    0x2af5573: lea    rsi,[rip+0x468d88]        # 2f5e302 <GameCore::INVALID_ID+0x31e>
    0x2af557a: xor    eax,eax
    0x2af557c: mov    rdi,rbx
    0x2af557f: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2af5584: mov    rax,rbx
    0x2af5587: add    rsp,0x8
    0x2af558b: pop    rbx
    0x2af558c: pop    r14
    0x2af558e: ret
    0x2af558f: mov    r14,rax
    0x2af5592: mov    rdi,rbx
    0x2af5595: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2af559a: mov    rdi,r14
    0x2af559d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2af5550);
}

} // namespace xp2::GameCore::Player
