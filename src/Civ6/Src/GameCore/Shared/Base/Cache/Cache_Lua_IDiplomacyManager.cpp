#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"

#include "Civ6/Src/GameCore/Shared/Utilities.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Diplomacy_Types.h"

#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.h"

#include "CivTech/Libs/String/Common/String_Buffer.h"

#include "CivTech/Libs/String/Common/String_Base.h"

#include "CivTech/Libs/String/Common/String_Encoding.h"

#include "CivTech/Libs/Localization/include/Localization.h"

#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IDiplomacyManager.h"

#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Diplomacy_Manager.h"

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"

#include "CivTech/SDKSources/HavokScript/source/lua.h"

#include "Civ6/Src/GameCore/Shared/Lua_StaticVirtualInstance.h"

#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Session.h"

#include "CivTech/Libs/DataVariant/Data_Variant.h"

#include "CivTech/Libs/Lua/Lua_DataVariantSupport.h"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2780890
void IDiplomacyManager::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_GAME_FILE(R"(Shared\Base\Cache\Cache_Lua_IDiplomacyManager.cpp)", "Shared/Base/Cache/Cache_Lua_IDiplomacyManager.cpp"),
            30, 51, 0) IDiplomacyManager());
    }
    RegisterMethods(L);
}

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

// Linux XP2 RVA 0x2780a60
int32 IDiplomacyManager::lGetKeyName(lua_State * L) {
    lua_pushstring(L, GameCore::Cache::Diplomacy::Manager::GetKeyName(lua_tointeger(L, 1)));
    return 1;
}

// Linux XP2 RVA 0x2780ca0
int32 IDiplomacyManager::lFindReasonAgendaTextKey(lua_State * L) {
    const auto value = lua_tointeger(L, 1);
    const auto value2 = lua_tointeger(L, 2);
    const auto value3 = lua_tointeger(L, 3);
    const auto value4 = lua_tointeger(L, 4);
    String::Buffer<256u, (String::Encoding)0> buffer;
    auto reasonAgendaTextKey = GameCore::Cache::Diplomacy::Manager::FindReasonAgendaTextKey(static_cast<GameCore::PlayerTypes>(value), static_cast<GameCore::PlayerTypes>(value2), static_cast<GameCore::Diplomacy::AI::AiReasonTypes::Type>(value3), value4);
    if (!reasonAgendaTextKey.IsEmpty()) {
        buffer = reasonAgendaTextKey.toUTF8();
        lua_pushstring(L, buffer.c_str());
    } else {
        lua_pushstring(L, nullptr);
    }
    return 1;
}

// Linux XP2 RVA 0x2780db0
int32 IDiplomacyManager::lRequestSession(lua_State * L) {
    const auto eFromPlayer = static_cast<GameCore::PlayerTypes>(lua_tointeger(L, 1));
    const auto eToPlayer = static_cast<GameCore::PlayerTypes>(lua_tointeger(L, 2));
    GameCore::Diplomacy::Statement::Types::Type eType = static_cast<GameCore::Diplomacy::Statement::Types::Type>(-1);
    if (lua_isnumber(L, 3)) {
        eType = static_cast<GameCore::Diplomacy::Statement::Types::Type>(lua_tointeger(L, 3));
    } else if (lua_isstring(L, 3)) {
        const char* pszString = lua_tostring(L, 3);
        eType = static_cast<GameCore::Diplomacy::Statement::Types::Type>(GameCore::Utilities::MakeHash(pszString));
    }
    const bool bResult = GameCore::Cache::Diplomacy::Manager::RequestSession(eFromPlayer, eToPlayer, eType, nullptr);
    lua_pushboolean(L, bResult);
    return 1;
}

// Linux XP2 RVA 0x2780eb0
int32 IDiplomacyManager::lAddResponse(lua_State * L) {
    const auto sessionID = static_cast<uint>(lua_tointeger(L, 1));
    const auto ePlayer = static_cast<GameCore::PlayerTypes>(lua_tointeger(L, 2));
    uint uiResponseKey = static_cast<uint>(0);
    if (lua_isnumber(L, 3)) {
        uiResponseKey = static_cast<uint>(lua_tointeger(L, 3));
    } else if (lua_isstring(L, 3)) {
        const char* pszString = lua_tostring(L, 3);
        uiResponseKey = static_cast<uint>(GameCore::Utilities::MakeHash(pszString));
    }
    const bool bResult = GameCore::Cache::Diplomacy::Manager::AddResponse(sessionID, ePlayer, uiResponseKey, nullptr);
    lua_pushboolean(L, bResult);
    return 1;
}

// Linux XP2 RVA 0x2780f40
int32 IDiplomacyManager::lAddStatement(lua_State * L) {
    const auto sessionID = static_cast<uint>(lua_tointeger(L, 1));
    const auto ePlayer = static_cast<GameCore::PlayerTypes>(lua_tointeger(L, 2));
    GameCore::Diplomacy::Statement::Types::Type eStatementType = static_cast<GameCore::Diplomacy::Statement::Types::Type>(-1);
    if (lua_isnumber(L, 3)) {
        eStatementType = static_cast<GameCore::Diplomacy::Statement::Types::Type>(lua_tointeger(L, 3));
    } else if (lua_isstring(L, 3)) {
        const char* pszString = lua_tostring(L, 3);
        eStatementType = static_cast<GameCore::Diplomacy::Statement::Types::Type>(GameCore::Utilities::MakeHash(pszString));
    }
    const bool bResult = GameCore::Cache::Diplomacy::Manager::AddStatement(sessionID, ePlayer, eStatementType, nullptr);
    lua_pushboolean(L, bResult);
    return 1;
}

// Linux XP2 RVA 0x2780e40
int32 IDiplomacyManager::lAddCommand(lua_State * L) {
    const uint sessionID = lua_tointeger(L, 1);
    const auto eCommand = static_cast<GameCore::Diplomacy::Session::CommandTypes::Type>(lua_tointeger(L, 2));
    GameCore::PlayerTypes eFromPlayer = GameCore::PlayerTypes::NO_PLAYER;
    if (lua_gettop(L) >= 3) {
        eFromPlayer = static_cast<GameCore::PlayerTypes>(lua_tointeger(L, 3));
    }
    const bool bResult = GameCore::Cache::Diplomacy::Manager::AddCommand(sessionID, eCommand, eFromPlayer, nullptr);
    lua_pushboolean(L, bResult);
    return 1;
}

// Linux XP2 RVA 0x2780fd0
int32 IDiplomacyManager::lCloseSession(lua_State * L) {
    const bool closed = GameCore::Cache::Diplomacy::Manager::CloseSession(lua_tointeger(L, 1));
    lua_pushboolean(L, closed);
    return 1;
}

// Linux XP2 RVA 0x2781220
int32 IDiplomacyManager::lFindOpenSessionID(lua_State * L) {
    if (lua_gettop(L) >= 2) {
        const auto eFromPlayer = static_cast<GameCore::PlayerTypes>(lua_tointeger(L, 1));
        const auto eToPlayer = static_cast<GameCore::PlayerTypes>(lua_tointeger(L, 2));
        const auto id = GameCore::Cache::Diplomacy::Manager::FindOpenSessionID(eFromPlayer, eToPlayer);
        if (id != static_cast<GameCore::Diplomacy::SessionID>(-1)) {
            lua_pushinteger(L, static_cast<int>(id));
            return 1;
        }
    }
    return 0;
}

// Linux XP2 RVA 0x2781380
int32 IDiplomacyManager::lHasQueuedSession(lua_State * L) {
    lua_pushboolean(L, GameCore::Cache::Diplomacy::Manager::HasQueuedSession(static_cast<GameCore::PlayerTypes>(lua_tointeger(L, 1))));
    return 1;
}

// Linux XP2 RVA 0x27813b0
int32 IDiplomacyManager::lIsSessionIDOpen(lua_State * L) {
    lua_pushboolean(L, GameCore::Cache::Diplomacy::Manager::FindOpenSession(lua_tointeger(L, 1)) != nullptr);
    return 1;
}

int32 IDiplomacyManager::lFindTextKey(lua_State* L) {
    const auto* key = lua_tostring(L, 1);
    const auto player = static_cast<PlayerTypes>(lua_tointeger(L, 2));
    const auto mood = static_cast<GameCore::Diplomacy::MoodTypes::Type>(lua_tointeger(L, 3));
    const auto other = static_cast<PlayerTypes>(lua_tointeger(L, 4));
    ::String::Buffer<256, ::String::ASCII> buffer;
    Diplomacy::Manager::FindTextKey(buffer.GetBufferWriter(), buffer.GetBufferSize(), key, player, mood, other);
    lua_pushstring(L, buffer.c_str());
    return 1;
}

int32 IDiplomacyManager::lFindReasonTextKey(lua_State* L) {
    const auto* key = lua_tostring(L, 1);
    const auto player = static_cast<PlayerTypes>(lua_tointeger(L, 2));
    const auto reason = static_cast<GameCore::Diplomacy::AI::AiReasonTypes::Type>(lua_tointeger(L, 3));
    const auto detail = static_cast<IDType>(lua_tointeger(L, 4));
    ::String::Buffer<256, ::String::ASCII> buffer;
    const bool found = Diplomacy::Manager::FindReasonTextKey(buffer.GetBufferWriter(), buffer.GetBufferSize(),
                                                           key, player, reason, detail);
    lua_pushstring(L, found ? buffer.c_str() : nullptr);
    return 1;
}

int32 IDiplomacyManager::lGetSessionInfo(lua_State* L) {
    const auto id = static_cast<GameCore::Diplomacy::SessionID>(lua_tointeger(L, 1));
    auto* session = Diplomacy::Manager::FindOpenSession(id);
    if (!session) session = Diplomacy::Manager::FindClosedSession(id);
    if (!session) return 0;
    lua_createtable(L, 0, 2);
    lua_pushliteral(L, "FromPlayer");
    lua_pushinteger(L, static_cast<int>(session->GetFromPlayer()));
    lua_rawset(L, -3);
    lua_pushliteral(L, "ToPlayer");
    lua_pushinteger(L, static_cast<int>(session->GetToPlayer()));
    lua_rawset(L, -3);
    return 1;
}

// Linux XP2 RVA 0x2781000
int32 IDiplomacyManager::lSendAction(lua_State* L) {
    PlayerTypes eFromPlayer = static_cast<PlayerTypes>(lua_tointeger(L, 1));
    PlayerTypes eToPlayer = static_cast<PlayerTypes>(lua_tointeger(L, 2));

    GameCore::Diplomacy::Action::Types::Type eActionType = static_cast<GameCore::Diplomacy::Action::Types::Type>(-1);
    if (lua_isnumber(L, 3)) {
        eActionType = static_cast<GameCore::Diplomacy::Action::Types::Type>(lua_tointeger(L, 3));
    } else {
        if (lua_isstring(L, 3)) {
            const char* pszString = lua_tostring(L, 3);
            eActionType = static_cast<GameCore::Diplomacy::Action::Types::Type>(Utilities::MakeHash(pszString));
        }
    }

    ::Data::TypedVariantMap kParams;
    if (lua_gettop(L) >= 4) {
        ::Lua::Details::TableToTypedVariantMap(L, 4, &kParams);
    }

    bool bResult = Diplomacy::Manager::SendAction(eFromPlayer, eToPlayer, eActionType, &kParams);

    lua_pushboolean(L, bResult);
    return 1;
}

// Linux XP2 RVA 0x27810e0
int32 IDiplomacyManager::lTestAction(lua_State* L) {
    PlayerTypes eFromPlayer = static_cast<PlayerTypes>(lua_tointeger(L, 1));
    PlayerTypes eToPlayer = static_cast<PlayerTypes>(lua_tointeger(L, 2));

    GameCore::Diplomacy::Action::Types::Type eActionType = static_cast<GameCore::Diplomacy::Action::Types::Type>(-1);
    if (lua_isnumber(L, 3)) {
        eActionType = static_cast<GameCore::Diplomacy::Action::Types::Type>(lua_tointeger(L, 3));
    } else {
        if (lua_isstring(L, 3)) {
            const char* pszString = lua_tostring(L, 3);
            eActionType = static_cast<GameCore::Diplomacy::Action::Types::Type>(Utilities::MakeHash(pszString));
        }
    }

    ::Data::TypedVariantMap kParams;
    if (lua_gettop(L) >= 4) {
        ::Lua::Details::TableToTypedVariantMap(L, 4, &kParams);
    }

    ::Data::TypedVariantMap kResults;
    bool bResult = Diplomacy::Manager::TestAction(eFromPlayer, eToPlayer, eActionType, &kParams, &kResults);

    lua_pushboolean(L, bResult);
    GameCore::Context::Globals::GetScriptSystem()->PushDataVariantMapOrNil(L, kResults, true);
    return 2;
}

} // namespace GameCore::Cache::Lua
