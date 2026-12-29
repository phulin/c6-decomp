#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDValue.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_CityCulturalIdentity_Reflection.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_CulturalIdentity.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Instance.inl"
#include "CivTech/Libs/Lua/Lua_Types.parts/Table.inl"
#include "CivTech/Libs/Lua/Lua_Types.h"
#include "Reconstruction/inc/GameCore/Cache/Context/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/XP1/Cache/Cache_Lua_ICityCulturalIdentity.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_CulturalIdentity.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP1/Cache/Cache_Lua_ICityCulturalIdentity.inl"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2776a90
void ICityCulturalIdentity::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_XP1_CACHE("Cache_Lua_ICityCulturalIdentity.cpp"),
            31, 51, 0) ICityCulturalIdentity());
    }
}

// Linux XP2 RVA 0x2776b10
void ICityCulturalIdentity::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetLoyalty, 0, "lGetLoyalty", 0);
    lua_setfield(L, t, "GetLoyalty");
    hks_pushnamedcclosure(L, lGetMaxLoyalty, 0, "lGetMaxLoyalty", 0);
    lua_setfield(L, t, "GetMaxLoyalty");
    hks_pushnamedcclosure(L, lGetLoyaltyPerTurn, 0, "lGetLoyaltyPerTurn", 0);
    lua_setfield(L, t, "GetLoyaltyPerTurn");
    hks_pushnamedcclosure(L, lGetLoyaltyPerTurnFromIdentityPressureRatio, 0, "lGetLoyaltyPerTurnFromIdentityPressureRatio", 0);
    lua_setfield(L, t, "GetLoyaltyPerTurnFromIdentityPressureRatio");
    hks_pushnamedcclosure(L, lGetLoyaltyPerTurnStatus, 0, "lGetLoyaltyPerTurnStatus", 0);
    lua_setfield(L, t, "GetLoyaltyPerTurnStatus");
    hks_pushnamedcclosure(L, lGetPlayerIdentitiesInCity, 0, "lGetPlayerIdentitiesInCity", 0);
    lua_setfield(L, t, "GetPlayerIdentitiesInCity");
    hks_pushnamedcclosure(L, lGetCityIdentityPressures, 0, "lGetCityIdentityPressures", 0);
    lua_setfield(L, t, "GetCityIdentityPressures");
    hks_pushnamedcclosure(L, lGetGovernorIdentityPressures, 0, "lGetGovernorIdentityPressures", 0);
    lua_setfield(L, t, "GetGovernorIdentityPressures");
    hks_pushnamedcclosure(L, lGetIdentitySourcesBreakdown, 0, "lGetIdentitySourcesBreakdown", 0);
    lua_setfield(L, t, "GetIdentitySourcesBreakdown");
    hks_pushnamedcclosure(L, lGetIdentitySourcesDetailedBreakdown, 0, "lGetIdentitySourcesDetailedBreakdown", 0);
    lua_setfield(L, t, "GetIdentitySourcesDetailedBreakdown");
    hks_pushnamedcclosure(L, lGetPotentialTransferPlayer, 0, "lGetPotentialTransferPlayer", 0);
    lua_setfield(L, t, "GetPotentialTransferPlayer");
    hks_pushnamedcclosure(L, lGetConversionOutcome, 0, "lGetConversionOutcome", 0);
    lua_setfield(L, t, "GetConversionOutcome");
    hks_pushnamedcclosure(L, lGetTurnsToConversion, 0, "lGetTurnsToConversion", 0);
    lua_setfield(L, t, "GetTurnsToConversion");
    hks_pushnamedcclosure(L, lIsAlwaysFullyLoyal, 0, "lIsAlwaysFullyLoyal", 0);
    lua_setfield(L, t, "IsAlwaysFullyLoyal");
    hks_pushnamedcclosure(L, lGetLoyaltyLevel, 0, "lGetLoyaltyLevel", 0);
    lua_setfield(L, t, "GetLoyaltyLevel");
}

// Linux XP2 RVA 0x2776f50
int32 ICityCulturalIdentity::lGetCityIdentityPressures(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    lua_createtable(L, instance->GetCityIdentityPressures().size(), 0);
    auto& cityIdentityPressures = instance->GetCityIdentityPressures();
    auto* begin2 = cityIdentityPressures.begin();
    auto* end2 = cityIdentityPressures.end();
    int i2 = 1;
    GameCore::CityCulturalIdentity::Reflection::CityIdentityPressure * it2 = const_cast<GameCore::CityCulturalIdentity::Reflection::CityIdentityPressure *>(begin2);
    while (it2 != end2) {
        lua_createtable(L, 0, 7);
        lua_pushinteger(L, static_cast<int>(it2->kCityID.GetOwner()));
        lua_setfield(L, -2, "CityOwner");
        lua_pushinteger(L, it2->kCityID.GetID());
        lua_setfield(L, -2, "CityID");
        lua_pushnumber(L, static_cast<double>(it2->xIdentityPressureTotal.AsFloat()));
        lua_setfield(L, -2, "IdentityPressureTotal");
        lua_pushnumber(L, static_cast<double>(it2->xIdentityPressureFromOwnership.AsFloat()));
        lua_setfield(L, -2, "IdentityPressureFromOwnership");
        lua_pushnumber(L, static_cast<double>(it2->xIdentityPressureFromPopulation.AsFloat()));
        lua_setfield(L, -2, "IdentityPressureFromPopulation");
        lua_pushnumber(L, static_cast<double>(it2->xIdentityPressureFromAges.AsFloat()));
        lua_setfield(L, -2, "IdentityPressureFromAges");
        lua_pushnumber(L, static_cast<double>(it2->xIdentityPressureFromModifiers.AsFloat()));
        lua_setfield(L, -2, "IdentityPressureFromModifiers");
        lua_rawseti(L, -2, i2);
        ++i2;
        ++it2;
    }
    return 1;
}

// Linux XP2 RVA 0x2777130
int32 ICityCulturalIdentity::lGetGovernorIdentityPressures(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    lua_createtable(L, instance->GetGovernorIdentityPressures().size(), 0);
    auto& governorIdentityPressures = instance->GetGovernorIdentityPressures();
    auto* begin2 = governorIdentityPressures.begin();
    auto* end2 = governorIdentityPressures.end();
    int i2 = 1;
    GameCore::CityCulturalIdentity::Reflection::GovernorIdentityPressure * it2 = const_cast<GameCore::CityCulturalIdentity::Reflection::GovernorIdentityPressure *>(begin2);
    while (it2 != end2) {
        lua_createtable(L, 0, 4);
        lua_pushinteger(L, static_cast<int>(it2->kCityID.GetOwner()));
        lua_setfield(L, -2, "CityOwner");
        lua_pushinteger(L, it2->kCityID.GetID());
        lua_setfield(L, -2, "CityID");
        lua_pushinteger(L, static_cast<int>(it2->eGovernorOwner));
        lua_setfield(L, -2, "GovernorOwner");
        lua_pushnumber(L, static_cast<double>(it2->xIdentityPressureFromGovernor.AsFloat()));
        lua_setfield(L, -2, "IdentityPressureFromGovernor");
        lua_rawseti(L, -2, i2);
        ++i2;
        ++it2;
    }
    return 1;
}

// Linux XP2 RVA 0x2776e10
int32 ICityCulturalIdentity::lGetPlayerIdentitiesInCity(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    lua_createtable(L, instance->GetPlayerIdentitiesInCity().size(), 0);
    auto& playerIdentitiesInCity = instance->GetPlayerIdentitiesInCity();
    auto* begin2 = playerIdentitiesInCity.begin();
    auto* end2 = playerIdentitiesInCity.end();
    int i2 = 1;
    GameCore::CityCulturalIdentity::Reflection::PlayerIdentityPresence * it2 = const_cast<GameCore::CityCulturalIdentity::Reflection::PlayerIdentityPresence *>(begin2);
    while (it2 != end2) {
        lua_createtable(L, 0, 3);
        lua_pushinteger(L, static_cast<int>(it2->ePlayer));
        lua_setfield(L, -2, "Player");
        lua_pushnumber(L, static_cast<double>(it2->xIdentityTotal.AsFloat()));
        lua_setfield(L, -2, "IdentityTotal");
        lua_pushnumber(L, static_cast<double>(it2->xIdentityPerTurn.AsFloat()));
        lua_setfield(L, -2, "IdentityPerTurn");
        lua_rawseti(L, -2, i2);
        ++i2;
        ++it2;
    }
    return 1;
}

// Linux XP2 RVA 0x2776dc0
int32 ICityCulturalIdentity::lGetLoyaltyPerTurnStatus(lua_State * L) {
    const auto outcome = GetInstance(L, 1, true)->GetConversionOutcome();
    if (outcome == static_cast<GameCore::IdentityConversionOutcome>(1)) {
        lua_pushstring(L, "LOC_LOYALTY_PER_TURN_STATUS_LOSING");
    } else if (outcome == static_cast<GameCore::IdentityConversionOutcome>(2)) {
        lua_pushstring(L, "LOC_LOYALTY_PER_TURN_STATUS_GAINING");
    } else {
        lua_pushstring(L, "LOC_LOYALTY_PER_TURN_STATUS_STABLE");
    }
    return 1;
}

} // namespace GameCore::Cache::Lua

#ifdef _MSC_VER
#include "Host/Windows/Identity.inl"
namespace GameCore::Cache::Lua {

int32 ICityCulturalIdentity::lGetIdentitySourcesBreakdown(lua_State* L) {
    return IdentitySources(L, *GetInstance(L, 1, true), false, false);
}

int32 ICityCulturalIdentity::lGetIdentitySourcesDetailedBreakdown(lua_State* L) {
    return IdentitySources(L, *GetInstance(L, 1, true), true, false);
}

} // namespace GameCore::Cache::Lua
#endif

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2776b00
void ICityCulturalIdentity::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
