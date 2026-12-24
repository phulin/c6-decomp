#include "GameEffects/IRandomInterface.hpp"
#include "Types/guid_t.hpp"

namespace GameEffects {

// Linux XP2 RVA 0x254e760
GameEffects::ModifierObjectInterfaceTypeId IRandomInterface::GetInterfaceTypeId() {
    return {0x98880eb5, 0x3316, 0x4b78, {0xbe, 0x1b, 0x6a, 0x8e, 0xeb, 0x48, 0x39, 0x64}};
}

} // namespace GameEffects
