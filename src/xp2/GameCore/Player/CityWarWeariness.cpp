#include "xp2/GameCore/Player/CityWarWeariness.hpp"

namespace xp2::GameCore::Player {

// XP2 pending 0x2ab8cc0
xp2::Type<"AutoVariableString"> CityWarWeariness::toString() const {
    /* XP2 assembly
    0x2ab8cc0: push   r14
    0x2ab8cc2: push   rbx
    0x2ab8cc3: push   rax
    0x2ab8cc4: mov    rbx,rsi
    0x2ab8cc7: mov    r14,rdi
    0x2ab8cca: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2ab8ccf: mov    edx,DWORD PTR [rbx]
    0x2ab8cd1: mov    ecx,DWORD PTR [rbx+0x4]
    0x2ab8cd4: lea    rsi,[rip+0x4a25b2]        # 2f5b28d <typeinfo name for GameCore::Player::Diplomacy::ExpelFromTerritory(GameCore::PlayerTypes, GameCore::Player::Diplomacy::ExpelReason, GameCore::PlotCoord*)::$_1+0x17fd>
    0x2ab8cdb: xor    eax,eax
    0x2ab8cdd: mov    rdi,r14
    0x2ab8ce0: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2ab8ce5: mov    rax,r14
    0x2ab8ce8: add    rsp,0x8
    0x2ab8cec: pop    rbx
    0x2ab8ced: pop    r14
    0x2ab8cef: ret
    0x2ab8cf0: mov    rbx,rax
    0x2ab8cf3: mov    rdi,r14
    0x2ab8cf6: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2ab8cfb: mov    rdi,rbx
    0x2ab8cfe: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2ab8cc0);
}

} // namespace xp2::GameCore::Player
