#pragma once

#include "Libraries.hpp"

#include "GameCore/Interfaces/ICvUnknown.hpp"
#include "Types/GUID.hpp"

namespace GameCore::Interfaces {

class IGameStats1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c86b00
    static ::Types::GUID GetInterfaceId();
    virtual int GetTotalAlliancesFormed() const = 0;
    virtual int GetTotalEmergencyAlliances() const = 0;
    virtual int GetTotalFreeCities() const = 0;
    virtual int GetSmallestEmergencyAllianceSize() const = 0;
    virtual int GetLargestEmergencyAllianceSize() const = 0;
    virtual float GetAverageEmergencyAllianceSize() const = 0;
};

} // namespace GameCore::Interfaces
