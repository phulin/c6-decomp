#pragma once

#include "Reconstruction/inc/Libraries.hpp"

struct lua_State;

#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IGameDiplomacy.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua::XP2 {

class IGameDiplomacy : public GameCore::Lua::IGameDiplomacy {
public:
    // XP2 declaration 0x2ceb120
    static void Register(lua_State * L);
    // XP2 declaration 0x2ceb190
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2ceb230
    static int32 lGetGrievanceLogEntries(lua_State * L);
    // XP2 declaration 0x2ceb5a0
    static int32 lGetGrievanceChangePerTurn(lua_State * L);
    // XP2 declaration 0x2ceb600
    static int32 lGetGrievanceChangeTooltip(lua_State * L);
};

} // namespace GameCore::Lua::XP2

#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "CivTech/Libs/Lua/Lua_Types.h"
#include "Reconstruction/inc/Localization/String.hpp"

namespace GameCore::Lua {

template<class Relations>
int PushGrievanceLog(lua_State* L, Relations* relations) {
    const auto first = static_cast<PlayerTypes>(lua_tointeger(L, 2));
    const auto second = static_cast<PlayerTypes>(lua_tointeger(L, 3));
    auto log = ::Lua::Table::Create(L, relations->GetNumGrievanceLogEntries(), 0);
    unsigned int next = 0;
    for (int i = 0; i < relations->GetNumGrievanceLogEntries(); ++i) {
        const auto* item = relations->GetGrievanceLogEntryByIndex(i);
        if (!(item->m_eTarget == first && item->m_eInitiator == second) &&
            !(item->m_eTarget == second && item->m_eInitiator == first)) continue;
        auto row = ::Lua::Table::Create(L, 0, 6);
        log[next++] = row;
        row["Target"] = static_cast<int>(item->m_eTarget);
        row["Initiator"] = static_cast<int>(item->m_eInitiator);
        row["Amount"] = item->m_iAmount;
        row["Turn"] = item->m_iGameTurn;
        auto text = Localization::Lookup(item->m_szDescriptionKey.c_str());
        if (!item->m_szDescArgKey.IsEmpty()) text << item->m_szDescArgKey.c_str();
        row["Description"] = text.toUTF8();
    }
    log.Push();
    return 1;
}

} // namespace GameCore::Lua
