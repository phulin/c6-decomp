#include "xp2/GameCore/AI/TradeItem.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x206e250
TradeItem::TradeItem() {
    /* XP2 assembly
    0x206e250: mov    DWORD PTR [rdi],0x0
    0x206e256: pcmpeqd xmm0,xmm0
    0x206e25a: movdqu XMMWORD PTR [rdi+0x4],xmm0
    0x206e25f: ret
    */
    xp2::unimplemented(0x206e250);
}

} // namespace xp2::GameCore::AI
