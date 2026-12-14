#include "xp2/GameCore/Reporting/Notification/PoolType.hpp"

namespace xp2::GameCore::Reporting::Notification {

// XP2 pending 0x2d28f90
PoolType::PoolType() {
    /* XP2 assembly
    0x2d28f90: jmp    1e708a0 <eastl::vector<GameCore::Reporting::Notification::Instance*, eastl::allocator>::vector()@plt>
    */
    xp2::unimplemented(0x2d28f90);
}

} // namespace xp2::GameCore::Reporting::Notification
