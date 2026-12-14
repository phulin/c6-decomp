#include "xp2/GameCore/CityCulturalIdentity/Reflection/GreatWorkIdentityPressure.hpp"

namespace xp2::GameCore::CityCulturalIdentity::Reflection {

// XP2 pending 0x2713220
GreatWorkIdentityPressure::GreatWorkIdentityPressure() {
    /* XP2 assembly
    0x2713220: push   rbx
    0x2713221: mov    rbx,rdi
    0x2713224: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x2713229: add    rbx,0xc
    0x271322d: mov    rdi,rbx
    0x2713230: pop    rbx
    0x2713231: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    xp2::unimplemented(0x2713220);
}

// XP2 pending 0x2714440
GameCore::CityCulturalIdentity::Reflection::GreatWorkIdentityPressure & GreatWorkIdentityPressure::operator=(const GameCore::CityCulturalIdentity::Reflection::GreatWorkIdentityPressure &) {
    /* XP2 assembly
    0x2714440: push   r14
    0x2714442: push   rbx
    0x2714443: push   rax
    0x2714444: mov    rbx,rsi
    0x2714447: mov    r14,rdi
    0x271444a: call   1f62e60 <GameCore::Player::CityID::operator=(GameCore::Player::CityID const&)@plt>
    0x271444f: mov    eax,DWORD PTR [rbx+0x8]
    0x2714452: mov    DWORD PTR [r14+0x8],eax
    0x2714456: lea    rdi,[r14+0xc]
    0x271445a: add    rbx,0xc
    0x271445e: mov    rsi,rbx
    0x2714461: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2714466: mov    rax,r14
    0x2714469: add    rsp,0x8
    0x271446d: pop    rbx
    0x271446e: pop    r14
    0x2714470: ret
    */
    xp2::unimplemented(0x2714440);
}

// XP2 pending 0x2714570
GreatWorkIdentityPressure::GreatWorkIdentityPressure(const GameCore::CityCulturalIdentity::Reflection::GreatWorkIdentityPressure &) {
    /* XP2 assembly
    0x2714570: push   r14
    0x2714572: push   rbx
    0x2714573: push   rax
    0x2714574: mov    r14,rsi
    0x2714577: mov    rbx,rdi
    0x271457a: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x271457f: mov    eax,DWORD PTR [r14+0x8]
    0x2714583: mov    DWORD PTR [rbx+0x8],eax
    0x2714586: add    rbx,0xc
    0x271458a: add    r14,0xc
    0x271458e: mov    rdi,rbx
    0x2714591: mov    rsi,r14
    0x2714594: add    rsp,0x8
    0x2714598: pop    rbx
    0x2714599: pop    r14
    0x271459b: jmp    1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    */
    xp2::unimplemented(0x2714570);
}

// XP2 pending 0x27151b0
GreatWorkIdentityPressure::GreatWorkIdentityPressure(GameCore::CityCulturalIdentity::Reflection::GreatWorkIdentityPressure &&) {
    /* XP2 assembly
    0x27151b0: push   r14
    0x27151b2: push   rbx
    0x27151b3: push   rax
    0x27151b4: mov    r14,rsi
    0x27151b7: mov    rbx,rdi
    0x27151ba: call   1edb740 <GameCore::Player::CityID::CityID(GameCore::Player::CityID&&)@plt>
    0x27151bf: mov    eax,DWORD PTR [r14+0x8]
    0x27151c3: mov    DWORD PTR [rbx+0x8],eax
    0x27151c6: add    rbx,0xc
    0x27151ca: add    r14,0xc
    0x27151ce: mov    rdi,rbx
    0x27151d1: mov    rsi,r14
    0x27151d4: add    rsp,0x8
    0x27151d8: pop    rbx
    0x27151d9: pop    r14
    0x27151db: jmp    1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    */
    xp2::unimplemented(0x27151b0);
}

// XP2 pending 0x27152e0
GameCore::CityCulturalIdentity::Reflection::GreatWorkIdentityPressure & GreatWorkIdentityPressure::operator=(GameCore::CityCulturalIdentity::Reflection::GreatWorkIdentityPressure &&) {
    /* XP2 assembly
    0x27152e0: push   r14
    0x27152e2: push   rbx
    0x27152e3: push   rax
    0x27152e4: mov    rbx,rsi
    0x27152e7: mov    r14,rdi
    0x27152ea: call   1fb0d70 <GameCore::Player::CityID::operator=(GameCore::Player::CityID&&)@plt>
    0x27152ef: mov    eax,DWORD PTR [rbx+0x8]
    0x27152f2: mov    DWORD PTR [r14+0x8],eax
    0x27152f6: lea    rdi,[r14+0xc]
    0x27152fa: add    rbx,0xc
    0x27152fe: mov    rsi,rbx
    0x2715301: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2715306: mov    rax,r14
    0x2715309: add    rsp,0x8
    0x271530d: pop    rbx
    0x271530e: pop    r14
    0x2715310: ret
    */
    xp2::unimplemented(0x27152e0);
}

} // namespace xp2::GameCore::CityCulturalIdentity::Reflection
