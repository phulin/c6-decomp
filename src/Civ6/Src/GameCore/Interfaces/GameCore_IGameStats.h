#pragma once

#include "CivTech/Libs/Types/Types_GUID.h"

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "CivTech/Libs/Types/Types_GUID.h"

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

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x2c86b00
inline ::Types::GUID IGameStats1::GetInterfaceId() {
    static const ::Types::GUID id = {0xeb36c8d8, 0xf1b0, 0x4bc1, {0xad, 0xd8, 0xf2, 0x6d, 0x1a, 0x4a, 0xda, 0x60}};
    return id;
}

} // namespace GameCore::Interfaces
