#pragma once

#include "Libraries.hpp"

#include "GameCore/Interfaces/ICvUnknown.hpp"
#include "Types/GUID.hpp"

namespace GameCore::Interfaces {

class IPlayerCulturalIdentity1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c8d1a0
    static ::Types::GUID GetInterfaceId();
    virtual int GetMinIdentityPerTurn() const = 0;
    virtual int GetMaxIdentityPerTurn() const = 0;
    virtual float GetAverageIdentityPerTurn() const = 0;
    virtual int GetMinLoyalty() const = 0;
    virtual int GetMaxLoyalty() const = 0;
    virtual float GetAverageLoyalty() const = 0;
    virtual int GetMinLoyaltyPerTurn() const = 0;
    virtual int GetMaxLoyaltyPerTurn() const = 0;
    virtual float GetAverageLoyaltyPerTurn() const = 0;
};

} // namespace GameCore::Interfaces
