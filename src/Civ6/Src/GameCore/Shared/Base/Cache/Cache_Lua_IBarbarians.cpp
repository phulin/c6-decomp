#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IUnit.h"
#include "Reconstruction/inc/GameCore/Cache/Lua/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IBarbarians.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/Core/Cache/Cache_BarbarianTribe_Manager.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.inl"
#include "Civ6/Src/GameCore/Core/Cache/Cache_BarbarianTribe_Manager.inl"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IBarbarians.inl"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x276f060
void IBarbarians::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetTribeIndexAtLocation, 0, "lGetTribeIndexAtLocation", 0);
    lua_setfield(L, t, "GetTribeIndexAtLocation");
    hks_pushnamedcclosure(L, lGetTribeType, 0, "lGetTribeType", 0);
    lua_setfield(L, t, "GetTribeType");
    hks_pushnamedcclosure(L, lGetTribeNameType, 0, "lGetTribeNameType", 0);
    lua_setfield(L, t, "GetTribeNameType");
    hks_pushnamedcclosure(L, lGetTribeCampLocation, 0, "lGetTribeCampLocation", 0);
    lua_setfield(L, t, "GetTribeCampLocation");
    hks_pushnamedcclosure(L, lGetTribeConversionPointsRequired, 0, "lGetTribeConversionPointsRequired", 0);
    lua_setfield(L, t, "GetTribeConversionPointsRequired");
    hks_pushnamedcclosure(L, lGetTribeConversionPoints, 0, "lGetTribeConversionPoints", 0);
    lua_setfield(L, t, "GetTribeConversionPoints");
    hks_pushnamedcclosure(L, lGetTribeConversionPercent, 0, "lGetTribeConversionPercent", 0);
    lua_setfield(L, t, "GetTribeConversionPercent");
    hks_pushnamedcclosure(L, lGetTribeConversionDisabledHelp, 0, "lGetTribeConversionDisabledHelp", 0);
    lua_setfield(L, t, "GetTribeConversionDisabledHelp");
    hks_pushnamedcclosure(L, lGetTribeBribeTurnsRemaining, 0, "lGetTribeBribeTurnsRemaining", 0);
    lua_setfield(L, t, "GetTribeBribeTurnsRemaining");
    hks_pushnamedcclosure(L, lGetTribeInciteTargetPlayer, 0, "lGetTribeInciteTargetPlayer", 0);
    lua_setfield(L, t, "GetTribeInciteTargetPlayer");
    hks_pushnamedcclosure(L, lGetTribeInciteSourcePlayer, 0, "lGetTribeInciteSourcePlayer", 0);
    lua_setfield(L, t, "GetTribeInciteSourcePlayer");
    hks_pushnamedcclosure(L, lGetTribeInciteCost, 0, "lGetTribeInciteCost", 0);
    lua_setfield(L, t, "GetTribeInciteCost");
    hks_pushnamedcclosure(L, lGetTribeInciteTargets, 0, "lGetTribeInciteTargets", 0);
    lua_setfield(L, t, "GetTribeInciteTargets");
    hks_pushnamedcclosure(L, lGetTribeRansomUnit, 0, "lGetTribeRansomUnit", 0);
    lua_setfield(L, t, "GetTribeRansomUnit");
    hks_pushnamedcclosure(L, lIsClanExcludeUnitType, 0, "lIsClanExcludeUnitType", 0);
    lua_setfield(L, t, "IsClanExcludeUnitType");
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x276f310
int32 IBarbarians::lGetTribeCampLocation(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    auto tribeCampLocation = instance->GetTribeCampLocation(lua_tointeger(L, 2));
    lua_pushinteger(L, tribeCampLocation.x);
    lua_pushinteger(L, tribeCampLocation.y);
    return 2;
}

// Linux XP2 RVA 0x276f370
int32 IBarbarians::lGetTribeConversionDisabledHelp(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    auto tribeConversionDisabledHelp = instance->GetTribeConversionDisabledHelp(lua_tointeger(L, 2));
    if (!tribeConversionDisabledHelp.IsEmpty()) {
        lua_pushstring(L, tribeConversionDisabledHelp.toUTF8());
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x276f400
int32 IBarbarians::lGetTribeInciteTargets(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
#ifdef _MSC_VER
    const int tribeIndex = lua_tointeger(L, 2);
    auto player = GameCore::PlayerTypes::NO_PLAYER;
    if (!lua_isnil(L, 3)) player = static_cast<GameCore::PlayerTypes>(lua_tointeger(L, 3));
    const auto targets = instance->GetTribeInciteTargets(tribeIndex, player);
    lua_createtable(L, targets.size(), 0);
    int i = 1;
    const auto end = targets.end();
    for (auto it = targets.begin(); it != end; ++it) {
        lua_pushinteger(L, static_cast<int>(*it));
        lua_rawseti(L, -2, i++);
    }
#else
    auto tribeInciteTargets = instance->GetTribeInciteTargets(lua_tointeger(L, 2), static_cast<GameCore::PlayerTypes>((lua_isnil(L, 3) == 0 ? lua_tointeger(L, 3) : -1)));
    lua_createtable(L, tribeInciteTargets.size(), 0);
    auto* begin2 = tribeInciteTargets.begin();
    auto* end2 = tribeInciteTargets.end();
    int i2 = 1;
    GameCore::PlayerTypes * it2 = begin2;
    while (end2 != it2) {
        lua_pushinteger(L, static_cast<int>(*it2));
        lua_rawseti(L, -2, i2);
        ++i2;
        ++it2;
    }
#endif
    return 1;
}

// Linux XP2 RVA 0x276f500
int32 IBarbarians::lGetTribeRansomUnit(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
#ifdef _MSC_VER
    const int tribeIndex = lua_tointeger(L, 2);
    auto* tribeRansomUnit = instance->GetTribeRansomUnit(tribeIndex, static_cast<GameCore::PlayerTypes>(lua_tointeger(L, 3)));
#else
    auto* tribeRansomUnit = instance->GetTribeRansomUnit(lua_tointeger(L, 2), static_cast<GameCore::PlayerTypes>(lua_tointeger(L, 3)));
#endif
    if (tribeRansomUnit) {
        GameCore::Cache::Lua::IUnit::Push(L, const_cast<GameCore::Cache::Unit::Instance *>(tribeRansomUnit));
        return 1;
    }
    return 0;
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x276f5f0
int32 IBarbarians::lGetTribeBribeTurnsRemaining(lua_State * L) {
    return BasicLuaMethod<int, int, GameCore::PlayerTypes>(L, &GameCore::Cache::Barbarian::Manager::GetTribeBribeTurnsRemaining);
}

// Linux XP2 RVA 0x276f5e0
int32 IBarbarians::lGetTribeConversionPercent(lua_State * L) {
    return BasicLuaMethod<int, int>(L, &GameCore::Cache::Barbarian::Manager::GetTribeConversionPercent);
}

// Linux XP2 RVA 0x276f5d0
int32 IBarbarians::lGetTribeConversionPoints(lua_State * L) {
    return BasicLuaMethod<int, int>(L, &GameCore::Cache::Barbarian::Manager::GetTribeConversionPoints);
}

// Linux XP2 RVA 0x276f5c0
int32 IBarbarians::lGetTribeConversionPointsRequired(lua_State * L) {
    return BasicLuaMethod<int, int>(L, &GameCore::Cache::Barbarian::Manager::GetTribeConversionPointsRequired);
}

// Linux XP2 RVA 0x276f620
int32 IBarbarians::lGetTribeInciteCost(lua_State * L) {
    return BasicLuaMethod<int, int, GameCore::PlayerTypes, GameCore::PlayerTypes>(L, &GameCore::Cache::Barbarian::Manager::GetTribeInciteCost);
}

// Linux XP2 RVA 0x276f610
int32 IBarbarians::lGetTribeInciteSourcePlayer(lua_State * L) {
    return BasicLuaMethod<GameCore::PlayerTypes, int>(L, &GameCore::Cache::Barbarian::Manager::GetTribeInciteSourcePlayer);
}

// Linux XP2 RVA 0x276f600
int32 IBarbarians::lGetTribeInciteTargetPlayer(lua_State * L) {
    return BasicLuaMethod<GameCore::PlayerTypes, int>(L, &GameCore::Cache::Barbarian::Manager::GetTribeInciteTargetPlayer);
}

// Linux XP2 RVA 0x276f590
int32 IBarbarians::lGetTribeIndexAtLocation(lua_State * L) {
    return BasicLuaMethod<int, int, int>(L, &GameCore::Cache::Barbarian::Manager::GetTribeIndexAtLocation);
}

// Linux XP2 RVA 0x276f5b0
int32 IBarbarians::lGetTribeNameType(lua_State * L) {
    return BasicLuaMethod<GameCore::BarbarianNameTypes, int>(L, &GameCore::Cache::Barbarian::Manager::GetTribeNameType);
}

// Linux XP2 RVA 0x276f5a0
int32 IBarbarians::lGetTribeType(lua_State * L) {
    return BasicLuaMethod<GameCore::BarbarianTribeTypes, int>(L, &GameCore::Cache::Barbarian::Manager::GetTribeType);
}

// Linux XP2 RVA 0x276f630
int32 IBarbarians::lIsClanExcludeUnitType(lua_State * L) {
    return BasicLuaMethod<bool, GameCore::UnitTypes>(L, &GameCore::Cache::Barbarian::Manager::IsClanExcludeUnitType);
}

} // namespace GameCore::Cache::Lua
