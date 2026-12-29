#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "CivTech/Libs/Lua/Lua_Types.parts/Table.inl"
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
