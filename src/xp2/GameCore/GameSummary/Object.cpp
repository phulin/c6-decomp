#include "xp2/GameCore/GameSummary/Object.hpp"

namespace xp2::GameCore::GameSummary {

// XP2 pending 0x2a280d0
Object::Object(const GameCore::GameSummary::Object &) {
    /* XP2 assembly
    0x2a280d0: movups xmm0,XMMWORD PTR [rsi]
    0x2a280d3: movups xmm1,XMMWORD PTR [rsi+0x10]
    0x2a280d7: movups xmm2,XMMWORD PTR [rsi+0x20]
    0x2a280db: movups XMMWORD PTR [rdi+0x20],xmm2
    0x2a280df: movups XMMWORD PTR [rdi+0x10],xmm1
    0x2a280e3: movups XMMWORD PTR [rdi],xmm0
    0x2a280e6: add    rdi,0x30
    0x2a280ea: add    rsi,0x30
    0x2a280ee: jmp    1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    */
    xp2::unimplemented(0x2a280d0);
}

// XP2 pending 0x2d37280
Object::Object() {
    /* XP2 assembly
    0x2d37280: push   rbx
    0x2d37281: mov    rbx,rdi
    0x2d37284: lea    rdi,[rbx+0x8]
    0x2d37288: call   1f9c5c0 <GameCore::GameSummary::InternedString::InternedString()@plt>
    0x2d3728d: lea    rdi,[rbx+0x10]
    0x2d37291: call   1f9c5c0 <GameCore::GameSummary::InternedString::InternedString()@plt>
    0x2d37296: lea    rdi,[rbx+0x20]
    0x2d3729a: call   1f9c5c0 <GameCore::GameSummary::InternedString::InternedString()@plt>
    0x2d3729f: lea    rdi,[rbx+0x28]
    0x2d372a3: call   1f9c5c0 <GameCore::GameSummary::InternedString::InternedString()@plt>
    0x2d372a8: add    rbx,0x30
    0x2d372ac: mov    rdi,rbx
    0x2d372af: pop    rbx
    0x2d372b0: jmp    1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    */
    xp2::unimplemented(0x2d37280);
}

// XP2 pending 0x2d384c0
Object::Object(GameCore::GameSummary::Object &&) {
    /* XP2 assembly
    0x2d384c0: movups xmm0,XMMWORD PTR [rsi]
    0x2d384c3: movups xmm1,XMMWORD PTR [rsi+0x10]
    0x2d384c7: movups xmm2,XMMWORD PTR [rsi+0x20]
    0x2d384cb: movups XMMWORD PTR [rdi+0x20],xmm2
    0x2d384cf: movups XMMWORD PTR [rdi+0x10],xmm1
    0x2d384d3: movups XMMWORD PTR [rdi],xmm0
    0x2d384d6: add    rdi,0x30
    0x2d384da: add    rsi,0x30
    0x2d384de: jmp    1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    */
    xp2::unimplemented(0x2d384c0);
}

} // namespace xp2::GameCore::GameSummary
