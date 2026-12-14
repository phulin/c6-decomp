#include "xp2/GameCore/Player/HeroDiscoverySourceData.hpp"

namespace xp2::GameCore::Player {

// XP2 pending 0x24245a0
HeroDiscoverySourceData::HeroDiscoverySourceData() {
    /* XP2 assembly
    0x24245a0: movabs rax,0xffffffff00000000
    0x24245aa: mov    QWORD PTR [rdi],rax
    0x24245ad: ret
    */
    xp2::unimplemented(0x24245a0);
}

// XP2 pending 0x24245c0
HeroDiscoverySourceData::~HeroDiscoverySourceData() {
    /* XP2 assembly
    0x24245c0: ret
    */
    xp2::unimplemented(0x24245c0);
}

} // namespace xp2::GameCore::Player
