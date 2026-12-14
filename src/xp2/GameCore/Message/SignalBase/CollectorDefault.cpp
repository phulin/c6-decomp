#include "xp2/GameCore/Message/SignalBase/CollectorDefault.hpp"

namespace xp2::GameCore::Message::SignalBase {

// XP2 pending 0x2027060
void CollectorDefault<xp2::Type<"void">>::Result() {
    /* XP2 assembly
    0x2027060: ret
    */
    xp2::unimplemented(0x2027060);
}

// XP2 pending 0x2027090
bool CollectorDefault<xp2::Type<"void">>::operator()() {
    /* XP2 assembly
    0x2027090: mov    al,0x1
    0x2027092: ret
    */
    xp2::unimplemented(0x2027090);
}

} // namespace xp2::GameCore::Message::SignalBase
