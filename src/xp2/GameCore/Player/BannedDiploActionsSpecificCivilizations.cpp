#include "xp2/GameCore/Player/BannedDiploActionsSpecificCivilizations.hpp"

namespace xp2::GameCore::Player {

// XP2 pending 0x2ab8f20
xp2::Type<"AutoVariableString"> BannedDiploActionsSpecificCivilizations::toString() const {
    /* XP2 assembly
    0x2ab8f20: push   r14
    0x2ab8f22: push   rbx
    0x2ab8f23: push   rax
    0x2ab8f24: mov    r14,rsi
    0x2ab8f27: mov    rbx,rdi
    0x2ab8f2a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2ab8f2f: mov    esi,0x100
    0x2ab8f34: mov    rdi,rbx
    0x2ab8f37: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2ab8f3c: mov    edx,DWORD PTR [r14]
    0x2ab8f3f: mov    ecx,DWORD PTR [r14+0x4]
    0x2ab8f43: lea    rsi,[rip+0x4a2533]        # 2f5b47d <typeinfo name for GameCore::Player::Diplomacy::ExpelFromTerritory(GameCore::PlayerTypes, GameCore::Player::Diplomacy::ExpelReason, GameCore::PlotCoord*)::$_1+0x19ed>
    0x2ab8f4a: xor    eax,eax
    0x2ab8f4c: mov    rdi,rbx
    0x2ab8f4f: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2ab8f54: mov    rax,rbx
    0x2ab8f57: add    rsp,0x8
    0x2ab8f5b: pop    rbx
    0x2ab8f5c: pop    r14
    0x2ab8f5e: ret
    0x2ab8f5f: mov    r14,rax
    0x2ab8f62: mov    rdi,rbx
    0x2ab8f65: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2ab8f6a: mov    rdi,r14
    0x2ab8f6d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2ab8f20);
}

} // namespace xp2::GameCore::Player
