#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::CityGold::Reflection { struct Constants1; }
namespace GameCore::CityGold::Reflection { struct Variants1; }
namespace GameCore { struct PlotCoord; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Interfaces {

class ICityGold1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c7bc60
    static ::Types::GUID GetInterfaceId();
    virtual int GetPurchaseCost(GameCore::YieldTypes, uint, GameCore::MilitaryFormationTypes) = 0;
    virtual int GetPlotPurchaseCost(GameCore::PlotCoord) = 0;
    virtual bool CanPlaceUnit(uint) = 0;
    virtual void FillCache(GameCore::CityGold::Reflection::Constants1 *) = 0;
    virtual void FillCache(GameCore::CityGold::Reflection::Variants1 *, bool) = 0;
};

} // namespace GameCore::Interfaces

#include "Civ6/Src/GameCore/Interfaces/GameCore_CityGold_Reflection.h"
namespace GameCore::Interfaces {
inline ::Types::GUID ICityGold1::GetInterfaceId() {
    static const ::Types::GUID id = {0x3656e9f4, 0x2087, 0x4c54,
            {0x98, 0xa0, 0x3f, 0xc0, 0xec, 0x62, 0xa2, 0xd8}};
    return id;
}
}
