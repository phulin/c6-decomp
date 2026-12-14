#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class ICityGrowth1 : public GameCore::Interfaces::ICvUnknown {
public:
    ICityGrowth1();
    static ::Types::GUID GetInterfaceId();

    virtual void FillCache(GameCore::CityGrowth::Reflection::Constants1 * pkData) = 0;
    virtual void FillCache(GameCore::CityGrowth::Reflection::Variants1 * pkData, bool bOnlyChanged) = 0;
};

} // namespace GameCore::Interfaces
