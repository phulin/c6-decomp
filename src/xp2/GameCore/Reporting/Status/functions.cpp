#include "xp2/GameCore/Reporting/Status/functions.hpp"

namespace xp2::GameCore::Reporting::Status {

// XP2 pending 0x2d4c310
bool IsEnabled() {
    /* XP2 assembly
    0x2d4c310: mov    al,BYTE PTR [rip+0xeb4334]        # 3c0064a <GameCore::Reporting::Status::ms_bEnabled>
    0x2d4c316: ret
    */
    xp2::unimplemented(0x2d4c310);
}

// XP2 pending 0x2d4c320
bool IsSuspended() {
    /* XP2 assembly
    0x2d4c320: jmp    1ef82c0 <GameCore::Context::Globals::IsUnserializing()@plt>
    */
    xp2::unimplemented(0x2d4c320);
}

} // namespace xp2::GameCore::Reporting::Status
