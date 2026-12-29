#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Reflection { struct CoastalLowLand1; }
namespace GameCore::Map::Reflection { struct CoastalLowLandProtection1; }
namespace GameCore::Player { class CityID; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "CivTech/Libs/Types/Types_GUID.h"

namespace GameCore::Interfaces {

class IMapTerrainManager1 : public GameCore::Interfaces::ICvUnknown {
public:
    using PlotArray = eastl::vector<int, eastl::allocator>;
    // XP2 declaration 0x2c8a7f0
    static ::Types::GUID GetInterfaceId();
    virtual GameCore::CoastalLowlandTypes GetCoastalLowlandType(int) const = 0;
    virtual bool IsFlooded(int) const = 0;
    virtual bool IsSubmerged(int) const = 0;
    virtual bool GetCoastalLowlandInfo(int, GameCore::Map::Reflection::CoastalLowLand1 *) const = 0;
    virtual bool GetCoastalLowlandInfo(int, GameCore::Map::Reflection::CoastalLowLandProtection1 *) const = 0;
    virtual void GetProtectedPlots(GameCore::Interfaces::IMapTerrainManager1::PlotArray &, const GameCore::Player::CityID &, GameCore::CoastalLowlandTypes) const = 0;
};

} // namespace GameCore::Interfaces

#include "Civ6/Src/GameCore/Interfaces/GameCore_Map_Reflection.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
namespace GameCore::Interfaces {
inline ::Types::GUID IMapTerrainManager1::GetInterfaceId() {
    static const ::Types::GUID id = {0x02ab5a84, 0x94a0, 0x4cf9,
            {0xaf, 0xc3, 0xf0, 0xc6, 0x51, 0xa4, 0xd2, 0xe4}};
    return id;
}
}
