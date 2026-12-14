#include "xp2/GameCore/CityCulturalIdentity/Reflection/GovernorIdentityPressure.hpp"

namespace xp2::GameCore::CityCulturalIdentity::Reflection {

// XP2 pending 0x2713180
GovernorIdentityPressure::GovernorIdentityPressure() {
    /* XP2 assembly
    0x2713180: push   rbx
    0x2713181: mov    rbx,rdi
    0x2713184: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x2713189: add    rbx,0xc
    0x271318d: mov    rdi,rbx
    0x2713190: pop    rbx
    0x2713191: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    xp2::unimplemented(0x2713180);
}

// XP2 pending 0x2714150
GameCore::CityCulturalIdentity::Reflection::GovernorIdentityPressure & GovernorIdentityPressure::operator=(const GameCore::CityCulturalIdentity::Reflection::GovernorIdentityPressure &) {
    /* XP2 assembly
    0x2714150: push   r14
    0x2714152: push   rbx
    0x2714153: push   rax
    0x2714154: mov    rbx,rsi
    0x2714157: mov    r14,rdi
    0x271415a: call   1f62e60 <GameCore::Player::CityID::operator=(GameCore::Player::CityID const&)@plt>
    0x271415f: mov    eax,DWORD PTR [rbx+0x8]
    0x2714162: mov    DWORD PTR [r14+0x8],eax
    0x2714166: lea    rdi,[r14+0xc]
    0x271416a: add    rbx,0xc
    0x271416e: mov    rsi,rbx
    0x2714171: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2714176: mov    rax,r14
    0x2714179: add    rsp,0x8
    0x271417d: pop    rbx
    0x271417e: pop    r14
    0x2714180: ret
    */
    xp2::unimplemented(0x2714150);
}

// XP2 pending 0x2714280
GovernorIdentityPressure::GovernorIdentityPressure(const GameCore::CityCulturalIdentity::Reflection::GovernorIdentityPressure &) {
    /* XP2 assembly
    0x2714280: push   r14
    0x2714282: push   rbx
    0x2714283: push   rax
    0x2714284: mov    r14,rsi
    0x2714287: mov    rbx,rdi
    0x271428a: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x271428f: mov    eax,DWORD PTR [r14+0x8]
    0x2714293: mov    DWORD PTR [rbx+0x8],eax
    0x2714296: add    rbx,0xc
    0x271429a: add    r14,0xc
    0x271429e: mov    rdi,rbx
    0x27142a1: mov    rsi,r14
    0x27142a4: add    rsp,0x8
    0x27142a8: pop    rbx
    0x27142a9: pop    r14
    0x27142ab: jmp    1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    */
    xp2::unimplemented(0x2714280);
}

// XP2 pending 0x2714e30
GovernorIdentityPressure::GovernorIdentityPressure(GameCore::CityCulturalIdentity::Reflection::GovernorIdentityPressure &&) {
    /* XP2 assembly
    0x2714e30: push   r14
    0x2714e32: push   rbx
    0x2714e33: push   rax
    0x2714e34: mov    r14,rsi
    0x2714e37: mov    rbx,rdi
    0x2714e3a: call   1edb740 <GameCore::Player::CityID::CityID(GameCore::Player::CityID&&)@plt>
    0x2714e3f: mov    eax,DWORD PTR [r14+0x8]
    0x2714e43: mov    DWORD PTR [rbx+0x8],eax
    0x2714e46: add    rbx,0xc
    0x2714e4a: add    r14,0xc
    0x2714e4e: mov    rdi,rbx
    0x2714e51: mov    rsi,r14
    0x2714e54: add    rsp,0x8
    0x2714e58: pop    rbx
    0x2714e59: pop    r14
    0x2714e5b: jmp    1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    */
    xp2::unimplemented(0x2714e30);
}

// XP2 pending 0x2714f60
GameCore::CityCulturalIdentity::Reflection::GovernorIdentityPressure & GovernorIdentityPressure::operator=(GameCore::CityCulturalIdentity::Reflection::GovernorIdentityPressure &&) {
    /* XP2 assembly
    0x2714f60: push   r14
    0x2714f62: push   rbx
    0x2714f63: push   rax
    0x2714f64: mov    rbx,rsi
    0x2714f67: mov    r14,rdi
    0x2714f6a: call   1fb0d70 <GameCore::Player::CityID::operator=(GameCore::Player::CityID&&)@plt>
    0x2714f6f: mov    eax,DWORD PTR [rbx+0x8]
    0x2714f72: mov    DWORD PTR [r14+0x8],eax
    0x2714f76: lea    rdi,[r14+0xc]
    0x2714f7a: add    rbx,0xc
    0x2714f7e: mov    rsi,rbx
    0x2714f81: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2714f86: mov    rax,r14
    0x2714f89: add    rsp,0x8
    0x2714f8d: pop    rbx
    0x2714f8e: pop    r14
    0x2714f90: ret
    */
    xp2::unimplemented(0x2714f60);
}

} // namespace xp2::GameCore::CityCulturalIdentity::Reflection
