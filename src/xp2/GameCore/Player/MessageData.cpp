#include "xp2/GameCore/Player/MessageData.hpp"

namespace xp2::GameCore::Player {

// XP2 pending 0x2ab8bf0
xp2::Type<"AutoVariableString"> MessageData::toString() const {
    /* XP2 assembly
    0x2ab8bf0: push   r14
    0x2ab8bf2: push   rbx
    0x2ab8bf3: push   rax
    0x2ab8bf4: mov    rbx,rsi
    0x2ab8bf7: mov    r14,rdi
    0x2ab8bfa: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2ab8bff: cmp    BYTE PTR [rbx],0x0
    0x2ab8c02: lea    rax,[rip+0x3e04e7]        # 2e990f0 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x39c0>
    0x2ab8c09: lea    r8,[rip+0x3e432a]        # 2e9cf3a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x780a>
    0x2ab8c10: mov    rdx,r8
    0x2ab8c13: cmove  rdx,rax
    0x2ab8c17: cmp    BYTE PTR [rbx+0xc],0x0
    0x2ab8c1b: cmove  r8,rax
    0x2ab8c1f: mov    ecx,DWORD PTR [rbx+0x4]
    0x2ab8c22: mov    r9d,DWORD PTR [rbx+0x8]
    0x2ab8c26: lea    rsi,[rip+0x4a260e]        # 2f5b23b <typeinfo name for GameCore::Player::Diplomacy::ExpelFromTerritory(GameCore::PlayerTypes, GameCore::Player::Diplomacy::ExpelReason, GameCore::PlotCoord*)::$_1+0x17ab>
    0x2ab8c2d: xor    eax,eax
    0x2ab8c2f: mov    rdi,r14
    0x2ab8c32: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2ab8c37: mov    rax,r14
    0x2ab8c3a: add    rsp,0x8
    0x2ab8c3e: pop    rbx
    0x2ab8c3f: pop    r14
    0x2ab8c41: ret
    0x2ab8c42: mov    rbx,rax
    0x2ab8c45: mov    rdi,r14
    0x2ab8c48: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2ab8c4d: mov    rdi,rbx
    0x2ab8c50: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2ab8bf0);
}

// XP2 pending 0x2abc6d0
MessageData::MessageData() {
    /* XP2 assembly
    0x2abc6d0: mov    BYTE PTR [rdi],0x1
    0x2abc6d3: mov    eax,0xffffffff
    0x2abc6d8: mov    QWORD PTR [rdi+0x4],rax
    0x2abc6dc: mov    BYTE PTR [rdi+0xc],0x0
    0x2abc6e0: ret
    */
    xp2::unimplemented(0x2abc6d0);
}

} // namespace xp2::GameCore::Player
