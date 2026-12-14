#include "xp2/GameCore/Emergency/EmergencySignal.hpp"

namespace xp2::GameCore::Emergency {

// XP2 pending 0x293a520
EmergencySignal::EmergencySignal() {
    /* XP2 assembly
    0x293a520: ret
    */
    xp2::unimplemented(0x293a520);
}

} // namespace xp2::GameCore::Emergency
