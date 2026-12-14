#include "xp2/GameCore/Player/DiplomaticYieldModifier.hpp"

namespace xp2::GameCore::Player {

// XP2 pending 0x2ab8da0
xp2::Type<"AutoVariableString"> DiplomaticYieldModifier::toString() const {
    /* XP2 assembly
    0x2ab8da0: push   r14
    0x2ab8da2: push   rbx
    0x2ab8da3: push   rax
    0x2ab8da4: mov    rbx,rsi
    0x2ab8da7: mov    r14,rdi
    0x2ab8daa: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2ab8daf: mov    esi,0x100
    0x2ab8db4: mov    rdi,r14
    0x2ab8db7: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2ab8dbc: mov    edx,DWORD PTR [rbx]
    0x2ab8dbe: mov    ecx,DWORD PTR [rbx+0x4]
    0x2ab8dc1: mov    r8d,DWORD PTR [rbx+0x8]
    0x2ab8dc5: mov    r9d,DWORD PTR [rbx+0xc]
    0x2ab8dc9: movzx  eax,BYTE PTR [rbx+0x10]
    0x2ab8dcd: mov    DWORD PTR [rsp],eax
    0x2ab8dd0: lea    rsi,[rip+0x4a258f]        # 2f5b366 <typeinfo name for GameCore::Player::Diplomacy::ExpelFromTerritory(GameCore::PlayerTypes, GameCore::Player::Diplomacy::ExpelReason, GameCore::PlotCoord*)::$_1+0x18d6>
    0x2ab8dd7: xor    eax,eax
    0x2ab8dd9: mov    rdi,r14
    0x2ab8ddc: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2ab8de1: mov    rax,r14
    0x2ab8de4: add    rsp,0x8
    0x2ab8de8: pop    rbx
    0x2ab8de9: pop    r14
    0x2ab8deb: ret
    0x2ab8dec: mov    rbx,rax
    0x2ab8def: mov    rdi,r14
    0x2ab8df2: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2ab8df7: mov    rdi,rbx
    0x2ab8dfa: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2ab8da0);
}

} // namespace xp2::GameCore::Player
