#pragma once

#include "xp2/types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class IFeatureLayout1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c85c40
    IFeatureLayout1();
    // XP2 declaration 0x2c85c60
    static ::Types::GUID GetInterfaceId();
};

} // namespace GameCore::Interfaces
