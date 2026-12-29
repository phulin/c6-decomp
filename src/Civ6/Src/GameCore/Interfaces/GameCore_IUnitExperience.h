#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::UnitExperience::Reflection { struct Variants1; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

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
