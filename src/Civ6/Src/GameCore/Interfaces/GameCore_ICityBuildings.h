#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::CityBuildings::Reflection { struct Constants1; }
namespace GameCore::CityBuildings::Reflection { struct Variants1; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Interfaces {

class ICityBuildings1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c7b030
    static ::Types::GUID GetInterfaceId();
    virtual void FillCache(GameCore::CityBuildings::Reflection::Constants1 *) = 0;
    virtual void FillCache(GameCore::CityBuildings::Reflection::Variants1 *, bool) = 0;
    virtual uint GetBuildingLocationListSize() const = 0;
    virtual uint GetBuildingLocationList(short *, uint) const = 0;
    virtual uint GetWonderCount() const = 0;
    virtual bool IsPillaged(GameCore::BuildingTypes) const = 0;
    virtual bool HasBuilding(GameCore::BuildingTypes) const = 0;
    virtual int GetBuildingLocation(GameCore::BuildingTypes) const = 0;
};

} // namespace GameCore::Interfaces

#include "Civ6/Src/GameCore/Interfaces/GameCore_CityBuildings_Reflection.h"
namespace GameCore::Interfaces {
inline ::Types::GUID ICityBuildings1::GetInterfaceId() {
    static const ::Types::GUID id = {0x0dfedb28, 0xce00, 0x41c4,
            {0x92, 0xb8, 0x1e, 0xf8, 0xd9, 0x78, 0xf4, 0x0a}};
    return id;
}
}
