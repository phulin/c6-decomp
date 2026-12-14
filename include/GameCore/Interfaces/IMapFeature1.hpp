#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class IMapFeature1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c8af10
    IMapFeature1();
    // XP2 declaration 0x2c8af30
    static ::Types::GUID GetInterfaceId();
};

} // namespace GameCore::Interfaces
