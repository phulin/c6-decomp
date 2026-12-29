#pragma once

#include "CivTech/Libs/Types/Types_GUID.h"

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "CivTech/Libs/Types/Types_GUID.h"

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

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x2c8d1c0
inline ::Types::GUID IPlayerGovernors1::GetInterfaceId() {
    static const ::Types::GUID id = {0xa11cc0fe, 0xbfed, 0x4801, {0x86, 0x56, 0x07, 0x09, 0xd5, 0x46, 0x86, 0xa3}};
    return id;
}

} // namespace GameCore::Interfaces
