#include "xp2/GameCore/Game/Economic/PlayerIndustry.hpp"

namespace xp2::GameCore::Game::Economic {

// XP2 pending 0x264d0c0
xp2::Type<"AutoVariableString"> PlayerIndustry::toString() const {
    /* XP2 assembly
    0x264d0c0: push   r14
    0x264d0c2: push   rbx
    0x264d0c3: push   rax
    0x264d0c4: mov    r14,rsi
    0x264d0c7: mov    rbx,rdi
    0x264d0ca: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x264d0cf: lea    rsi,[rip+0x8a3070]        # 2ef0146 <typeinfo name for GameCore::Game::Economic::Manager+0x626>
    0x264d0d6: mov    rdi,rbx
    0x264d0d9: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x264d0de: mov    rdi,rbx
    0x264d0e1: mov    rsi,r14
    0x264d0e4: call   1ee4e20 <operator<<(AutoVariableString&, GameCore::PlayerTypes const&)@plt>
    0x264d0e9: lea    rsi,[rip+0x8a3062]        # 2ef0152 <typeinfo name for GameCore::Game::Economic::Manager+0x632>
    0x264d0f0: mov    rdi,rbx
    0x264d0f3: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x264d0f8: lea    rsi,[r14+0x4]
    0x264d0fc: mov    rdi,rbx
    0x264d0ff: call   1f2ef60 <operator<<(AutoVariableString&, GameCore::ResourceTypes const&)@plt>
    0x264d104: lea    rsi,[rip+0x8a3055]        # 2ef0160 <typeinfo name for GameCore::Game::Economic::Manager+0x640>
    0x264d10b: mov    rdi,rbx
    0x264d10e: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x264d113: add    r14,0x8
    0x264d117: mov    rdi,rbx
    0x264d11a: mov    rsi,r14
    0x264d11d: call   1f8c1b0 <operator<<(AutoVariableString&, bool const&)@plt>
    0x264d122: mov    rax,rbx
    0x264d125: add    rsp,0x8
    0x264d129: pop    rbx
    0x264d12a: pop    r14
    0x264d12c: ret
    0x264d12d: mov    r14,rax
    0x264d130: mov    rdi,rbx
    0x264d133: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x264d138: mov    rdi,r14
    0x264d13b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x264d0c0);
}

} // namespace xp2::GameCore::Game::Economic
