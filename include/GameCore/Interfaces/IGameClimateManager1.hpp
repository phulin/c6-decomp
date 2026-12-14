#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class IGameClimateManager1 : public GameCore::Interfaces::ICvUnknown {
public:
    using PlotIndexVector = eastl::vector<int, eastl::allocator>;

    // XP2 declaration 0x2c86b60
    static ::Types::GUID GetInterfaceId();
    IGameClimateManager1();
};

} // namespace GameCore::Interfaces
