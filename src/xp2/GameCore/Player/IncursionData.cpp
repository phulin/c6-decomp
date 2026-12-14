#include "xp2/GameCore/Player/IncursionData.hpp"

namespace xp2::GameCore::Player {

// XP2 pending 0x2ab8ba0
xp2::Type<"AutoVariableString"> IncursionData::toString() const {
    /* XP2 assembly
    0x2ab8ba0: push   r14
    0x2ab8ba2: push   rbx
    0x2ab8ba3: push   rax
    0x2ab8ba4: mov    r14,rsi
    0x2ab8ba7: mov    rbx,rdi
    0x2ab8baa: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2ab8baf: mov    edx,DWORD PTR [r14]
    0x2ab8bb2: lea    rsi,[rip+0x4a2674]        # 2f5b22d <typeinfo name for GameCore::Player::Diplomacy::ExpelFromTerritory(GameCore::PlayerTypes, GameCore::Player::Diplomacy::ExpelReason, GameCore::PlotCoord*)::$_1+0x179d>
    0x2ab8bb9: xor    eax,eax
    0x2ab8bbb: mov    rdi,rbx
    0x2ab8bbe: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2ab8bc3: mov    rax,rbx
    0x2ab8bc6: add    rsp,0x8
    0x2ab8bca: pop    rbx
    0x2ab8bcb: pop    r14
    0x2ab8bcd: ret
    0x2ab8bce: mov    r14,rax
    0x2ab8bd1: mov    rdi,rbx
    0x2ab8bd4: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2ab8bd9: mov    rdi,r14
    0x2ab8bdc: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2ab8ba0);
}

} // namespace xp2::GameCore::Player
