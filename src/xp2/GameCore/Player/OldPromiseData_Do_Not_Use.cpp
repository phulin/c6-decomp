#include "xp2/GameCore/Player/OldPromiseData_Do_Not_Use.hpp"

namespace xp2::GameCore::Player {

// XP2 pending 0x2ab8af0
xp2::Type<"AutoVariableString"> OldPromiseData_Do_Not_Use::toString() const {
    /* XP2 assembly
    0x2ab8af0: push   r14
    0x2ab8af2: push   rbx
    0x2ab8af3: push   rax
    0x2ab8af4: mov    rbx,rsi
    0x2ab8af7: mov    r14,rdi
    0x2ab8afa: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2ab8aff: mov    edx,DWORD PTR [rbx]
    0x2ab8b01: movzx  ecx,BYTE PTR [rbx+0x4]
    0x2ab8b05: movzx  r8d,BYTE PTR [rbx+0x5]
    0x2ab8b0a: lea    rsi,[rip+0x4a2641]        # 2f5b152 <typeinfo name for GameCore::Player::Diplomacy::ExpelFromTerritory(GameCore::PlayerTypes, GameCore::Player::Diplomacy::ExpelReason, GameCore::PlotCoord*)::$_1+0x16c2>
    0x2ab8b11: xor    eax,eax
    0x2ab8b13: mov    rdi,r14
    0x2ab8b16: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2ab8b1b: mov    rax,r14
    0x2ab8b1e: add    rsp,0x8
    0x2ab8b22: pop    rbx
    0x2ab8b23: pop    r14
    0x2ab8b25: ret
    0x2ab8b26: mov    rbx,rax
    0x2ab8b29: mov    rdi,r14
    0x2ab8b2c: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2ab8b31: mov    rdi,rbx
    0x2ab8b34: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2ab8af0);
}

// XP2 pending 0x2abf040
OldPromiseData_Do_Not_Use::OldPromiseData_Do_Not_Use() {
    /* XP2 assembly
    0x2abf040: mov    DWORD PTR [rdi],0x0
    0x2abf046: mov    WORD PTR [rdi+0x4],0x0
    0x2abf04c: ret
    */
    xp2::unimplemented(0x2abf040);
}

} // namespace xp2::GameCore::Player
