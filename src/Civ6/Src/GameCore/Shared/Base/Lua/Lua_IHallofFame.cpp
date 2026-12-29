#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Summary.inl"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_ICity.h"
#include "Reconstruction/inc/GameCore/Lua/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayer.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IHallofFame.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Summary.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/Lua_MethodWrapper.inl"
#include "Civ6/Src/GameCore/Shared/Lua_StaticInstance.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Shared/GameSummary_NewRepository.parts/InternedString.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cc1560
GameCore::GameSummary::Instance * IHallofFame::EditInstance() {
    auto* game = GameCore::Context::Globals::GetGame();
    if (game) return &game->EditGameSummary();
    return nullptr;
}

// Linux XP2 RVA 0x2cc1580
const GameCore::GameSummary::Instance* IHallofFame::GetInstance() {
    auto* game = GameCore::Context::Globals::GetGame();
    return game ? &game->GetGameSummary() : nullptr;
}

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

// Linux XP2 RVA 0x2cc1760
int32 IHallofFame::lGetRulesetTypes(lua_State* L) {
    const auto& rulesets = EditInstance()->EditRepository().GetRulesetTypes();
    lua_createtable(L, rulesets.size(), 0);
    const int table = lua_gettop(L);
    lua_pushstring(L, "Type");
    const int typeKey = lua_gettop(L);
    lua_pushstring(L, "Kind");
    const int kindKey = lua_gettop(L);
    lua_pushstring(L, "Name");
    const int nameKey = lua_gettop(L);
    lua_pushstring(L, "Icon");
    const int iconKey = lua_gettop(L);
    int index = 1;
    for (const auto& entry : rulesets) {
        lua_createtable(L, 0, 4);
        lua_pushvalue(L, typeKey);
        lua_pushstring(L, entry.Type.c_str());
        lua_rawset(L, -3);
        lua_pushvalue(L, kindKey);
        lua_pushstring(L, entry.Kind.c_str());
        lua_rawset(L, -3);
        lua_pushvalue(L, nameKey);
        lua_pushstring(L, entry.Name.c_str());
        lua_rawset(L, -3);
        lua_pushvalue(L, iconKey);
        lua_pushstring(L, entry.Icon.c_str());
        lua_rawset(L, -3);
        lua_rawseti(L, table, index++);
    }
    lua_settop(L, table);
    return 1;
}

// Linux XP2 RVA 0x2cc1960
int32 IHallofFame::lSetRulesetType(lua_State* L) {
    const char* type = luaL_checklstring(L, 1, nullptr);
    const char* kind = luaL_checklstring(L, 2, nullptr);
    const char* name = luaL_checklstring(L, 3, nullptr);
    const char* icon = luaL_optlstring(L, 4, nullptr, nullptr);
    EditInstance()->GetRepository().AddRulesetType(type, kind, name, icon);
    return 0;
}

// Linux XP2 RVA 0x2cc19f0
int32 IHallofFame::lCreateObject(lua_State * L) {
    const char * type = luaL_checklstring(L, 1, nullptr);
    const int owner = luaL_optinteger(L, 2, -1);
    const char * name = luaL_optlstring(L, 3, nullptr, nullptr);
    const int plotIndex = luaL_optinteger(L, 4, -1);
    const char * extraData = luaL_optlstring(L, 5, nullptr, nullptr);
    const char * icon = luaL_optlstring(L, 6, nullptr, nullptr);
    const int objectId = EditInstance()->GetRepository().CreateObject(type, static_cast<GameCore::PlayerTypes>(owner), name, GameCore::Player::ComponentID(), plotIndex, extraData, icon);
    lua_pushinteger(L, objectId);
    return 1;
}

// Linux XP2 RVA 0x2cc1ae0
int32 IHallofFame::lGetObjects(lua_State * L) {
    const char * type = luaL_checklstring(L, 1, nullptr);
    const auto & objects = EditInstance()->EditRepository().GetObjects();
    lua_createtable(L, objects.size(), 0);
    const int table = lua_gettop(L);
    lua_pushstring(L, "ObjectId");
    const int objectIdKey = lua_gettop(L);
    lua_pushstring(L, "Type");
    const int typeKey = lua_gettop(L);
    lua_pushstring(L, "PlayerId");
    const int playerIdKey = lua_gettop(L);
    lua_pushstring(L, "Name");
    const int nameKey = lua_gettop(L);
    lua_pushstring(L, "Id");
    const int idKey = lua_gettop(L);
    lua_pushstring(L, "PlotIndex");
    const int plotIndexKey = lua_gettop(L);
    lua_pushstring(L, "ExtraData");
    const int extraDataKey = lua_gettop(L);
    lua_pushstring(L, "Icon");
    const int iconKey = lua_gettop(L);
    int index = 1;
    for (const auto & object : objects) {
        if (object.Type.matches(type) || type == nullptr) {
            lua_createtable(L, 0, 7);
            lua_pushvalue(L, objectIdKey);
            lua_pushinteger(L, object.Id);
            lua_rawset(L, -3);
            lua_pushvalue(L, typeKey);
            lua_pushstring(L, object.Type.c_str());
            lua_rawset(L, -3);
            if (object.OwnerPlayer != static_cast<GameCore::PlayerTypes>(-1)) {
                lua_pushvalue(L, playerIdKey);
                lua_pushinteger(L, static_cast<int>(object.OwnerPlayer));
                lua_rawset(L, -3);
            }
            if (!object.Name.empty()) {
                lua_pushvalue(L, nameKey);
                lua_pushstring(L, object.Name.c_str());
                lua_rawset(L, -3);
            }
            lua_pushvalue(L, idKey);
            lua_pushinteger(L, object.ComponentId.GetID());
            lua_rawset(L, -3);
            if (object.PlotIndex != -1) {
                lua_pushvalue(L, plotIndexKey);
                lua_pushinteger(L, object.PlotIndex);
                lua_rawset(L, -3);
            }
            if (!object.ExtraData.empty()) {
                lua_pushvalue(L, extraDataKey);
                lua_pushstring(L, object.ExtraData.c_str());
                lua_rawset(L, -3);
            }
            if (!object.Icon.empty()) {
                lua_pushvalue(L, iconKey);
                lua_pushstring(L, object.Icon.c_str());
                lua_rawset(L, -3);
            }
            lua_rawseti(L, table, index);
            ++index;
        }
    }
    lua_settop(L, table);
    return 1;
}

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

// Linux XP2 RVA 0x2cc1f70
int32 IHallofFame::lFindDataPoint(lua_State * L) {
    const int count = lua_gettop(L);
    const char * name = luaL_checklstring(L, 1, nullptr);
    int objectId = 0;
    const char * type = nullptr;
    if (count >= 3) {
        objectId = luaL_checkinteger(L, 2);
        type = luaL_checklstring(L, 3, nullptr);
    } else if (count == 2) {
        switch (lua_type(L, 2)) {
        case LUA_TNUMBER: objectId = lua_tointeger(L, 2); break;
        case LUA_TSTRING: type = lua_tostring(L, 2); break;
        default: luaL_argerror(L, 2, "Expected objectId or type."); break;
        }
    }
    if (type && strlen(type) == 0) type = nullptr;
    auto result = EditInstance()->GetRepository().FindDataPoint(name, objectId, type);
    if (result.IsValid()) {
        lua_pushinteger(L, result.Get().first);
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cc2090
int32 IHallofFame::lGetOrCreateDataPoint(lua_State * L) {
    const int count = lua_gettop(L);
    const char * name = luaL_checklstring(L, 1, nullptr);
    int objectId = 0;
    const char * type = nullptr;
    if (count >= 3) {
        objectId = luaL_checkinteger(L, 2);
        type = luaL_checklstring(L, 3, nullptr);
    } else if (count == 2) {
        switch (lua_type(L, 2)) {
        case LUA_TNUMBER: objectId = lua_tointeger(L, 2); break;
        case LUA_TSTRING: type = lua_tostring(L, 2); break;
        default: luaL_argerror(L, 2, "Expected objectId or type."); break;
        }
    }
    if (type && strlen(type) == 0) type = nullptr;
    if (name) {
        auto result = EditInstance()->GetRepository().GetOrCreateDataPoint(name, objectId, type);
        lua_pushinteger(L, result.first);
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cc21a0
int32 IHallofFame::lGetDataPoints(lua_State * L) {
    const int count = lua_gettop(L);
    int objectId = 0;
    const char * type = nullptr;
    if (count >= 2) {
        objectId = luaL_checkinteger(L, 1);
        type = luaL_checklstring(L, 2, nullptr);
    } else if (count == 1) {
        switch (lua_type(L, 1)) {
        case LUA_TNUMBER: objectId = lua_tointeger(L, 1); break;
        case LUA_TSTRING: type = lua_tostring(L, 1); break;
        default: luaL_argerror(L, 1, "Expected objectId or type."); break;
        }
    }
    if (type && strlen(type) == 0) type = nullptr;
    const auto & entries = EditInstance()->GetRepository().GetDataPoints();
    lua_createtable(L, entries.size(), 0);
    int index = 1;
    for (auto it = entries.begin(); it != entries.end(); ++it) {
        if (it->IsValid()) {
            const auto & entry = it->Get();
            if (objectId != 0 && entry.ObjectId == objectId) {
                if (type == nullptr || entry.ValueType.matches(type)) {
                    lua_pushinteger(L, static_cast<int>(std::distance(entries.begin(), it)));
                    lua_rawseti(L, -2, index);
                    ++index;
                }
            }
        }
    }
    return 1;
}

// Linux XP2 RVA 0x2cc23b0
int32 IHallofFame::lSetDataPoint(lua_State * L) {
    const int count = lua_gettop(L);
    const char * name = luaL_checklstring(L, 1, nullptr);
    int objectId = 0;
    const char * type = nullptr;
    int valueIndex = 4;
    if (count >= 3) {
        objectId = luaL_checkinteger(L, 2);
        type = luaL_checklstring(L, 3, nullptr);
    } else if (count == 2) {
        valueIndex = 3;
        switch (lua_type(L, 2)) {
        case LUA_TNUMBER: objectId = lua_tointeger(L, 2); break;
        case LUA_TSTRING: type = lua_tostring(L, 2); break;
        default: luaL_argerror(L, 2, "Expected objectId or type."); break;
        }
    }
    if (lua_type(L, valueIndex) != LUA_TTABLE)
        return luaL_argerror(L, valueIndex, "Expected value as a table.");
    GameCore::Optional<int> valueNumeric;
    const char * valueString = nullptr;
    int valueObjectId = 0;
    lua_getfield(L, valueIndex, "ValueNumeric");
    if (lua_isnumber(L, -1)) valueNumeric = lua_tointeger(L, -1);
    lua_pop(L, 1);
    lua_getfield(L, valueIndex, "ValueString");
    if (lua_isstring(L, -1)) valueString = lua_tostring(L, -1);
    lua_pop(L, 1);
    lua_getfield(L, valueIndex, "ValueObjectId");
    if (lua_isnumber(L, -1)) valueObjectId = lua_tointeger(L, -1);
    lua_pop(L, 1);
    if (type && strlen(type) == 0) type = nullptr;
    if (name) {
        auto& repository = EditInstance()->GetRepository();
        auto* dataPoint = repository.GetOrCreateDataPoint(name, objectId, type).second;
        if (valueNumeric.IsValid()) dataPoint->ValueNumeric = valueNumeric;
        if (valueObjectId != 0) dataPoint->ValueObjectId = valueObjectId;
        if (valueString) dataPoint->ValueString = repository.PoolString(valueString);
        lua_pushboolean(L, true);
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cc2640
int32 IHallofFame::lUpdateDataPoint(lua_State * L) {
    const int lookupId = luaL_checkinteger(L, 1);
    if (lua_type(L, 2) == LUA_TTABLE) {
        GameCore::Optional<int> valueNumeric;
        const char * valueString = nullptr;
        int valueObjectId = 0;
        lua_getfield(L, 2, "ValueNumeric");
        if (lua_isnumber(L, -1)) valueNumeric = lua_tointeger(L, -1);
        lua_pop(L, 1);
        lua_getfield(L, 2, "ValueString");
        if (lua_isstring(L, -1)) valueString = lua_tostring(L, -1);
        lua_pop(L, 1);
        lua_getfield(L, 2, "ValueObjectId");
        if (lua_isnumber(L, -1)) valueObjectId = lua_tointeger(L, -1);
        lua_pop(L, 1);
        auto & repository = EditInstance()->GetRepository();
        auto * dataPoint = repository.GetDataPoint(lookupId);
        if (dataPoint) {
            if (valueNumeric.IsValid()) dataPoint->ValueNumeric = valueNumeric;
            if (valueObjectId != 0) dataPoint->ValueObjectId = valueObjectId;
            if (valueString) dataPoint->ValueString = repository.PoolString(valueString);
            lua_pushboolean(L, true);
            return 1;
        }
        return 0;
    }
    return luaL_argerror(L, 2, "Expected value as a table.");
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

// Linux XP2 RVA 0x2cc2990
int32 IHallofFame::lFindDataSet(lua_State * L) {
    const int count = lua_gettop(L);
    const char * name = luaL_checklstring(L, 1, nullptr);
    int objectId = 0;
    const char * type = nullptr;
    if (count >= 3) {
        objectId = luaL_checkinteger(L, 2);
        type = luaL_checklstring(L, 3, nullptr);
    } else if (count == 2) {
        switch (lua_type(L, 2)) {
        case LUA_TNUMBER: objectId = lua_tointeger(L, 2); break;
        case LUA_TSTRING: type = lua_tostring(L, 2); break;
        default: luaL_argerror(L, 2, "Expected objectId or type."); break;
        }
    }
    if (type && strlen(type) == 0) type = nullptr;
    auto result = EditInstance()->GetRepository().FindDataSet(name, objectId, type);
    if (result.IsValid()) {
        lua_pushinteger(L, result.Get().first);
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cc2ab0
int32 IHallofFame::lGetOrCreateDataSet(lua_State * L) {
    const int count = lua_gettop(L);
    const char * name = luaL_checklstring(L, 1, nullptr);
    int objectId = 0;
    const char * type = nullptr;
    if (count >= 3) {
        objectId = luaL_checkinteger(L, 2);
        type = luaL_checklstring(L, 3, nullptr);
    } else if (count == 2) {
        switch (lua_type(L, 2)) {
        case LUA_TNUMBER: objectId = lua_tointeger(L, 2); break;
        case LUA_TSTRING: type = lua_tostring(L, 2); break;
        default: luaL_argerror(L, 2, "Expected objectId or type."); break;
        }
    }
    if (type && strlen(type) == 0) type = nullptr;
    if (name) {
        auto result = EditInstance()->GetRepository().GetOrCreateDataSet(name, objectId, type);
        lua_pushinteger(L, result.first);
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cc2bc0
int32 IHallofFame::lGetDataSets(lua_State * L) {
    const int count = lua_gettop(L);
    int objectId = 0;
    const char * type = nullptr;
    if (count >= 2) {
        objectId = luaL_checkinteger(L, 1);
        type = luaL_checklstring(L, 2, nullptr);
    } else if (count == 1) {
        switch (lua_type(L, 1)) {
        case LUA_TNUMBER: objectId = lua_tointeger(L, 1); break;
        case LUA_TSTRING: type = lua_tostring(L, 1); break;
        default: luaL_argerror(L, 1, "Expected objectId or type."); break;
        }
    }
    if (type && strlen(type) == 0) type = nullptr;
    const auto & entries = EditInstance()->GetRepository().GetDataSets();
    lua_createtable(L, entries.size(), 0);
    int index = 1;
    for (auto it = entries.begin(); it != entries.end(); ++it) {
        if (it->IsValid()) {
            const auto & entry = it->Get();
            if (objectId != 0 && entry.ObjectId == objectId) {
                if (type == nullptr || entry.Type.matches(type)) {
                    lua_pushinteger(L, static_cast<int>(std::distance(entries.begin(), it)));
                    lua_rawseti(L, -2, index);
                    ++index;
                }
            }
        }
    }
    return 1;
}

// Linux XP2 RVA 0x2cc2dd0
int32 IHallofFame::lGetDataSetValue(lua_State * L) {
    const int id = luaL_checkinteger(L, 1);
    const int x = luaL_checkinteger(L, 2);
    int y = 0;
    auto* dataSet = EditInstance()->GetRepository().GetDataSet(id);
    if (dataSet && dataSet->GetValue(x, y)) {
        lua_pushinteger(L, y);
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cc2e50
int32 IHallofFame::lGetLastDataSetValue(lua_State* L) {
    const int id = luaL_checkinteger(L, 1);
    auto* data = EditInstance()->GetRepository().GetDataSet(id);
    if (data && data->Values.size() > 0) {
        auto last = data->Values.rbegin();
        lua_pushinteger(L, last->first);
        lua_pushinteger(L, last->second);
        return 2;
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

// Linux XP2 RVA 0x2cc2fe0
int32 IHallofFame::lLookupDataSet(lua_State* L) {
    const int id = luaL_checkinteger(L, 1);
    auto* data = EditInstance()->GetRepository().GetDataSet(id);
    if (!data) return 0;
    lua_createtable(L, data->Values.size(), 3);
    const int table = lua_gettop(L);
    lua_pushstring(L, data->Id.c_str());
    lua_setfield(L, table, "DataSet");
    if (data->ObjectId != 0) {
        lua_pushinteger(L, data->ObjectId);
        lua_setfield(L, table, "ObjectId");
    }
    if (!data->Type.empty()) {
        lua_pushstring(L, data->Type.c_str());
        lua_setfield(L, table, "Type");
    }
    lua_pushstring(L, "X");
    const int xKey = lua_gettop(L);
    lua_pushstring(L, "Y");
    const int yKey = lua_gettop(L);
    int index = 1;
    for (const auto& point : data->Values) {
        lua_createtable(L, 0, 2);
        lua_pushvalue(L, xKey);
        lua_pushinteger(L, point.first);
        lua_rawset(L, -3);
        lua_pushvalue(L, yKey);
        lua_pushinteger(L, point.second);
        lua_rawset(L, -3);
        lua_rawseti(L, table, index++);
    }
    lua_pop(L, 2);
    return 1;
}

} // namespace GameCore::Lua
