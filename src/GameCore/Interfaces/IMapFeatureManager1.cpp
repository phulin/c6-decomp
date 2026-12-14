#include "GameCore/Interfaces/IMapFeatureManager1.hpp"

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x2c8a850
::Types::GUID IMapFeatureManager1::GetInterfaceId() {
    return {0x9ac1e6dd, 0x06bd, 0x4a3b,
            {0xb8, 0x8c, 0x20, 0xe1, 0x31, 0x66, 0x31, 0x73}};
}

// Linux XP2 RVA 0x2c8b4b0
IMapFeatureManager1::IMapFeatureManager1() = default;

} // namespace GameCore::Interfaces
