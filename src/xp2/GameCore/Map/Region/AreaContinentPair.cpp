#include "xp2/GameCore/Map/Region/AreaContinentPair.hpp"

namespace xp2::GameCore::Map::Region {

// XP2 pending 0x2d09710
AreaContinentPair::AreaContinentPair() {
    /* XP2 assembly
    0x2d09710: add    rdi,0x8
    0x2d09714: jmp    1ea41d0 <HEXVec_i::HEXVec_i()@plt>
    */
    xp2::unimplemented(0x2d09710);
}

// XP2 pending 0x2d097a0
AreaContinentPair::AreaContinentPair(GameCore::Map::Region::AreaContinentPair &&) {
    /* XP2 assembly
    0x2d097a0: push   r14
    0x2d097a2: push   rbx
    0x2d097a3: push   rax
    0x2d097a4: mov    rbx,rsi
    0x2d097a7: mov    r14,rdi
    0x2d097aa: mov    rax,QWORD PTR [rbx]
    0x2d097ad: mov    QWORD PTR [r14],rax
    0x2d097b0: lea    rdi,[r14+0x8]
    0x2d097b4: lea    rsi,[rbx+0x8]
    0x2d097b8: call   1e6fd40 <HEXVec_i::HEXVec_i(HEXVec_i const&)@plt>
    0x2d097bd: mov    eax,DWORD PTR [rbx+0x14]
    0x2d097c0: mov    DWORD PTR [r14+0x14],eax
    0x2d097c4: add    rsp,0x8
    0x2d097c8: pop    rbx
    0x2d097c9: pop    r14
    0x2d097cb: ret
    */
    xp2::unimplemented(0x2d097a0);
}

} // namespace xp2::GameCore::Map::Region
