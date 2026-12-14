#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class IYieldManager1 : public GameCore::Interfaces::ICvUnknown {
public:
    IYieldManager1();
    static ::Types::GUID GetInterfaceId();

    virtual int GetYieldFrom(GameCore::DistrictTypes eDistrict, GameCore::YieldTypes eYield, unsigned int uiPlotIndex) = 0;
    virtual int GetYieldFrom(GameCore::ImprovementTypes eImprovement, GameCore::YieldTypes eYield, unsigned int uiPlotIndex) = 0;
    virtual int GetPlayerYieldFrom(GameCore::PlayerTypes ePlayer, GameCore::ImprovementTypes eImprovement, GameCore::YieldTypes eYield, unsigned int uiPlotIndex, GameCore::Interfaces::YieldContributions::Container * pkContributions) = 0;
};

} // namespace GameCore::Interfaces
