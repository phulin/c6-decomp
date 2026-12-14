#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class IDistrict1 : public GameCore::Interfaces::ICvUnknown {
public:
    IDistrict1();
    static ::Types::GUID GetInterfaceId();

    virtual unsigned int GetID() const = 0;
    virtual GameCore::Player::DistrictID GetComponentID() const = 0;
    virtual GameCore::DistrictTypes GetType() const = 0;
    virtual GameCore::PlayerTypes GetOwner() const = 0;
    virtual GameCore::Player::CityID GetCityID() const = 0;
    virtual GameCore::PlotCoord GetLocation() const = 0;
    virtual bool IsCityCenter() const = 0;
    virtual bool IsComplete() const = 0;
    virtual bool IsPillaged() const = 0;
    virtual int GetMaxDamage(GameCore::DefenseTypes eDefenseType) const = 0;
    virtual GameCore::FixedPoint GetDefenseStrength() const = 0;
    virtual GameCore::FixedPoint GetYield(GameCore::YieldTypes eYieldType) const = 0;
    virtual void FillCache(GameCore::District::Reflection::Constants1 * pkData) const = 0;
    virtual void FillCache(GameCore::District::Reflection::Variants1 * pkData, bool bOnlyChanged) const = 0;
    virtual void Push(lua_State * L) const = 0;
};

} // namespace GameCore::Interfaces
