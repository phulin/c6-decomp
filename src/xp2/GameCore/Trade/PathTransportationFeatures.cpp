#include "xp2/GameCore/Trade/PathTransportationFeatures.hpp"

namespace xp2::GameCore::Trade {

// XP2 pending 0x2c0d710
PathTransportationFeatures::PathTransportationFeatures() {
    /* XP2 assembly
    0x2c0d710: xorps  xmm0,xmm0
    0x2c0d713: movups XMMWORD PTR [rdi],xmm0
    0x2c0d716: mov    QWORD PTR [rdi+0x10],0x0
    0x2c0d71e: ret
    */
    xp2::unimplemented(0x2c0d710);
}

} // namespace xp2::GameCore::Trade
