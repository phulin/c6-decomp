#include "xp2/GameCore/Message/CollectorOr.hpp"

namespace xp2::GameCore::Message {

// XP2 pending 0x2026e30
CollectorOr<xp2::Type<"bool">>::CollectorOr() {
    /* XP2 assembly
    0x2026e30: mov    BYTE PTR [rdi],0x0
    0x2026e33: ret
    */
    xp2::unimplemented(0x2026e30);
}

// XP2 pending 0x2026e40
xp2::Type<"CollectorResult"> CollectorOr<xp2::Type<"bool">>::Result() {
    /* XP2 assembly
    0x2026e40: mov    al,BYTE PTR [rdi]
    0x2026e42: ret
    */
    xp2::unimplemented(0x2026e40);
}

// XP2 pending 0x2026e70
bool CollectorOr<xp2::Type<"bool">>::operator()(bool r) {
    /* XP2 assembly
    0x2026e70: mov    al,0x1
    0x2026e72: test   esi,esi
    0x2026e74: jne    2026e78
    0x2026e76: mov    al,BYTE PTR [rdi]
    0x2026e78: mov    BYTE PTR [rdi],al
    0x2026e7a: mov    al,0x1
    0x2026e7c: ret
    */
    xp2::unimplemented(0x2026e70);
}

} // namespace xp2::GameCore::Message
