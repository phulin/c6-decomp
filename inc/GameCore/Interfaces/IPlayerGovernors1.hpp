#pragma once

#include "Libraries.hpp"

#include "GameCore/Interfaces/ICvUnknown.hpp"
#include "Types/GUID.hpp"

namespace GameCore::Interfaces {

class IPlayerGovernors1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c8d1c0
    static ::Types::GUID GetInterfaceId();
    virtual int GetMinGovernorPromotionsEarned() const = 0;
    virtual int GetMaxGovernorPromotionsEarned() const = 0;
    virtual float GetAverageGovernorPromotionsEarned() const = 0;
};

} // namespace GameCore::Interfaces
