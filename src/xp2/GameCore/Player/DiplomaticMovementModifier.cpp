#include "xp2/GameCore/Player/DiplomaticMovementModifier.hpp"

namespace xp2::GameCore::Player {

// XP2 pending 0x2ab8e00
xp2::Type<"AutoVariableString"> DiplomaticMovementModifier::toString() const {
    /* XP2 assembly
    0x2ab8e00: push   r14
    0x2ab8e02: push   rbx
    0x2ab8e03: push   rax
    0x2ab8e04: mov    rbx,rsi
    0x2ab8e07: mov    r14,rdi
    0x2ab8e0a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2ab8e0f: mov    esi,0x100
    0x2ab8e14: mov    rdi,r14
    0x2ab8e17: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2ab8e1c: mov    edx,DWORD PTR [rbx]
    0x2ab8e1e: mov    ecx,DWORD PTR [rbx+0x4]
    0x2ab8e21: mov    r8d,DWORD PTR [rbx+0x8]
    0x2ab8e25: lea    rsi,[rip+0x4a25a9]        # 2f5b3d5 <typeinfo name for GameCore::Player::Diplomacy::ExpelFromTerritory(GameCore::PlayerTypes, GameCore::Player::Diplomacy::ExpelReason, GameCore::PlotCoord*)::$_1+0x1945>
    0x2ab8e2c: xor    eax,eax
    0x2ab8e2e: mov    rdi,r14
    0x2ab8e31: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2ab8e36: mov    rax,r14
    0x2ab8e39: add    rsp,0x8
    0x2ab8e3d: pop    rbx
    0x2ab8e3e: pop    r14
    0x2ab8e40: ret
    0x2ab8e41: mov    rbx,rax
    0x2ab8e44: mov    rdi,r14
    0x2ab8e47: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2ab8e4c: mov    rdi,rbx
    0x2ab8e4f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2ab8e00);
}

} // namespace xp2::GameCore::Player
