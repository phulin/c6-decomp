#include "xp2/GameCore/Reporting/ConfigurationEvent/functions.hpp"

namespace xp2::GameCore::Reporting::ConfigurationEvent {

// XP2 pending 0x2d48f80
bool IsEnabled() {
    /* XP2 assembly
    0x2d48f80: mov    al,BYTE PTR [rip+0xeb76c2]        # 3c00648 <GameCore::Reporting::ConfigurationEvent::ms_bEnabled>
    0x2d48f86: ret
    */
    xp2::unimplemented(0x2d48f80);
}

// XP2 pending 0x2d48f90
bool IsSuspended() {
    /* XP2 assembly
    0x2d48f90: xor    eax,eax
    0x2d48f92: ret
    */
    xp2::unimplemented(0x2d48f90);
}

} // namespace xp2::GameCore::Reporting::ConfigurationEvent
