#include "xp2/GameCore/Player/PromiseData.hpp"

namespace xp2::GameCore::Player {

// XP2 pending 0x2ab8b40
xp2::Type<"AutoVariableString"> PromiseData::toString() const {
    /* XP2 assembly
    0x2ab8b40: push   r14
    0x2ab8b42: push   rbx
    0x2ab8b43: push   rax
    0x2ab8b44: mov    rbx,rsi
    0x2ab8b47: mov    r14,rdi
    0x2ab8b4a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2ab8b4f: movzx  ecx,BYTE PTR [rbx+0x4]
    0x2ab8b53: movzx  r8d,BYTE PTR [rbx+0x5]
    0x2ab8b58: movzx  r9d,BYTE PTR [rbx+0x6]
    0x2ab8b5d: movzx  r10d,BYTE PTR [rbx+0x7]
    0x2ab8b62: mov    edx,DWORD PTR [rbx]
    0x2ab8b64: mov    ebx,DWORD PTR [rbx+0x8]
    0x2ab8b67: lea    rsi,[rip+0x4a262e]        # 2f5b19c <typeinfo name for GameCore::Player::Diplomacy::ExpelFromTerritory(GameCore::PlayerTypes, GameCore::Player::Diplomacy::ExpelReason, GameCore::PlotCoord*)::$_1+0x170c>
    0x2ab8b6e: mov    eax,0x0
    0x2ab8b73: mov    rdi,r14
    0x2ab8b76: push   rbx
    0x2ab8b77: push   r10
    0x2ab8b79: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2ab8b7e: add    rsp,0x10
    0x2ab8b82: mov    rax,r14
    0x2ab8b85: add    rsp,0x8
    0x2ab8b89: pop    rbx
    0x2ab8b8a: pop    r14
    0x2ab8b8c: ret
    0x2ab8b8d: mov    rbx,rax
    0x2ab8b90: mov    rdi,r14
    0x2ab8b93: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2ab8b98: mov    rdi,rbx
    0x2ab8b9b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2ab8b40);
}

} // namespace xp2::GameCore::Player
