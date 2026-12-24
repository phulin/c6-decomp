#include "GameEffects/IAllianceInterface.hpp"
#include "Types/guid_t.hpp"

namespace GameEffects {

// Linux XP2 RVA 0x2561e60
GameEffects::ModifierObjectInterfaceTypeId IAllianceInterface::GetInterfaceTypeId() {
    return {0x9e5242bb, 0x895d, 0x4330, {0x94, 0x49, 0x31, 0xe4, 0xd9, 0xad, 0x69, 0xfe}};
}

} // namespace GameEffects
