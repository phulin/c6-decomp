#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class ICity1 : public GameCore::Interfaces::ICvUnknown {
public:
    ICity1();
    static ::Types::GUID GetInterfaceId();

    virtual unsigned int GetID() const = 0;
    virtual GameCore::Player::CityID GetComponentID() const = 0;
    virtual GameCore::PlayerTypes GetOwner() const = 0;
    virtual GameCore::PlayerTypes GetOriginalOwner() const = 0;
    virtual GameCore::PlotCoord GetLocation() const = 0;
    virtual bool IsOccupied() const = 0;
    virtual bool IsCapital() const = 0;
    virtual int GetPopulation() const = 0;
    virtual GameCore::FixedPoint GetYield(GameCore::YieldTypes eYield) const = 0;
    virtual const char * GetName() const = 0;
    virtual void FillCache(GameCore::City::Reflection::Constants1 * pkData) = 0;
    virtual void FillCache(GameCore::City::Reflection::Variants1 * pkData, bool bOnlyChanged) = 0;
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
    virtual void Push(lua_State * L) const = 0;
};

} // namespace GameCore::Interfaces
