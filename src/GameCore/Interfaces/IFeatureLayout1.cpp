#include "GameCore/Interfaces/IFeatureLayout1.hpp"

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x2c85c40
IFeatureLayout1::IFeatureLayout1() = default;

// Linux XP2 RVA 0x2c85c60
::Types::GUID IFeatureLayout1::GetInterfaceId() {
    return {0x373cbe74, 0x8261, 0x43e3,
            {0xa3, 0xa8, 0x0c, 0x45, 0x38, 0x69, 0x9d, 0x60}};
}

} // namespace GameCore::Interfaces
