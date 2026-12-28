#include "Lua/Table.inl"
#include "GameCore/GameTechs/Reflection/TechNode1.hpp"
#include "GameCore/Functions.hpp"
#include "auto/GameEffects/GreatPersonIndividualReference.inl"
#include "auto/GameCore/City/Districts.inl"
#include "auto/GameCore/City/Operations/Build.inl"
#include "GameCore/Cache/Lua/IGameTechs.hpp"
#include "Lua/Table.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedInstance.inl"
#include "au/GameCore/Cache/Lua/IGameTechs.cpp.h"

namespace GameCore::Cache::Lua {





// Linux XP2 RVA 0x2796960
void IGameTechs::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetActiveTechNodes, 0, "lGetActiveTechNodes", 0);
    lua_setfield(L, t, "GetActiveTechNodes");
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27969a0
int32 IGameTechs::lGetActiveTechNodes(lua_State * L) {
    auto create = ::Lua::Table::Create(L, 0, 0);
    auto& activeTechNodes = GetInstance(L, 1, true)->GetActiveTechNodes();
    auto* begin2 = activeTechNodes.begin();
    auto* end2 = activeTechNodes.end();
    GameCore::GameTechs::Reflection::TechNode1 * it2 = const_cast<GameCore::GameTechs::Reflection::TechNode1 *>(begin2);
    int i2 = 1;
    while (end2 != it2) {
        create[i2] = ExposeTechNode(L, *it2);
        ++it2;
        ++i2;
    }
    create.Push();
    return 1;
}

} // namespace GameCore::Cache::Lua
