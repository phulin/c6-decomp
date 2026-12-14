#include "xp2/GameCore/Player/DiplomaticCombatModifier.hpp"

namespace xp2::GameCore::Player {

// XP2 pending 0x2ab8e60
xp2::Type<"AutoVariableString"> DiplomaticCombatModifier::toString() const {
    /* XP2 assembly
    0x2ab8e60: push   r14
    0x2ab8e62: push   rbx
    0x2ab8e63: push   rax
    0x2ab8e64: mov    rbx,rsi
    0x2ab8e67: mov    r14,rdi
    0x2ab8e6a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2ab8e6f: mov    esi,0x100
    0x2ab8e74: mov    rdi,r14
    0x2ab8e77: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2ab8e7c: mov    edx,DWORD PTR [rbx]
    0x2ab8e7e: mov    ecx,DWORD PTR [rbx+0x4]
    0x2ab8e81: mov    r8d,DWORD PTR [rbx+0x8]
    0x2ab8e85: movzx  r9d,BYTE PTR [rbx+0xc]
    0x2ab8e8a: lea    rsi,[rip+0x4a2576]        # 2f5b407 <typeinfo name for GameCore::Player::Diplomacy::ExpelFromTerritory(GameCore::PlayerTypes, GameCore::Player::Diplomacy::ExpelReason, GameCore::PlotCoord*)::$_1+0x1977>
    0x2ab8e91: xor    eax,eax
    0x2ab8e93: mov    rdi,r14
    0x2ab8e96: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2ab8e9b: mov    rax,r14
    0x2ab8e9e: add    rsp,0x8
    0x2ab8ea2: pop    rbx
    0x2ab8ea3: pop    r14
    0x2ab8ea5: ret
    0x2ab8ea6: mov    rbx,rax
    0x2ab8ea9: mov    rdi,r14
    0x2ab8eac: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2ab8eb1: mov    rdi,rbx
    0x2ab8eb4: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2ab8e60);
}

} // namespace xp2::GameCore::Player
