#include "GameCore/Interfaces/IPlot1.hpp"

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x2c92970
IPlot1::IPlot1() = default;

// Linux XP2 RVA 0x2c92990
::Types::GUID IPlot1::GetInterfaceId() {
    return {0x06d84d33, 0x1fec, 0x4d90,
            {0x8f, 0x51, 0xde, 0xca, 0xbc, 0x4b, 0x67, 0xf8}};
}

} // namespace GameCore::Interfaces
