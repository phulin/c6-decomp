#include "xp2/GameCore/City/GovernorIdentityPressure.hpp"

namespace xp2::GameCore::City {

// XP2 pending 0x2879450
GovernorIdentityPressure::GovernorIdentityPressure() {
    /* XP2 assembly
    0x2879450: push   rbx
    0x2879451: mov    rbx,rdi
    0x2879454: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x2879459: add    rbx,0xc
    0x287945d: mov    rdi,rbx
    0x2879460: pop    rbx
    0x2879461: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    xp2::unimplemented(0x2879450);
}

// XP2 pending 0x28794e0
GovernorIdentityPressure::GovernorIdentityPressure(const GameCore::City::GovernorIdentityPressure &) {
    /* XP2 assembly
    0x28794e0: push   r14
    0x28794e2: push   rbx
    0x28794e3: push   rax
    0x28794e4: mov    r14,rsi
    0x28794e7: mov    rbx,rdi
    0x28794ea: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x28794ef: mov    eax,DWORD PTR [r14+0x8]
    0x28794f3: mov    DWORD PTR [rbx+0x8],eax
    0x28794f6: add    rbx,0xc
    0x28794fa: add    r14,0xc
    0x28794fe: mov    rdi,rbx
    0x2879501: mov    rsi,r14
    0x2879504: add    rsp,0x8
    0x2879508: pop    rbx
    0x2879509: pop    r14
    0x287950b: jmp    1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    */
    xp2::unimplemented(0x28794e0);
}

// XP2 pending 0x2879620
GovernorIdentityPressure::GovernorIdentityPressure(GameCore::City::GovernorIdentityPressure &&) {
    /* XP2 assembly
    0x2879620: push   r14
    0x2879622: push   rbx
    0x2879623: push   rax
    0x2879624: mov    r14,rsi
    0x2879627: mov    rbx,rdi
    0x287962a: call   1edb740 <GameCore::Player::CityID::CityID(GameCore::Player::CityID&&)@plt>
    0x287962f: mov    eax,DWORD PTR [r14+0x8]
    0x2879633: mov    DWORD PTR [rbx+0x8],eax
    0x2879636: add    rbx,0xc
    0x287963a: add    r14,0xc
    0x287963e: mov    rdi,rbx
    0x2879641: mov    rsi,r14
    0x2879644: add    rsp,0x8
    0x2879648: pop    rbx
    0x2879649: pop    r14
    0x287964b: jmp    1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    */
    xp2::unimplemented(0x2879620);
}

// XP2 pending 0x2879660
GameCore::City::GovernorIdentityPressure & GovernorIdentityPressure::operator=(const GameCore::City::GovernorIdentityPressure &) {
    /* XP2 assembly
    0x2879660: push   r14
    0x2879662: push   rbx
    0x2879663: push   rax
    0x2879664: mov    rbx,rsi
    0x2879667: mov    r14,rdi
    0x287966a: call   1f62e60 <GameCore::Player::CityID::operator=(GameCore::Player::CityID const&)@plt>
    0x287966f: mov    eax,DWORD PTR [rbx+0x8]
    0x2879672: mov    DWORD PTR [r14+0x8],eax
    0x2879676: lea    rdi,[r14+0xc]
    0x287967a: add    rbx,0xc
    0x287967e: mov    rsi,rbx
    0x2879681: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2879686: mov    rax,r14
    0x2879689: add    rsp,0x8
    0x287968d: pop    rbx
    0x287968e: pop    r14
    0x2879690: ret
    */
    xp2::unimplemented(0x2879660);
}

// XP2 pending 0x28797e0
GameCore::City::GovernorIdentityPressure & GovernorIdentityPressure::operator=(GameCore::City::GovernorIdentityPressure &&) {
    /* XP2 assembly
    0x28797e0: push   r14
    0x28797e2: push   rbx
    0x28797e3: push   rax
    0x28797e4: mov    rbx,rsi
    0x28797e7: mov    r14,rdi
    0x28797ea: call   1fb0d70 <GameCore::Player::CityID::operator=(GameCore::Player::CityID&&)@plt>
    0x28797ef: mov    eax,DWORD PTR [rbx+0x8]
    0x28797f2: mov    DWORD PTR [r14+0x8],eax
    0x28797f6: lea    rdi,[r14+0xc]
    0x28797fa: add    rbx,0xc
    0x28797fe: mov    rsi,rbx
    0x2879801: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2879806: mov    rax,r14
    0x2879809: add    rsp,0x8
    0x287980d: pop    rbx
    0x287980e: pop    r14
    0x2879810: ret
    */
    xp2::unimplemented(0x28797e0);
}

} // namespace xp2::GameCore::City
