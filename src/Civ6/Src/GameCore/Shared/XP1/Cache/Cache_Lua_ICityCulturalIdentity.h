#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::City { class CulturalIdentity; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Cache::Lua {

class ICityCulturalIdentity : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityCulturalIdentity, GameCore::Cache::City::CulturalIdentity> {
public:
    // XP2 declaration 0x2776a90
    static void Register(lua_State * L);
    // XP2 declaration 0x2776b10
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2776b00
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2779b40
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x27793a0
    static int32 lGetLoyalty(lua_State * L);
    // XP2 declaration 0x27793b0
    static int32 lGetMaxLoyalty(lua_State * L);
    // XP2 declaration 0x27793c0
    static int32 lGetLoyaltyPerTurn(lua_State * L);
    // XP2 declaration 0x27793d0
    static int32 lGetLoyaltyPerTurnFromIdentityPressureRatio(lua_State * L);
    // XP2 declaration 0x2776dc0
    static int32 lGetLoyaltyPerTurnStatus(lua_State * L);
    // XP2 declaration 0x2776e10
    static int32 lGetPlayerIdentitiesInCity(lua_State * L);
    // XP2 declaration 0x2776f50
    static int32 lGetCityIdentityPressures(lua_State * L);
    // XP2 declaration 0x2777130
    static int32 lGetGovernorIdentityPressures(lua_State * L);
    // XP2 declaration 0x2777290
    static int32 lGetIdentitySourcesBreakdown(lua_State * L);
    // XP2 declaration 0x2777b60
    static int32 lGetIdentitySourcesDetailedBreakdown(lua_State * L);
    // XP2 declaration 0x27793e0
    static int32 lGetPotentialTransferPlayer(lua_State * L);
    // XP2 declaration 0x27793f0
    static int32 lGetConversionOutcome(lua_State * L);
    // XP2 declaration 0x2779400
    static int32 lGetTurnsToConversion(lua_State * L);
    // XP2 declaration 0x2779410
    static int32 lIsAlwaysFullyLoyal(lua_State * L);
    // XP2 declaration 0x2779420
    static int32 lGetLoyaltyLevel(lua_State * L);
};

} // namespace GameCore::Cache::Lua

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_CulturalIdentity.h"

namespace GameCore::Cache::Lua {
inline const char * ICityCulturalIdentity::GetTypeName() { return "CacheCityCulturalIdentity"; }
}
namespace GameCore::Cache::Lua {
inline int32 ICityCulturalIdentity::lGetConversionOutcome(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::City::CulturalIdentity::GetConversionOutcome);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityCulturalIdentity::lGetLoyalty(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::City::CulturalIdentity::GetLoyalty);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityCulturalIdentity::lGetLoyaltyLevel(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::City::CulturalIdentity::GetLoyaltyLevel);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityCulturalIdentity::lGetLoyaltyPerTurn(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::City::CulturalIdentity::GetLoyaltyPerTurn);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityCulturalIdentity::lGetLoyaltyPerTurnFromIdentityPressureRatio(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::City::CulturalIdentity::GetLoyaltyPerTurnFromIdentityPressureRatio);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityCulturalIdentity::lGetMaxLoyalty(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::City::CulturalIdentity::GetMaxLoyalty);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityCulturalIdentity::lGetPotentialTransferPlayer(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::City::CulturalIdentity::GetPotentialTransferPlayer);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityCulturalIdentity::lGetTurnsToConversion(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::City::CulturalIdentity::GetTurnsToConversion);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityCulturalIdentity::lIsAlwaysFullyLoyal(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::City::CulturalIdentity::IsAlwaysFullyLoyal);
}
}

#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Instance.h"
#include "Reconstruction/inc/GameCore/Cache/Context/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Reconstruction/src/Localization/Functions.hpp"

namespace GameCore::Cache::Lua {

inline int IdentitySources(lua_State* L, const City::CulturalIdentity& c, bool detailed, bool xp2) {
    auto* city = c.GetCity();
    auto owner = city->GetOwner();
    auto original = city->GetOriginalOwner();
    auto previous = city->GetOwnerBeforeOccupation();
    lua_createtable(L, detailed ? 18 : 6, 0);
    int index = 1;
    auto append = [&](const char* key, FixedPoint value) {
        lua_createtable(L, 0, 1);
        lua_pushnumber(L, value.AsFloat());
        lua_setfield(L, -2, key);
        lua_rawseti(L, -2, index++);
    };
    auto describe = [&](const char* key, FixedPoint value) {
        auto label = Localization::Lookup(key);
        append(label.toUTF8(), value);
    };
    if (detailed && c.IsAlwaysFullyLoyal()) {
        describe("LOC_CULTURAL_IDENTITY_PER_TURN_ALWAYS_LOYAL", c.GetMaxLoyalty());
        return 1;
    }
    auto pressure = c.GetLoyaltyPerTurnFromIdentityPressureRatio();
    auto governor = c.GetIdentityPerTurnFromGovernor();
    auto happiness = c.GetIdentityPerTurnFromHappiness();
    auto religion = c.GetIdentityPerTurnFromReligion();
    auto modifiers = c.GetIdentityPerTurnFromModifiers() + c.GetIdentityPerTurnFromInfluenceTokens();
    auto freeCities = c.GetIdentityPerTurnFromFreeCities();
    auto cityStates = c.GetIdentityPerTurnFromCityStates();
    auto works = xp2 ? c.GetIdentityPerTurnFromNearbyOwnedGreatWorks() -
                       c.GetIdentityPerTurnFromNearbyForeignGreatWorks() : FixedPoint(0);
    if (detailed) {
        describe("LOC_CULTURAL_IDENTITY_PER_TURN_NEARBY_CITIZEN_PRESSURE", pressure);
        describe("LOC_CULTURAL_IDENTITY_PER_TURN_GOVERNOR", governor);
        describe("LOC_CULTURAL_IDENTITY_PER_TURN_OWNERSHIP", c.GetIdentityPerTurnFromOwnership());
        describe(xp2 ? "LOC_CULTURAL_IDENTITY_PER_TURN_OCCUPATION_XP2" :
                       "LOC_CULTURAL_IDENTITY_PER_TURN_OCCUPATION", c.GetIdentityPerTurnFromOccupation());
        describe("LOC_CULTURAL_IDENTITY_PER_TURN_MARTIAL_LAW", c.GetIdentityPerTurnFromMartialLaw());
        describe("LOC_CULTURAL_IDENTITY_PER_TURN_HAPPINESS", happiness);
        describe(religion >= FixedPoint(0) ? "LOC_CULTURAL_IDENTITY_PER_TURN_RELIGION_MATCHING_FOUNDED" :
                 "LOC_CULTURAL_IDENTITY_PER_TURN_RELIGION_MISMATCHING_FOUNDED", religion);
        describe("LOC_CULTURAL_IDENTITY_PER_TURN_STARVATION", c.GetIdentityPerTurnFromStarvation());
        describe("LOC_CULTURAL_IDENTITY_PER_TURN_TRADE_ROUTES", c.GetIdentityPerTurnFromTradeRoutes());
        describe("LOC_CULTURAL_IDENTITY_PER_TURN_MODIFIERS", modifiers + freeCities + cityStates);
    }
    if (Context::GetPlayer(original).IsAlive()) {
        auto value = c.GetIdentityPerTurnFromOriginalOwnership();
        if (owner != original) value = -value;
        if (detailed) describe("LOC_CULTURAL_IDENTITY_PER_TURN_ORIGINAL_OWNERSHIP", value);
        else modifiers += value;
    }
    if (Context::GetPlayer(previous).IsAlive()) {
        auto value = c.GetIdentityPerTurnFromOwnershipBeforeOccupation();
        if (owner != previous) value = -value;
        if (detailed) describe("LOC_CULTURAL_IDENTITY_PER_TURN_OWNERSHIP_BEFORE_OCCUPATION", value);
        else modifiers += value;
    }
    if (detailed) {
        describe("LOC_CULTURAL_IDENTITY_PER_TURN_NEARBY_OWNED_CITIES", c.GetIdentityPerTurnFromNearbyOwnedCities());
        describe("LOC_CULTURAL_IDENTITY_PER_TURN_NEARBY_FOREIGN_CITIES", -c.GetIdentityPerTurnFromNearbyForeignCities());
        describe("LOC_CULTURAL_IDENTITY_PER_TURN_NEARBY_OWNED_GOVERNORS", c.GetIdentityPerTurnFromNearbyOwnedGovernors());
        describe("LOC_CULTURAL_IDENTITY_PER_TURN_NEARBY_FOREIGN_GOVERNORS", c.GetIdentityPerTurnFromNearbyForeignGovernors());
        if (xp2) describe("LOC_CULTURAL_IDENTITY_NEARBY_GREAT_WORKS", works);
    } else {
        governor += c.GetIdentityPerTurnFromNearbyOwnedGovernors();
        governor -= c.GetIdentityPerTurnFromNearbyForeignGovernors();
        modifiers += c.GetIdentityPerTurnFromOwnership() + c.GetIdentityPerTurnFromOccupation();
        modifiers += c.GetIdentityPerTurnFromMartialLaw() + religion + c.GetIdentityPerTurnFromStarvation();
        modifiers += c.GetIdentityPerTurnFromTradeRoutes() + works;
        modifiers += c.GetIdentityPerTurnFromNearbyOwnedCities() - c.GetIdentityPerTurnFromNearbyForeignCities();
        append("PopulationPressure", pressure);
        append("Governors", governor);
        append("Happiness", happiness);
        append("Other", modifiers);
        append("CityStateBonus", cityStates);
        append("FreeCityBonus", freeCities);
    }
    return 1;
}

} // namespace GameCore::Cache::Lua
