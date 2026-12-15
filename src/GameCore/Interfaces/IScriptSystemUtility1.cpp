#include "GameCore/Interfaces/IScriptSystemUtility1.hpp"

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x2c92e10
IScriptSystemUtility1::IScriptSystemUtility1() = default;

// Linux XP2 RVA 0x2c92e30
::Types::GUID IScriptSystemUtility1::GetInterfaceId() {
    return {0xc6d97ecb, 0x78f6, 0x4fff,
            {0x87, 0x77, 0x26, 0x75, 0x49, 0xdd, 0x73, 0xbb}};
}

} // namespace GameCore::Interfaces
