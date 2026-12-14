#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class IFeatureLayout1 : public GameCore::Interfaces::ICvUnknown {
public:
    IFeatureLayout1();
    static ::Types::GUID GetInterfaceId();

    virtual const uint16_t * GetPlots() const = 0;
    virtual unsigned int GetPlotCount() const = 0;
    virtual unsigned int GetLowestPlotIndex() const = 0;
};

} // namespace GameCore::Interfaces
