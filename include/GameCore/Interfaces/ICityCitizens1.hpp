#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::CityCitizens::Reflection {
struct Constants1;
struct Variants1;
}

namespace GameCore::Interfaces {

class ICityCitizens1 : public GameCore::Interfaces::ICvUnknown {
public:
    ICityCitizens1();
    static ::Types::GUID GetInterfaceId();

    virtual bool IsPlotWorked(const GameCore::PlotCoord & kLocation) const = 0;
    virtual void FillCache(GameCore::CityCitizens::Reflection::Constants1 * pkData) = 0;
    virtual void FillCache(GameCore::CityCitizens::Reflection::Variants1 * pkData, bool bOnlyChanged) = 0;
};

} // namespace GameCore::Interfaces
