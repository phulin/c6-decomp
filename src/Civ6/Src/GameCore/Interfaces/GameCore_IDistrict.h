#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::District::Reflection { struct Constants1; }
namespace GameCore::District::Reflection { struct Variants1; }
namespace GameCore::Player { class CityID; }
namespace GameCore::Player { class DistrictID; }
namespace GameCore { struct PlotCoord; }
struct lua_State;

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Interfaces {

class IDistrict1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c85ac0
    static ::Types::GUID GetInterfaceId();
    virtual uint GetID() const = 0;
    virtual GameCore::Player::DistrictID GetComponentID() const = 0;
    virtual GameCore::DistrictTypes GetType() const = 0;
    virtual GameCore::PlayerTypes GetOwner() const = 0;
    virtual GameCore::Player::CityID GetCityID() const = 0;
    virtual GameCore::PlotCoord GetLocation() const = 0;
    virtual bool IsCityCenter() const = 0;
    virtual bool IsComplete() const = 0;
    virtual bool IsPillaged() const = 0;
    virtual int GetMaxDamage(GameCore::DefenseTypes) const = 0;
    virtual GameCore::FixedPoint GetDefenseStrength() const = 0;
    virtual GameCore::FixedPoint GetYield(GameCore::YieldTypes) const = 0;
    virtual void FillCache(GameCore::District::Reflection::Constants1 *) const = 0;
    virtual void FillCache(GameCore::District::Reflection::Variants1 *, bool) const = 0;
    virtual void Push(lua_State *) const = 0;
};

inline ::Types::GUID IDistrict1::GetInterfaceId() {
    static const ::Types::GUID id = {0x66c9939b, 0x1248, 0x450c,
            {0x9d, 0x0d, 0xe8, 0x8a, 0x36, 0xc5, 0x1d, 0xd4}};
    return id;
}
}
