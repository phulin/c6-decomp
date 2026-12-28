#include "auto/GameCore/Game/Instance.inl"
#include "auto/GameCore/GameSummary/Instance.inl"
#include "GameCore/Optional.hpp"
#include "auto/GameCore/Player/Manager.inl"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/Lua/ICity.hpp"
#include "GameCore/Lua/Functions.hpp"
#include "GameCore/Lua/IPlayer.hpp"
#include "GameCore/Lua/IHallofFame.hpp"
#include "GameCore/GameSummary/Instance.hpp"
#include "lua_State.hpp"
#include "au/GameCore/Lua/IHallofFame.cpp.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cc15a0
void IHallofFame::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lGetRulesetTypes, "GetRulesetTypes");
    RegisterMethod(L, lSetRulesetType, "SetRulesetType");
    RegisterMethod(L, lCreateObject, "CreateObject");
    RegisterMethod(L, lGetObjects, "GetObjects");
    RegisterMethod(L, lGetCityObject, "GetCityObject");
    RegisterMethod(L, lGetPlayerObject, "GetPlayerObject");
    RegisterMethod(L, lFindDataPoint, "FindDataPoint");
    RegisterMethod(L, lGetOrCreateDataPoint, "GetOrCreateDataPoint");
    RegisterMethod(L, lGetDataPoints, "GetDataPoints");
    RegisterMethod(L, lSetDataPoint, "SetDataPoint");
    RegisterMethod(L, lUpdateDataPoint, "UpdateDataPoint");
    RegisterMethod(L, lLookupDataPoint, "LookupDataPoint");
    RegisterMethod(L, lFindDataSet, "FindDataSet");
    RegisterMethod(L, lGetOrCreateDataSet, "GetOrCreateDataSet");
    RegisterMethod(L, lGetDataSets, "GetDataSets");
    RegisterMethod(L, lGetDataSetValue, "GetDataSetValue");
    RegisterMethod(L, lGetLastDataSetValue, "GetLastDataSetValue");
    RegisterMethod(L, lSetDataSetValue, "SetDataSetValue");
    RegisterMethod(L, lAdjustDataSetValue, "AdjustDataSetValue");
    RegisterMethod(L, lLookupDataSet, "LookupDataSet");
}



} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cc2f50
int32 IHallofFame::lAdjustDataSetValue(lua_State * L) {
    const auto value = luaL_checkinteger(L, 1);
    const auto value2 = luaL_checkinteger(L, 2);
    const auto value3 = luaL_checkinteger(L, 3);
    auto& repository = EditInstance()->GetRepository();
    auto* dataSet = repository.GetDataSet(value);
    if (dataSet) {
        lua_pushinteger(L, dataSet->AdjustValue(value2, value3));
        return 1;
    }
    return 0;
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cc1e60
int32 IHallofFame::lGetCityObject(lua_State * L) {
    auto* instance = EditInstance();
    const auto value = lua_gettop(L);
    if (value != 1) {
        if (value == 2) {
            const auto value2 = luaL_checkinteger(L, 1);
            const auto value3 = luaL_checkinteger(L, 2);
            auto& playerManager = GameCore::Context::Globals::GetPlayerManager();
            auto* validPlayer = playerManager.GetValidPlayer(static_cast<GameCore::PlayerTypes>(value2));
            if (validPlayer) {
                auto& cities = validPlayer->GetCities();
                auto* value4 = cities.Find(value3);
                if (!value4) return 0;
                const auto cityObjectId = instance->GetCityObjectId(*value4);
                if (cityObjectId != 0) {
                    lua_pushinteger(L, cityObjectId);
                    return 1;
                }
                return 0;
            }
            return 0;
        }
        return 0;
    }
    auto* instance2 = GameCore::Lua::ICity::GetInstance(L, 1, true);
    if (instance2) {
        const auto cityObjectId2 = instance->GetCityObjectId(*instance2);
        if (cityObjectId2 != 0) {
            lua_pushinteger(L, cityObjectId2);
            return 1;
        }
        return 0;
    }
    return 0;
}

// Linux XP2 RVA 0x2cc2dd0
int32 IHallofFame::lGetDataSetValue(lua_State * L) {
    const auto value2 = luaL_checkinteger(L, 1);
    const auto value3 = luaL_checkinteger(L, 2);
    auto& repository = EditInstance()->GetRepository();
    auto* dataSet = repository.GetDataSet(value2);
    if (dataSet) {
        int value4 = 0;
        if (dataSet->GetValue(value3, value4)) {
            lua_pushinteger(L, value4);
            return 1;
        }
        return 0;
    }
    return 0;
}

// Linux XP2 RVA 0x2cc1f20
int32 IHallofFame::lGetPlayerObject(lua_State * L) {
    const auto playerID = GameCore::Lua::IPlayer::GetPlayerID(L, 1);
    auto* instance = EditInstance();
    if (playerID != static_cast<GameCore::PlayerTypes>(-1)) {
        const auto playerObjectId = instance->GetPlayerObjectId(playerID);
        if (playerObjectId != 0) {
            lua_pushinteger(L, playerObjectId);
            return 1;
        }
        return 0;
    }
    return 0;
}

// Linux XP2 RVA 0x2cc2810
int32 IHallofFame::lLookupDataPoint(lua_State * L) {
    const auto value = luaL_checkinteger(L, 1);
    auto& repository = EditInstance()->GetRepository();
    auto* dataPoint = repository.GetDataPoint(value);
    if (dataPoint) {
        lua_createtable(L, 0, 6);
        lua_pushstring(L, dataPoint->Id.c_str());
        lua_setfield(L, -2, "DataPoint");
        if (dataPoint->ObjectId != 0) {
            lua_pushinteger(L, dataPoint->ObjectId);
            lua_setfield(L, -2, "ObjectId");
        }
        if (!dataPoint->ValueType.empty()) {
            lua_pushstring(L, dataPoint->ValueType.c_str());
            lua_setfield(L, -2, "Type");
        }
        if (dataPoint->ValueNumeric.IsValid()) {
            lua_pushinteger(L, dataPoint->ValueNumeric.Get());
            lua_setfield(L, -2, "ValueNumeric");
        }
        if (!dataPoint->ValueString.empty()) {
            lua_pushstring(L, dataPoint->ValueString.c_str());
            lua_setfield(L, -2, "ValueString");
        }
        if (dataPoint->ValueObjectId != 0) {
            lua_pushinteger(L, dataPoint->ValueObjectId);
            lua_setfield(L, -2, "ValueObjectId");
            return 1;
        }
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cc2ee0
int32 IHallofFame::lSetDataSetValue(lua_State * L) {
    const auto value = luaL_checkinteger(L, 1);
    const auto value2 = luaL_checkinteger(L, 2);
    const auto value3 = luaL_checkinteger(L, 3);
    auto& repository = EditInstance()->GetRepository();
    auto* dataSet = repository.GetDataSet(value);
    if (dataSet) {
        dataSet->SetValue(value2, value3);
        return 0;
    }
    return 0;
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cc1560
GameCore::GameSummary::Instance * IHallofFame::EditInstance() {
    auto* game = GameCore::Context::Globals::GetGame();
    if (game) return &game->EditGameSummary();
    return nullptr;
}

} // namespace GameCore::Lua
