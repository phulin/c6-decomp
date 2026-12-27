#pragma once

#include "Libraries.hpp"

namespace GameCore::UnitExperience::Reflection { struct Variants1; }

#include "GameCore/Interfaces/ICvUnknown.hpp"
#include "Types/GUID.hpp"
#include "uint.hpp"

namespace GameCore::Interfaces {

class IUnitExperience1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c940b0
    static ::Types::GUID GetInterfaceId();
    virtual void FillCache(GameCore::UnitExperience::Reflection::Variants1 *) = 0;
    virtual uint GetPromotionListSize() = 0;
    virtual void GetPromotionList(bool *, uint) = 0;
};

} // namespace GameCore::Interfaces
