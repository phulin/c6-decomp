#pragma once

#include "CivTech/Libs/Types/Types_GUID.h"

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "CivTech/Libs/Types/Types_GUID.h"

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

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x2c8d1a0
inline ::Types::GUID IPlayerCulturalIdentity1::GetInterfaceId() {
    static const ::Types::GUID id = {0xbda53cc8, 0x8ac1, 0x483c, {0x9c, 0x2c, 0xa4, 0x37, 0x78, 0xd5, 0x26, 0xf7}};
    return id;
}

} // namespace GameCore::Interfaces
