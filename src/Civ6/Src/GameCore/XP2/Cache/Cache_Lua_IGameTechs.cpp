#include "CivTech/Libs/Lua/Lua_Types.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_GameTechs_Reflection.h"

#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"

#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Lua_IGameTechs.h"

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"

#include "CivTech/SDKSources/HavokScript/source/lua.h"

#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Techs.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Lua_IGameCulture.h"

#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IGame.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Instance.h"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2796960
void IGameTechs::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetActiveTechNodes, 0, "lGetActiveTechNodes", 0);
    lua_setfield(L, t, "GetActiveTechNodes");
}

// Linux XP2 RVA 0x2796af0
void IGameTechs::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x27969a0
int32 IGameTechs::lGetActiveTechNodes(lua_State * L) {
    auto tActiveTechNodesTable = ::Lua::Table::Create(L, 0, 0);
    auto* pkInstance = GetInstance(L, 1, true);

    int index = 1;
    for (const auto& kActiveTechNode : pkInstance->GetActiveTechNodes()) {
        auto tNodeTable = ExposeTechNode(L, kActiveTechNode);
        tActiveTechNodesTable[index++] = tNodeTable;
    }

    tActiveTechNodesTable.Push();
    return 1;
}

::Lua::Table IGameTechs::ExposeTechNode(lua_State* L, const Game::Techs::TechNode& node) {
    auto result = ::Lua::Table::Create(L, 0, 2);
    auto prereqs = ::Lua::Table::Create(L, node.m_vPrereqs.size(), 0);
    result["TechType"] = node.m_eType;
    result["Cost"] = node.m_xCost.AsInt();
    result["PrereqTechTypes"] = prereqs;
    int index = 1;
    for (auto type : node.m_vPrereqs) prereqs[index++] = type;
    return result;
}

} // namespace GameCore::Cache::Lua
