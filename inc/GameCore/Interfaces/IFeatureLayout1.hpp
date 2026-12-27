#pragma once

#include "Libraries.hpp"

#include "GameCore/Interfaces/ICvUnknown.hpp"
#include "Types/GUID.hpp"
#include "uint.hpp"
#include "uint16.hpp"

namespace GameCore::Interfaces {

class IFeatureLayout1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c85c60
    static ::Types::GUID GetInterfaceId();
    virtual const uint16 * GetPlots() const = 0;
    virtual uint GetPlotCount() const = 0;
    virtual uint GetLowestPlotIndex() const = 0;
};

} // namespace GameCore::Interfaces
