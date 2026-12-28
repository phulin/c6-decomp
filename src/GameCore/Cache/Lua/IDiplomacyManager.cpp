#include "auto/GameCore/Utilities/Functions.inl"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Diplomacy/Statement/Types/Type.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Diplomacy/Session/CommandTypes/Type.hpp"
#include "GameCore/Diplomacy/Session/Functions.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/Diplomacy/SessionID.hpp"
#include "String/Buffer.hpp"
#include "String/Functions.hpp"
#include "String/Encoding.hpp"
#include "GameCore/Diplomacy/AI/AiReasonTypes/Type.hpp"
#include "Localization/String.hpp"
#include "GameCore/Cache/Lua/IDiplomacyManager.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Diplomacy/Manager.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/StaticVirtualInstance.inl"
#include "au/GameCore/Cache/Lua/IDiplomacyManager.cpp.h"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2780910
void IDiplomacyManager::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lGetKeyName, "GetKeyName");
    RegisterMethod(L, lFindTextKey, "FindTextKey");
    RegisterMethod(L, lFindReasonTextKey, "FindReasonTextKey");
    RegisterMethod(L, lFindReasonAgendaTextKey, "FindReasonAgendaTextKey");
    RegisterMethod(L, lRequestSession, "RequestSession");
    RegisterMethod(L, lAddCommand, "AddCommand");
    RegisterMethod(L, lAddResponse, "AddResponse");
    RegisterMethod(L, lAddStatement, "AddStatement");
    RegisterMethod(L, lCloseSession, "CloseSession");
    RegisterMethod(L, lSendAction, "SendAction");
    RegisterMethod(L, lTestAction, "TestAction");
    RegisterMethod(L, lFindOpenSessionID, "FindOpenSessionID");
    RegisterMethod(L, lGetSessionInfo, "GetSessionInfo");
    RegisterMethod(L, lHasQueuedSession, "HasQueuedSession");
    RegisterMethod(L, lIsSessionIDOpen, "IsSessionIDOpen");
}

// Linux XP2 RVA 0x2780890
void IDiplomacyManager::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IDiplomacyManager.cpp",
            30, 51, 0) IDiplomacyManager());
    }
    RegisterMethods(L);
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2780fd0
int32 IDiplomacyManager::lCloseSession(lua_State * L) {
    lua_pushboolean(L, GameCore::Cache::Diplomacy::Manager::CloseSession(lua_tointeger(L, 1)));
    return 1;
}

// Linux XP2 RVA 0x2780a60
int32 IDiplomacyManager::lGetKeyName(lua_State * L) {
    lua_pushstring(L, GameCore::Cache::Diplomacy::Manager::GetKeyName(lua_tointeger(L, 1)));
    return 1;
}

// Linux XP2 RVA 0x2781380
int32 IDiplomacyManager::lHasQueuedSession(lua_State * L) {
    lua_pushboolean(L, GameCore::Cache::Diplomacy::Manager::HasQueuedSession(static_cast<GameCore::PlayerTypes>(lua_tointeger(L, 1))));
    return 1;
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2780e40
int32 IDiplomacyManager::lAddCommand(lua_State * L) {
    lua_pushboolean(L, GameCore::Cache::Diplomacy::Manager::AddCommand(lua_tointeger(L, 1), static_cast<GameCore::Diplomacy::Session::CommandTypes::Type>(lua_tointeger(L, 2)), static_cast<GameCore::PlayerTypes>((lua_gettop(L) >= 3 ? lua_tointeger(L, 3) : -1)), nullptr));
    return 1;
}

// Linux XP2 RVA 0x2780eb0
int32 IDiplomacyManager::lAddResponse(lua_State * L) {
    HksInteger result;
    const auto value = lua_tointeger(L, 1);
    const auto value2 = lua_tointeger(L, 2);
    if (lua_isnumber(L, 3) != 0) {
        result = lua_tointeger(L, 3);
    } else {
        result = (lua_isstring(L, 3) != 0 ? GameCore::Utilities::MakeHash(lua_tostring(L, 3)) : 0);
    }
    lua_pushboolean(L, GameCore::Cache::Diplomacy::Manager::AddResponse(value, static_cast<GameCore::PlayerTypes>(value2), result, nullptr));
    return 1;
}

// Linux XP2 RVA 0x2780f40
int32 IDiplomacyManager::lAddStatement(lua_State * L) {
    HksInteger result;
    const auto value = lua_tointeger(L, 1);
    const auto value2 = lua_tointeger(L, 2);
    if (lua_isnumber(L, 3) != 0) {
        result = lua_tointeger(L, 3);
    } else {
        result = (lua_isstring(L, 3) != 0 ? GameCore::Utilities::MakeHash(lua_tostring(L, 3)) : 0xffffffff);
    }
    lua_pushboolean(L, GameCore::Cache::Diplomacy::Manager::AddStatement(value, static_cast<GameCore::PlayerTypes>(value2), static_cast<GameCore::Diplomacy::Statement::Types::Type>(result), nullptr));
    return 1;
}

// Linux XP2 RVA 0x2781220
int32 IDiplomacyManager::lFindOpenSessionID(lua_State * L) {
    if (lua_gettop(L) >= 2) {
        const auto openSessionID = GameCore::Cache::Diplomacy::Manager::FindOpenSessionID(static_cast<GameCore::PlayerTypes>(lua_tointeger(L, 1)), static_cast<GameCore::PlayerTypes>(lua_tointeger(L, 2)));
        if (openSessionID != static_cast<GameCore::Diplomacy::SessionID>(-1)) {
            lua_pushinteger(L, static_cast<int>(openSessionID));
            return 1;
        }
        return 0;
    }
    return 0;
}

// Linux XP2 RVA 0x2780ca0
int32 IDiplomacyManager::lFindReasonAgendaTextKey(lua_State * L) {
    const auto value = lua_tointeger(L, 1);
    const auto value2 = lua_tointeger(L, 2);
    const auto value3 = lua_tointeger(L, 3);
    const auto value4 = lua_tointeger(L, 4);
    String::Buffer<256u, (String::Encoding)0> buffer;
    auto reasonAgendaTextKey = GameCore::Cache::Diplomacy::Manager::FindReasonAgendaTextKey(static_cast<GameCore::PlayerTypes>(value), static_cast<GameCore::PlayerTypes>(value2), static_cast<GameCore::Diplomacy::AI::AiReasonTypes::Type>(value3), value4);
    if (reasonAgendaTextKey.IsEmpty()) {
        lua_pushstring(L, nullptr);
        return 1;
    }
    buffer = reasonAgendaTextKey.toUTF8();
    lua_pushstring(L, buffer.c_str());
    return 1;
}

// Linux XP2 RVA 0x2780db0
int32 IDiplomacyManager::lRequestSession(lua_State * L) {
    HksInteger result;
    const auto value = lua_tointeger(L, 1);
    const auto value2 = lua_tointeger(L, 2);
    if (lua_isnumber(L, 3) != 0) {
        result = lua_tointeger(L, 3);
    } else {
        result = (lua_isstring(L, 3) != 0 ? GameCore::Utilities::MakeHash(lua_tostring(L, 3)) : 0xffffffff);
    }
    lua_pushboolean(L, GameCore::Cache::Diplomacy::Manager::RequestSession(static_cast<GameCore::PlayerTypes>(value), static_cast<GameCore::PlayerTypes>(value2), static_cast<GameCore::Diplomacy::Statement::Types::Type>(result), nullptr));
    return 1;
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27813b0
int32 IDiplomacyManager::lIsSessionIDOpen(lua_State * L) {
    lua_pushboolean(L, GameCore::Cache::Diplomacy::Manager::FindOpenSession(lua_tointeger(L, 1)) != nullptr);
    return 1;
}

} // namespace GameCore::Cache::Lua
