#include "xp2/GameCore/Reporting/Event/functions.hpp"

namespace xp2::GameCore::Reporting::Event {

// XP2 pending 0x2d49180
bool IsEnabled() {
    /* XP2 assembly
    0x2d49180: mov    al,BYTE PTR [rip+0xeb74c3]        # 3c00649 <GameCore::Reporting::Event::ms_bEnabled>
    0x2d49186: ret
    */
    xp2::unimplemented(0x2d49180);
}

// XP2 pending 0x2d49190
bool IsSuspended() {
    /* XP2 assembly
    0x2d49190: jmp    1ef82c0 <GameCore::Context::Globals::IsUnserializing()@plt>
    */
    xp2::unimplemented(0x2d49190);
}

} // namespace xp2::GameCore::Reporting::Event
