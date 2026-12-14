#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class IMapImprovement1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c8b770
    IMapImprovement1();
    // XP2 declaration 0x2c8b790
    static ::Types::GUID GetInterfaceId();
};

} // namespace GameCore::Interfaces
