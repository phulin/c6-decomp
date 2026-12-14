#include "xp2/GameCore/Game/Economic/ResourceMonopolySummary.hpp"

namespace xp2::GameCore::Game::Economic {

// XP2 pending 0x264d060
xp2::Type<"AutoVariableString"> ResourceMonopolySummary::toString() const {
    /* XP2 assembly
    0x264d060: push   r14
    0x264d062: push   rbx
    0x264d063: push   rax
    0x264d064: mov    r14,rsi
    0x264d067: mov    rbx,rdi
    0x264d06a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x264d06f: mov    esi,0x100
    0x264d074: mov    rdi,rbx
    0x264d077: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x264d07c: mov    edx,DWORD PTR [r14]
    0x264d07f: mov    ecx,DWORD PTR [r14+0x4]
    0x264d083: lea    rsi,[rip+0x8a3099]        # 2ef0123 <typeinfo name for GameCore::Game::Economic::Manager+0x603>
    0x264d08a: xor    eax,eax
    0x264d08c: mov    rdi,rbx
    0x264d08f: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x264d094: mov    rax,rbx
    0x264d097: add    rsp,0x8
    0x264d09b: pop    rbx
    0x264d09c: pop    r14
    0x264d09e: ret
    0x264d09f: mov    r14,rax
    0x264d0a2: mov    rdi,rbx
    0x264d0a5: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x264d0aa: mov    rdi,r14
    0x264d0ad: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x264d060);
}

} // namespace xp2::GameCore::Game::Economic
