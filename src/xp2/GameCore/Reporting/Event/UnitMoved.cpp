#include "xp2/GameCore/Reporting/Event/UnitMoved.hpp"

namespace xp2::GameCore::Reporting::Event {

// XP2 pending 0x2c439e0
UnitMoved::~UnitMoved() {
    /* XP2 assembly
    0x2c439e0: jmp    1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    */
    xp2::unimplemented(0x2c439e0);
}

} // namespace xp2::GameCore::Reporting::Event
