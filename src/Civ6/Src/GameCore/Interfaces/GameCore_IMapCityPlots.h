#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Player { class CityID; }
namespace GameCore { struct PlotCoord; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Interfaces {

class IMapCityPlots1 : public GameCore::Interfaces::ICvUnknown {
public:
    using CityPlotArray = eastl::vector<int, eastl::allocator>;
    // XP2 declaration 0x2c8a830
    static ::Types::GUID GetInterfaceId();
    virtual GameCore::Player::CityID GetWorkingCityID(const GameCore::PlotCoord &) const = 0;
    virtual GameCore::Player::CityID GetPurchasedByCityID(const GameCore::PlotCoord &) const = 0;
    virtual uint GetPurchasedPlots(const GameCore::Player::CityID &, GameCore::Interfaces::IMapCityPlots1::CityPlotArray &) const = 0;
};

} // namespace GameCore::Interfaces

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
namespace GameCore::Interfaces {
inline ::Types::GUID IMapCityPlots1::GetInterfaceId() {
    static const ::Types::GUID id = {0x075ccd12, 0xaa65, 0x4496,
            {0xa6, 0x5d, 0xca, 0x7f, 0x12, 0xcf, 0x64, 0xfd}};
    return id;
}
}
