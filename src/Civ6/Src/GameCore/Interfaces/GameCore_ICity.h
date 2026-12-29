#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantMap; }
namespace GameCore::City::Reflection { struct Constants1; }
namespace GameCore::City::Reflection { struct Variants1; }
namespace GameCore::Interfaces { class ICityBuildQueue1; }
namespace GameCore::Interfaces { class ICityBuildings1; }
namespace GameCore::Interfaces { class ICityCitizens1; }
namespace GameCore::Interfaces { class ICityCulture1; }
namespace GameCore::Interfaces { class ICityDistricts1; }
namespace GameCore::Interfaces { class ICityGold1; }
namespace GameCore::Interfaces { class ICityGrowth1; }
namespace GameCore::Interfaces { class ICityPower1; }
namespace GameCore::Interfaces { class ICityReligion1; }
namespace GameCore::Player { class CityID; }
namespace GameCore { struct PlotCoord; }
struct lua_State;

#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Interfaces {

class ICity1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c7a4a0
    static ::Types::GUID GetInterfaceId();
    virtual uint GetID() const = 0;
    virtual GameCore::Player::CityID GetComponentID() const = 0;
    virtual GameCore::PlayerTypes GetOwner() const = 0;
    virtual GameCore::PlayerTypes GetOriginalOwner() const = 0;
    virtual GameCore::PlotCoord GetLocation() const = 0;
    virtual bool IsOccupied() const = 0;
    virtual bool IsCapital() const = 0;
    virtual int GetPopulation() const = 0;
    virtual GameCore::FixedPoint GetYield(GameCore::YieldTypes) const = 0;
    virtual const char * GetName() const = 0;
    virtual void FillCache(GameCore::City::Reflection::Constants1 *) = 0;
    virtual void FillCache(GameCore::City::Reflection::Variants1 *, bool) = 0;
    virtual const GameCore::Interfaces::ICityCitizens1 * GetCitizens() const = 0;
    virtual GameCore::Interfaces::ICityCitizens1 * EditCitizens() = 0;
    virtual const GameCore::Interfaces::ICityDistricts1 * GetDistricts() const = 0;
    virtual GameCore::Interfaces::ICityDistricts1 * EditDistricts() = 0;
    virtual const GameCore::Interfaces::ICityBuildings1 * GetBuildings() const = 0;
    virtual GameCore::Interfaces::ICityBuildings1 * EditBuildings() = 0;
    virtual const GameCore::Interfaces::ICityBuildQueue1 * GetBuildQueue() const = 0;
    virtual GameCore::Interfaces::ICityBuildQueue1 * EditBuildQueue() = 0;
    virtual const GameCore::Interfaces::ICityGrowth1 * GetGrowth() const = 0;
    virtual GameCore::Interfaces::ICityGrowth1 * EditGrowth() = 0;
    virtual const GameCore::Interfaces::ICityCulture1 * GetCulture() const = 0;
    virtual GameCore::Interfaces::ICityCulture1 * EditCulture() = 0;
    virtual const GameCore::Interfaces::ICityGold1 * GetGold() const = 0;
    virtual GameCore::Interfaces::ICityGold1 * EditGold() = 0;
    virtual const GameCore::Interfaces::ICityReligion1 * GetReligion() const = 0;
    virtual GameCore::Interfaces::ICityReligion1 * EditReligion() = 0;
    virtual const GameCore::Interfaces::ICityPower1 * GetPower() const = 0;
    virtual GameCore::Interfaces::ICityPower1 * EditPower() = 0;
    virtual const ::Data::TypedVariantMap & GetProperties() const = 0;
    virtual void Push(lua_State *) const = 0;
};

inline ::Types::GUID ICity1::GetInterfaceId() {
    static const ::Types::GUID id = {0x3036f817, 0x61d4, 0x46b3,
            {0x98, 0xd9, 0x6b, 0x27, 0xef, 0x3f, 0x65, 0xfe}};
    return id;
}
}
