#include "GameEffects/IDistrictInterface.hpp"
#include "Types/guid_t.hpp"

namespace GameEffects {

// Linux XP2 RVA 0x24569e0
GameEffects::ModifierObjectInterfaceTypeId IDistrictInterface::GetInterfaceTypeId() {
    return {0x3572089e, 0xa269, 0x461e, {0xbd, 0x1b, 0x80, 0x3e, 0xf6, 0xcd, 0x04, 0x4b}};
}

} // namespace GameEffects
