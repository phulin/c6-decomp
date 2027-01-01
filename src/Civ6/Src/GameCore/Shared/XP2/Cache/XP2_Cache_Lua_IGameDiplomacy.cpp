#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Lua_IGameDiplomacy.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include "CivTech/SDKSources/HavokScript/source/lua.h"
#include "CivTech/Libs/Lua/Lua_Types.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IGameDiplomacy.h"

namespace GameCore::Cache::Lua::XP2 {

// Linux XP2 RVA 0x28129b0
void IGameDiplomacy::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_GAME_FILE(R"(Shared\XP2\Cache\XP2_Cache_Lua_IGameDiplomacy.cpp)", "Shared/XP2/Cache/XP2_Cache_Lua_IGameDiplomacy.cpp"),
            18, 51, 0) IGameDiplomacy());
    }
}

// Linux XP2 RVA 0x2812a20
void IGameDiplomacy::PushMethods(lua_State* L, int t) {
    GameCore::Cache::Lua::XP1::IGameDiplomacy::PushMethods(L, t);
    hks_pushnamedcclosure(L, lGetGrievanceLogEntries, 0, "lGetGrievanceLogEntries", 0);
    lua_setfield(L, t, "GetGrievanceLogEntries");
    hks_pushnamedcclosure(L, lGetGrievanceChangePerTurn, 0, "lGetGrievanceChangePerTurn", 0);
    lua_setfield(L, t, "GetGrievanceChangePerTurn");
    hks_pushnamedcclosure(L, lGetGrievanceChangeTooltip, 0, "lGetGrievanceChangeTooltip", 0);
    lua_setfield(L, t, "GetGrievanceChangeTooltip");
}

// Linux XP2 RVA 0x2812e30
int32 IGameDiplomacy::lGetGrievanceChangePerTurn(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
#ifdef _MSC_VER
    const auto player = static_cast<GameCore::PlayerTypes>(lua_tointeger(L, 2));
    lua_pushinteger(L, instance->GetGrievanceChangePerTurn(player, static_cast<GameCore::PlayerTypes>(lua_tointeger(L, 3))));
#else
    lua_pushinteger(L, instance->GetGrievanceChangePerTurn(static_cast<GameCore::PlayerTypes>(lua_tointeger(L, 2)), static_cast<GameCore::PlayerTypes>(lua_tointeger(L, 3))));
#endif
    return 1;
}

} // namespace GameCore::Cache::Lua::XP2

namespace GameCore::Cache::Lua::XP2 {

// Linux XP2 RVA 0x2812ac0
int32 IGameDiplomacy::lGetGrievanceLogEntries(lua_State * L) {
    auto* pkInstance = GetInstance(L, 1, true);
    PlayerTypes eTarget = static_cast<PlayerTypes>(lua_tointeger(L, 2));
    PlayerTypes eInitiator = static_cast<PlayerTypes>(lua_tointeger(L, 3));

    ::Lua::Table tAllGrievances = ::Lua::Table::Create(L, pkInstance->GetNumGrievanceLogEntries(), 0);
    uint tIndex = 0;
    int iCurrentRecord = 0;
    while (iCurrentRecord < pkInstance->GetNumGrievanceLogEntries()) {
        const auto* pkItem = pkInstance->GetGrievanceLogEntryByIndex(iCurrentRecord);
        if ((pkItem->m_eTarget == eTarget && pkItem->m_eInitiator == eInitiator) ||
            (pkItem->m_eTarget == eInitiator && pkItem->m_eInitiator == eTarget)) {
            ::Lua::Table tEvent = ::Lua::Table::Create(L, 0, 6);
            tAllGrievances[tIndex] = tEvent;
            tIndex++;

            tEvent["Target"] = static_cast<int>(pkItem->m_eTarget);
            tEvent["Initiator"] = static_cast<int>(pkItem->m_eInitiator);
            tEvent["Amount"] = pkItem->m_iAmount;
            tEvent["Turn"] = pkItem->m_iGameTurn;

            Localization::String szString = Localization::Lookup(pkItem->m_szDescriptionKey.c_str());
            if (!pkItem->m_szDescArgKey.IsEmpty()) {
                szString << pkItem->m_szDescArgKey.c_str();
            }
            tEvent["Description"] = szString.toUTF8();
        }
        iCurrentRecord++;
    }

    tAllGrievances.Push();
    return 1;
}

int32 IGameDiplomacy::lGetGrievanceChangeTooltip(lua_State* L) {
    auto* relations = GetInstance(L, 1, true);
    const auto target = static_cast<PlayerTypes>(lua_tointeger(L, 2));
    const auto initiator = static_cast<PlayerTypes>(lua_tointeger(L, 3));
    lua_pushstring(L, relations->GetGrievanceChangeTooltip(target, initiator).c_str());
    return 1;
}

} // namespace GameCore::Cache::Lua::XP2
