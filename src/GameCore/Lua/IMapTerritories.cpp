#include "GameCore/Lua/IMapTerritories.hpp"
#include "GameCore/Map/Territory/Container.hpp"
#include "lua_State.hpp"
#include "au/GameCore/Lua/IMapTerritories.cpp.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ccead0
void IMapTerritories::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lMembers, "Members");
    RegisterMethod(L, lMembersAux, "MembersAux");
    RegisterMethod(L, lGetTerritory, "GetTerritory");
    RegisterMethod(L, lGetTerritoryAt, "GetTerritoryAt");
    RegisterMethod(L, lGetCount, "GetCount");
}

// Linux XP2 RVA 0x2ce9e50
const char * IMapTerritories::GetInstanceName() { return "Territories"; }

} // namespace GameCore::Lua
