#include "xp2/GameCore/Player/DiploActionPrereqOverride.hpp"

namespace xp2::GameCore::Player {

// XP2 pending 0x2ab8ec0
xp2::Type<"AutoVariableString"> DiploActionPrereqOverride::toString() const {
    /* XP2 assembly
    0x2ab8ec0: push   r14
    0x2ab8ec2: push   rbx
    0x2ab8ec3: push   rax
    0x2ab8ec4: mov    rbx,rsi
    0x2ab8ec7: mov    r14,rdi
    0x2ab8eca: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2ab8ecf: mov    esi,0x100
    0x2ab8ed4: mov    rdi,r14
    0x2ab8ed7: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2ab8edc: mov    edx,DWORD PTR [rbx]
    0x2ab8ede: mov    ecx,DWORD PTR [rbx+0x4]
    0x2ab8ee1: mov    r8d,DWORD PTR [rbx+0x8]
    0x2ab8ee5: lea    rsi,[rip+0x4a2562]        # 2f5b44e <typeinfo name for GameCore::Player::Diplomacy::ExpelFromTerritory(GameCore::PlayerTypes, GameCore::Player::Diplomacy::ExpelReason, GameCore::PlotCoord*)::$_1+0x19be>
    0x2ab8eec: xor    eax,eax
    0x2ab8eee: mov    rdi,r14
    0x2ab8ef1: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2ab8ef6: mov    rax,r14
    0x2ab8ef9: add    rsp,0x8
    0x2ab8efd: pop    rbx
    0x2ab8efe: pop    r14
    0x2ab8f00: ret
    0x2ab8f01: mov    rbx,rax
    0x2ab8f04: mov    rdi,r14
    0x2ab8f07: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2ab8f0c: mov    rdi,rbx
    0x2ab8f0f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2ab8ec0);
}

} // namespace xp2::GameCore::Player
