#include "xp2/GameCore/Game/Fallout/Instance.hpp"

namespace xp2::GameCore::Game::Fallout {

// XP2 pending 0x29aacc0
xp2::Type<"AutoVariableString"> Instance::toString() const {
    /* XP2 assembly
    0x29aacc0: push   r14
    0x29aacc2: push   rbx
    0x29aacc3: push   rax
    0x29aacc4: mov    r14,rsi
    0x29aacc7: mov    rbx,rdi
    0x29aacca: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x29aaccf: mov    esi,0x20
    0x29aacd4: mov    rdi,rbx
    0x29aacd7: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x29aacdc: mov    edx,DWORD PTR [r14]
    0x29aacdf: movzx  ecx,BYTE PTR [r14+0x4]
    0x29aace4: lea    rsi,[rip+0x5901b7]        # 2f3aea2 <typeinfo name for GameCore::Game::Fallout::Manager::TriggerNuclearAccident(GameCore::Game::PossibleEvent&, GameCore::Game::HistoricalEvent&)::$_0+0x272>
    0x29aaceb: xor    eax,eax
    0x29aaced: mov    rdi,rbx
    0x29aacf0: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x29aacf5: mov    rax,rbx
    0x29aacf8: add    rsp,0x8
    0x29aacfc: pop    rbx
    0x29aacfd: pop    r14
    0x29aacff: ret
    0x29aad00: mov    r14,rax
    0x29aad03: mov    rdi,rbx
    0x29aad06: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x29aad0b: mov    rdi,r14
    0x29aad0e: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x29aacc0);
}

} // namespace xp2::GameCore::Game::Fallout
