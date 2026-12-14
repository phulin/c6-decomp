#include "GameCore/AI/DistrictDefenses.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x2006820
DistrictDefenses::DistrictDefenses() = default;

// XP2 pending 0x20068e0
DistrictDefenses::DistrictDefenses(GameCore::AI::DistrictDefenses &&) {
    /* XP2 assembly
    0x20068e0: push   r14
    0x20068e2: push   rbx
    0x20068e3: push   rax
    0x20068e4: mov    r14,rsi
    0x20068e7: mov    rbx,rdi
    0x20068ea: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x20068ef: mov    eax,DWORD PTR [r14+0x8]
    0x20068f3: mov    DWORD PTR [rbx+0x8],eax
    0x20068f6: lea    rdi,[rbx+0xc]
    0x20068fa: lea    rsi,[r14+0xc]
    0x20068fe: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2006903: lea    rdi,[rbx+0x14]
    0x2006907: lea    rsi,[r14+0x14]
    0x200690b: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2006910: lea    rdi,[rbx+0x18]
    0x2006914: lea    rsi,[r14+0x18]
    0x2006918: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x200691d: add    rbx,0x1c
    0x2006921: add    r14,0x1c
    0x2006925: mov    rdi,rbx
    0x2006928: mov    rsi,r14
    0x200692b: add    rsp,0x8
    0x200692f: pop    rbx
    0x2006930: pop    r14
    0x2006932: jmp    1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    */
    xp2::unimplemented(0x20068e0);
}

// Linux XP2 RVA 0x216fb20
DistrictDefenses::DistrictDefenses(const GameCore::AI::DistrictDefenses &) = default;

} // namespace GameCore::AI
