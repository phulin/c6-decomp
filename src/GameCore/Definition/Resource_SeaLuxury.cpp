#include "GameCore/Definition/Resource_SeaLuxury.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x226cc00
Resource_SeaLuxury::Resource_SeaLuxury() = default;

// Linux XP2 RVA 0x227fea0
Resource_SeaLuxury::~Resource_SeaLuxury() = default;

// XP2 pending 0x231def0
void Resource_SeaLuxury::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231def0: ret
    */
    xp2::unimplemented(0x231def0);
}

} // namespace GameCore::Definition
