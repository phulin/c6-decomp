#include "GameCore/Definition/Resource_SeaStrategic.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x226ccd0
Resource_SeaStrategic::Resource_SeaStrategic() = default;

// Linux XP2 RVA 0x227fec0
Resource_SeaStrategic::~Resource_SeaStrategic() = default;

// XP2 pending 0x231df20
void Resource_SeaStrategic::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231df20: ret
    */
    xp2::unimplemented(0x231df20);
}

} // namespace GameCore::Definition
