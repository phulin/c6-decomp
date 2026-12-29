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

#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitExperience_Reflection.h"
namespace GameCore::Interfaces {
inline ::Types::GUID IUnitExperience1::GetInterfaceId() {
    static const ::Types::GUID id = {0x66f4352d, 0xc96c, 0x40e7,
            {0xad, 0x25, 0xe3, 0x31, 0x74, 0xbf, 0x26, 0x6d}};
    return id;
}
}
