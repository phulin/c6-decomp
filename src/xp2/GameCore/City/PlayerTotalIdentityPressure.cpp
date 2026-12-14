#include "xp2/GameCore/City/PlayerTotalIdentityPressure.hpp"

namespace xp2::GameCore::City {

// XP2 pending 0x28792a0
PlayerTotalIdentityPressure::PlayerTotalIdentityPressure() {
    /* XP2 assembly
    0x28792a0: add    rdi,0x4
    0x28792a4: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    xp2::unimplemented(0x28792a0);
}

// XP2 pending 0x287f550
PlayerTotalIdentityPressure::PlayerTotalIdentityPressure(GameCore::City::PlayerTotalIdentityPressure &&) {
    /* XP2 assembly
    0x287f550: mov    eax,DWORD PTR [rsi]
    0x287f552: mov    DWORD PTR [rdi],eax
    0x287f554: add    rdi,0x4
    0x287f558: add    rsi,0x4
    0x287f55c: jmp    1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    */
    xp2::unimplemented(0x287f550);
}

// XP2 pending 0x287f580
PlayerTotalIdentityPressure::PlayerTotalIdentityPressure(const GameCore::City::PlayerTotalIdentityPressure &) {
    /* XP2 assembly
    0x287f580: mov    eax,DWORD PTR [rsi]
    0x287f582: mov    DWORD PTR [rdi],eax
    0x287f584: add    rdi,0x4
    0x287f588: add    rsi,0x4
    0x287f58c: jmp    1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    */
    xp2::unimplemented(0x287f580);
}

// XP2 pending 0x287f6c0
GameCore::City::PlayerTotalIdentityPressure & PlayerTotalIdentityPressure::operator=(const GameCore::City::PlayerTotalIdentityPressure &) {
    /* XP2 assembly
    0x287f6c0: push   rbx
    0x287f6c1: mov    rbx,rdi
    0x287f6c4: mov    eax,DWORD PTR [rsi]
    0x287f6c6: mov    DWORD PTR [rbx],eax
    0x287f6c8: lea    rdi,[rbx+0x4]
    0x287f6cc: add    rsi,0x4
    0x287f6d0: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x287f6d5: mov    rax,rbx
    0x287f6d8: pop    rbx
    0x287f6d9: ret
    */
    xp2::unimplemented(0x287f6c0);
}

// XP2 pending 0x287f760
GameCore::City::PlayerTotalIdentityPressure & PlayerTotalIdentityPressure::operator=(GameCore::City::PlayerTotalIdentityPressure &&) {
    /* XP2 assembly
    0x287f760: push   rbx
    0x287f761: mov    rbx,rdi
    0x287f764: mov    eax,DWORD PTR [rsi]
    0x287f766: mov    DWORD PTR [rbx],eax
    0x287f768: lea    rdi,[rbx+0x4]
    0x287f76c: add    rsi,0x4
    0x287f770: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x287f775: mov    rax,rbx
    0x287f778: pop    rbx
    0x287f779: ret
    */
    xp2::unimplemented(0x287f760);
}

} // namespace xp2::GameCore::City
