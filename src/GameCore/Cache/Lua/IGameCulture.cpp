#include "Lua/Table.inl"
#include "GameCore/GameCulture/Reflection/CivicNode1.hpp"
#include "GameCore/Functions.hpp"
#include "auto/GameEffects/GreatPersonIndividualReference.inl"
#include "auto/GameCore/City/Districts.inl"
#include "auto/GameCore/City/Operations/Build.inl"
#include "GameCore/Cache/Lua/IGameCulture.hpp"
#include "Lua/Table.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedInstance.inl"
#include "au/GameCore/Cache/Lua/IGameCulture.cpp.h"

namespace GameCore::Cache::Lua {





// Linux XP2 RVA 0x278b370
void IGameCulture::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetActiveCivicNodes, 0, "lGetActiveCivicNodes", 0);
    lua_setfield(L, t, "GetActiveCivicNodes");
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x278b3b0
int32 IGameCulture::lGetActiveCivicNodes(lua_State * L) {
    auto create = ::Lua::Table::Create(L, 0, 0);
    auto& activeCivicNodes = GetInstance(L, 1, true)->GetActiveCivicNodes();
    auto* begin2 = activeCivicNodes.begin();
    auto* end2 = activeCivicNodes.end();
    GameCore::GameCulture::Reflection::CivicNode1 * it2 = const_cast<GameCore::GameCulture::Reflection::CivicNode1 *>(begin2);
    int i2 = 1;
    while (end2 != it2) {
        create[i2] = ExposeCivicNode(L, *it2);
        ++it2;
        ++i2;
    }
    create.Push();
    return 1;
}

} // namespace GameCore::Cache::Lua
