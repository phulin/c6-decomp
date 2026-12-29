#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint16.hpp"

namespace GameCore::Interfaces {

class IFeatureLayout1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c85c60
    static ::Types::GUID GetInterfaceId();
    virtual const uint16 * GetPlots() const = 0;
    virtual uint GetPlotCount() const = 0;
    virtual uint GetLowestPlotIndex() const = 0;
};

inline ::Types::GUID IFeatureLayout1::GetInterfaceId() {
    static const ::Types::GUID id = {0x373cbe74, 0x8261, 0x43e3,
            {0xa3, 0xa8, 0x0c, 0x45, 0x38, 0x69, 0x9d, 0x60}};
    return id;
}
}
