#include "Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Lua_ICityCulturalIdentity.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/Lua/Lua_Types.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include "CivTech/SDKSources/HavokScript/source/lua.h"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "Civ6/Src/GameCore/Shared/XP1/Cache/Cache_Lua_ICityCulturalIdentity.h"

namespace GameCore::Cache::Lua::XP2 {

// Linux XP2 RVA 0x280fc00
void ICityCulturalIdentity::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_GAME_FILE(R"(Shared\XP2\Cache\XP2_Cache_Lua_ICityCulturalIdentity.cpp)", "Shared/XP2/Cache/XP2_Cache_Lua_ICityCulturalIdentity.cpp"),
            24, 51, 0) ICityCulturalIdentity());
    }
}

// Linux XP2 RVA 0x280fc70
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

} // namespace GameCore::Cache::Lua::XP2

namespace GameCore::Cache::Lua::XP2 {

// Linux XP2 RVA 0x280ff20
int32 ICityCulturalIdentity::lGetIdentitySourcesBreakdown(lua_State* L) {
    Cache::City::CulturalIdentity* pkInstance = GetInstance(L, 1, true);
    lua_createtable(L, 5, 0);
    ::Lua::Table returnTable(L, -1);
    int iCurrentLuaTableIndex = 1;

    FixedPoint xPopulationPressure(0);
    FixedPoint xGovernors(0);
    FixedPoint xHappiness(0);
    FixedPoint xMisc(0);
    FixedPoint xCityStateBonus(0);
    FixedPoint xFreeCityBonus(0);
    PlayerTypes eCurrentOwner = pkInstance->GetCity()->GetOwner();
    PlayerTypes eOriginalOwner = pkInstance->GetCity()->GetOriginalOwner();
    PlayerTypes eOwnerBeforeOccupation = pkInstance->GetCity()->GetOwnerBeforeOccupation();
    const Cache::Player::Instance& kOriginalOwner = Cache::Context::GetPlayer(eOriginalOwner);
    const Cache::Player::Instance& kOwnerBeforeOccupation = Cache::Context::GetPlayer(eOwnerBeforeOccupation);

    xPopulationPressure = pkInstance->GetLoyaltyPerTurnFromIdentityPressureRatio();
    xGovernors += pkInstance->GetIdentityPerTurnFromGovernor();
    xMisc += pkInstance->GetIdentityPerTurnFromOwnership();
    xMisc += pkInstance->GetIdentityPerTurnFromOccupation();
    xMisc += pkInstance->GetIdentityPerTurnFromMartialLaw();
    xHappiness += pkInstance->GetIdentityPerTurnFromHappiness();
    xMisc += pkInstance->GetIdentityPerTurnFromReligion();
    xMisc += pkInstance->GetIdentityPerTurnFromStarvation();
    xMisc += pkInstance->GetIdentityPerTurnFromTradeRoutes();
    xMisc += pkInstance->GetIdentityPerTurnFromInfluenceTokens();
    xMisc += pkInstance->GetIdentityPerTurnFromModifiers();
    if (kOriginalOwner.IsAlive()) {
        xMisc += (eCurrentOwner == eOriginalOwner) ? pkInstance->GetIdentityPerTurnFromOriginalOwnership() : -pkInstance->GetIdentityPerTurnFromOriginalOwnership();
    }
    if (kOwnerBeforeOccupation.IsAlive()) {
        xMisc += (eCurrentOwner == eOwnerBeforeOccupation) ? pkInstance->GetIdentityPerTurnFromOwnershipBeforeOccupation() : -pkInstance->GetIdentityPerTurnFromOwnershipBeforeOccupation();
    }
    xFreeCityBonus += pkInstance->GetIdentityPerTurnFromFreeCities();
    xCityStateBonus += pkInstance->GetIdentityPerTurnFromCityStates();
    xMisc += pkInstance->GetIdentityPerTurnFromNearbyOwnedCities();
    xGovernors += pkInstance->GetIdentityPerTurnFromNearbyOwnedGovernors();
    xMisc -= pkInstance->GetIdentityPerTurnFromNearbyForeignCities();
    xGovernors -= pkInstance->GetIdentityPerTurnFromNearbyForeignGovernors();
    xMisc -= pkInstance->GetIdentityPerTurnFromNearbyForeignGreatWorks();
    xMisc += pkInstance->GetIdentityPerTurnFromNearbyOwnedGreatWorks();

    {
        lua_createtable(L, 0, 1);
        ::Lua::Table innerTable(L, -1);
        innerTable["PopulationPressure"] = xPopulationPressure.AsFloat();
        returnTable.SetField(iCurrentLuaTableIndex++, innerTable);
        lua_pop(L, 1);
    }
    {
        lua_createtable(L, 0, 1);
        ::Lua::Table innerTable(L, -1);
        innerTable["Governors"] = xGovernors.AsFloat();
        returnTable.SetField(iCurrentLuaTableIndex++, innerTable);
        lua_pop(L, 1);
    }
    {
        lua_createtable(L, 0, 1);
        ::Lua::Table innerTable(L, -1);
        innerTable["Happiness"] = xHappiness.AsFloat();
        returnTable.SetField(iCurrentLuaTableIndex++, innerTable);
        lua_pop(L, 1);
    }
    {
        lua_createtable(L, 0, 1);
        ::Lua::Table innerTable(L, -1);
        innerTable["Other"] = xMisc.AsFloat();
        returnTable.SetField(iCurrentLuaTableIndex++, innerTable);
        lua_pop(L, 1);
    }
    if (xCityStateBonus != FixedPoint(0)) {
        lua_createtable(L, 0, 1);
        ::Lua::Table innerTable(L, -1);
        innerTable["CityStateBonus"] = xCityStateBonus.AsFloat();
        returnTable.SetField(iCurrentLuaTableIndex++, innerTable);
        lua_pop(L, 1);
    }
    if (xFreeCityBonus != FixedPoint(0)) {
        lua_createtable(L, 0, 1);
        ::Lua::Table innerTable(L, -1);
        innerTable["FreeCityBonus"] = xFreeCityBonus.AsFloat();
        returnTable.SetField(iCurrentLuaTableIndex++, innerTable);
        lua_pop(L, 1);
    }

    return 1;
}

// Linux XP2 RVA 0x2810830
int32 ICityCulturalIdentity::lGetIdentitySourcesDetailedBreakdown(lua_State* L) {
    Cache::City::CulturalIdentity* pkInstance = GetInstance(L, 1, true);
    lua_createtable(L, 17, 0);
    ::Lua::Table returnTable(L, -1);
    int iCurrentLuaTableIndex = 1;
    PlayerTypes eCurrentOwner = pkInstance->GetCity()->GetOwner();
    PlayerTypes eOriginalOwner = pkInstance->GetCity()->GetOriginalOwner();
    PlayerTypes eOwnerBeforeOccupation = pkInstance->GetCity()->GetOwnerBeforeOccupation();
    const Cache::Player::Instance& kOriginalOwner = Cache::Context::GetPlayer(eOriginalOwner);
    const Cache::Player::Instance& kOwnerBeforeOccupation = Cache::Context::GetPlayer(eOwnerBeforeOccupation);

    if (pkInstance->IsAlwaysFullyLoyal()) {
        {
            FixedPoint xIdentityPerTurn = pkInstance->GetMaxLoyalty();
            lua_createtable(L, 0, 1);
            ::Lua::Table innerTable(L, -1);
            Localization::String s = Localization::Lookup("LOC_CULTURAL_IDENTITY_PER_TURN_ALWAYS_LOYAL");
            ::String::Basic sText(s.toUTF8());
            innerTable[sText.c_str()] = xIdentityPerTurn.AsFloat();
            returnTable.SetField(iCurrentLuaTableIndex++, innerTable);
            lua_pop(L, 1);
        }
    } else {
        {
            FixedPoint xIdentityPerTurn = pkInstance->GetLoyaltyPerTurnFromIdentityPressureRatio();
            lua_createtable(L, 0, 1);
            ::Lua::Table innerTable(L, -1);
            Localization::String s = Localization::Lookup("LOC_CULTURAL_IDENTITY_PER_TURN_NEARBY_CITIZEN_PRESSURE");
            ::String::Basic sText(s.toUTF8());
            innerTable[sText.c_str()] = xIdentityPerTurn.AsFloat();
            returnTable.SetField(iCurrentLuaTableIndex++, innerTable);
            lua_pop(L, 1);
        }
        {
            FixedPoint xIdentityPerTurn = pkInstance->GetIdentityPerTurnFromGovernor();
            lua_createtable(L, 0, 1);
            ::Lua::Table innerTable(L, -1);
            Localization::String s = Localization::Lookup("LOC_CULTURAL_IDENTITY_PER_TURN_GOVERNOR");
            ::String::Basic sText(s.toUTF8());
            innerTable[sText.c_str()] = xIdentityPerTurn.AsFloat();
            returnTable.SetField(iCurrentLuaTableIndex++, innerTable);
            lua_pop(L, 1);
        }
        {
            FixedPoint xIdentityPerTurn = pkInstance->GetIdentityPerTurnFromOwnership();
            lua_createtable(L, 0, 1);
            ::Lua::Table innerTable(L, -1);
            Localization::String s = Localization::Lookup("LOC_CULTURAL_IDENTITY_PER_TURN_OWNERSHIP");
            ::String::Basic sText(s.toUTF8());
            innerTable[sText.c_str()] = xIdentityPerTurn.AsFloat();
            returnTable.SetField(iCurrentLuaTableIndex++, innerTable);
            lua_pop(L, 1);
        }
        {
            FixedPoint xIdentityPerTurn = pkInstance->GetIdentityPerTurnFromOccupation();
            lua_createtable(L, 0, 1);
            ::Lua::Table innerTable(L, -1);
            Localization::String s = Localization::Lookup("LOC_CULTURAL_IDENTITY_PER_TURN_OCCUPATION_XP2");
            ::String::Basic sText(s.toUTF8());
            innerTable[sText.c_str()] = xIdentityPerTurn.AsFloat();
            returnTable.SetField(iCurrentLuaTableIndex++, innerTable);
            lua_pop(L, 1);
        }
        {
            FixedPoint xIdentityPerTurn = pkInstance->GetIdentityPerTurnFromMartialLaw();
            lua_createtable(L, 0, 1);
            ::Lua::Table innerTable(L, -1);
            Localization::String s = Localization::Lookup("LOC_CULTURAL_IDENTITY_PER_TURN_MARTIAL_LAW");
            ::String::Basic sText(s.toUTF8());
            innerTable[sText.c_str()] = xIdentityPerTurn.AsFloat();
            returnTable.SetField(iCurrentLuaTableIndex++, innerTable);
            lua_pop(L, 1);
        }
        {
            FixedPoint xIdentityPerTurn = pkInstance->GetIdentityPerTurnFromHappiness();
            lua_createtable(L, 0, 1);
            ::Lua::Table innerTable(L, -1);
            Localization::String s = Localization::Lookup("LOC_CULTURAL_IDENTITY_PER_TURN_HAPPINESS");
            ::String::Basic sText(s.toUTF8());
            innerTable[sText.c_str()] = xIdentityPerTurn.AsFloat();
            returnTable.SetField(iCurrentLuaTableIndex++, innerTable);
            lua_pop(L, 1);
        }
        {
            FixedPoint xIdentityPerTurn = pkInstance->GetIdentityPerTurnFromReligion();
            lua_createtable(L, 0, 1);
            ::Lua::Table innerTable(L, -1);
            Localization::String s = (xIdentityPerTurn >= FixedPoint(0)) ? Localization::Lookup("LOC_CULTURAL_IDENTITY_PER_TURN_RELIGION_MATCHING_FOUNDED") :
                Localization::Lookup("LOC_CULTURAL_IDENTITY_PER_TURN_RELIGION_MISMATCHING_FOUNDED");
            ::String::Basic sText(s.toUTF8());
            innerTable[sText.c_str()] = xIdentityPerTurn.AsFloat();
            returnTable.SetField(iCurrentLuaTableIndex++, innerTable);
            lua_pop(L, 1);
        }
        {
            FixedPoint xIdentityPerTurn = pkInstance->GetIdentityPerTurnFromStarvation();
            lua_createtable(L, 0, 1);
            ::Lua::Table innerTable(L, -1);
            Localization::String s = Localization::Lookup("LOC_CULTURAL_IDENTITY_PER_TURN_STARVATION");
            ::String::Basic sText(s.toUTF8());
            innerTable[sText.c_str()] = xIdentityPerTurn.AsFloat();
            returnTable.SetField(iCurrentLuaTableIndex++, innerTable);
            lua_pop(L, 1);
        }
        {
            FixedPoint xIdentityPerTurn = pkInstance->GetIdentityPerTurnFromTradeRoutes();
            lua_createtable(L, 0, 1);
            ::Lua::Table innerTable(L, -1);
            Localization::String s = Localization::Lookup("LOC_CULTURAL_IDENTITY_PER_TURN_TRADE_ROUTES");
            ::String::Basic sText(s.toUTF8());
            innerTable[sText.c_str()] = xIdentityPerTurn.AsFloat();
            returnTable.SetField(iCurrentLuaTableIndex++, innerTable);
            lua_pop(L, 1);
        }
        {
            FixedPoint xIdentityPerTurn = pkInstance->GetIdentityPerTurnFromModifiers() + pkInstance->GetIdentityPerTurnFromInfluenceTokens() +
                pkInstance->GetIdentityPerTurnFromFreeCities() + pkInstance->GetIdentityPerTurnFromCityStates();
            lua_createtable(L, 0, 1);
            ::Lua::Table innerTable(L, -1);
            Localization::String s = Localization::Lookup("LOC_CULTURAL_IDENTITY_PER_TURN_MODIFIERS");
            ::String::Basic sText(s.toUTF8());
            innerTable[sText.c_str()] = xIdentityPerTurn.AsFloat();
            returnTable.SetField(iCurrentLuaTableIndex++, innerTable);
            lua_pop(L, 1);
        }
        if (kOriginalOwner.IsAlive()) {
            FixedPoint xIdentityPerTurn = (eCurrentOwner == eOriginalOwner) ? pkInstance->GetIdentityPerTurnFromOriginalOwnership() : -pkInstance->GetIdentityPerTurnFromOriginalOwnership();
            lua_createtable(L, 0, 1);
            ::Lua::Table innerTable(L, -1);
            Localization::String s = Localization::Lookup("LOC_CULTURAL_IDENTITY_PER_TURN_ORIGINAL_OWNERSHIP");
            ::String::Basic sText(s.toUTF8());
            innerTable[sText.c_str()] = xIdentityPerTurn.AsFloat();
            returnTable.SetField(iCurrentLuaTableIndex++, innerTable);
            lua_pop(L, 1);
        }
        if (kOwnerBeforeOccupation.IsAlive()) {
            FixedPoint xIdentityPerTurn = (eCurrentOwner == eOwnerBeforeOccupation) ? pkInstance->GetIdentityPerTurnFromOwnershipBeforeOccupation() : -pkInstance->GetIdentityPerTurnFromOwnershipBeforeOccupation();
            lua_createtable(L, 0, 1);
            ::Lua::Table innerTable(L, -1);
            Localization::String s = Localization::Lookup("LOC_CULTURAL_IDENTITY_PER_TURN_OWNERSHIP_BEFORE_OCCUPATION");
            ::String::Basic sText(s.toUTF8());
            innerTable[sText.c_str()] = xIdentityPerTurn.AsFloat();
            returnTable.SetField(iCurrentLuaTableIndex++, innerTable);
            lua_pop(L, 1);
        }
        {
            FixedPoint xIdentityPerTurn = pkInstance->GetIdentityPerTurnFromNearbyOwnedCities();
            lua_createtable(L, 0, 1);
            ::Lua::Table innerTable(L, -1);
            Localization::String s = Localization::Lookup("LOC_CULTURAL_IDENTITY_PER_TURN_NEARBY_OWNED_CITIES");
            ::String::Basic sText(s.toUTF8());
            innerTable[sText.c_str()] = xIdentityPerTurn.AsFloat();
            returnTable.SetField(iCurrentLuaTableIndex++, innerTable);
            lua_pop(L, 1);
        }
        {
            FixedPoint xIdentityPerTurn = -pkInstance->GetIdentityPerTurnFromNearbyForeignCities();
            lua_createtable(L, 0, 1);
            ::Lua::Table innerTable(L, -1);
            Localization::String s = Localization::Lookup("LOC_CULTURAL_IDENTITY_PER_TURN_NEARBY_FOREIGN_CITIES");
            ::String::Basic sText(s.toUTF8());
            innerTable[sText.c_str()] = xIdentityPerTurn.AsFloat();
            returnTable.SetField(iCurrentLuaTableIndex++, innerTable);
            lua_pop(L, 1);
        }
        {
            FixedPoint xIdentityPerTurn = pkInstance->GetIdentityPerTurnFromNearbyOwnedGovernors();
            lua_createtable(L, 0, 1);
            ::Lua::Table innerTable(L, -1);
            Localization::String s = Localization::Lookup("LOC_CULTURAL_IDENTITY_PER_TURN_NEARBY_OWNED_GOVERNORS");
            ::String::Basic sText(s.toUTF8());
            innerTable[sText.c_str()] = xIdentityPerTurn.AsFloat();
            returnTable.SetField(iCurrentLuaTableIndex++, innerTable);
            lua_pop(L, 1);
        }
        {
            FixedPoint xIdentityPerTurn = pkInstance->GetIdentityPerTurnFromNearbyForeignGovernors();
            lua_createtable(L, 0, 1);
            ::Lua::Table innerTable(L, -1);
            Localization::String s = Localization::Lookup("LOC_CULTURAL_IDENTITY_PER_TURN_NEARBY_FOREIGN_GOVERNORS");
            ::String::Basic sText(s.toUTF8());
            innerTable[sText.c_str()] = -1 * xIdentityPerTurn.AsFloat();
            returnTable.SetField(iCurrentLuaTableIndex++, innerTable);
            lua_pop(L, 1);
        }
        {
            FixedPoint xIdentityPerTurn = pkInstance->GetIdentityPerTurnFromNearbyOwnedGreatWorks() - pkInstance->GetIdentityPerTurnFromNearbyForeignGreatWorks();
            lua_createtable(L, 0, 1);
            ::Lua::Table innerTable(L, -1);
            Localization::String s = Localization::Lookup("LOC_CULTURAL_IDENTITY_NEARBY_GREAT_WORKS");
            ::String::Basic sText(s.toUTF8());
            innerTable[sText.c_str()] = xIdentityPerTurn.AsFloat();
            returnTable.SetField(iCurrentLuaTableIndex++, innerTable);
            lua_pop(L, 1);
        }
    }

    return 1;
}

} // namespace GameCore::Cache::Lua::XP2
