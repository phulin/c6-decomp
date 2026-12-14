#include "xp2/GameCore/Player/DiploVisibilityAddition.hpp"

namespace xp2::GameCore::Player {

// XP2 pending 0x2ab8c60
xp2::Type<"AutoVariableString"> DiploVisibilityAddition::toString() const {
    /* XP2 assembly
    0x2ab8c60: push   r14
    0x2ab8c62: push   rbx
    0x2ab8c63: push   rax
    0x2ab8c64: mov    rbx,rsi
    0x2ab8c67: mov    r14,rdi
    0x2ab8c6a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2ab8c6f: mov    esi,0x100
    0x2ab8c74: mov    rdi,r14
    0x2ab8c77: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2ab8c7c: mov    edx,DWORD PTR [rbx]
    0x2ab8c7e: mov    ecx,DWORD PTR [rbx+0x4]
    0x2ab8c81: mov    r8d,DWORD PTR [rbx+0x8]
    0x2ab8c85: lea    rsi,[rip+0x4a25d4]        # 2f5b260 <typeinfo name for GameCore::Player::Diplomacy::ExpelFromTerritory(GameCore::PlayerTypes, GameCore::Player::Diplomacy::ExpelReason, GameCore::PlotCoord*)::$_1+0x17d0>
    0x2ab8c8c: xor    eax,eax
    0x2ab8c8e: mov    rdi,r14
    0x2ab8c91: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2ab8c96: mov    rax,r14
    0x2ab8c99: add    rsp,0x8
    0x2ab8c9d: pop    rbx
    0x2ab8c9e: pop    r14
    0x2ab8ca0: ret
    0x2ab8ca1: mov    rbx,rax
    0x2ab8ca4: mov    rdi,r14
    0x2ab8ca7: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2ab8cac: mov    rdi,rbx
    0x2ab8caf: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2ab8c60);
}

} // namespace xp2::GameCore::Player
