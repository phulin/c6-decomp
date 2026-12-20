#include "GameCore/Lua/IPlayerCities.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Lua/ICity.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedInstance.inl"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cd61f0
const char * IPlayerCities::GetTypeName() { return "PlayerCities"; }

// Linux XP2 RVA 0x2cd68d0
void IPlayerCities::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2cd62e0
void IPlayerCities::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lMembersAux, 0, "lMembersAux", 0);
    hks_pushnamedcclosure(L, lMembers, 1, "lMembers", 0);
    lua_setfield(L, t, "Members");
    hks_pushnamedcclosure(L, lGetCount, 0, "lGetCount", 0);
    lua_setfield(L, t, "GetCount");
    hks_pushnamedcclosure(L, lFindID, 0, "lFindID", 0);
    lua_setfield(L, t, "FindID");
    hks_pushnamedcclosure(L, lGetCapitalCity, 0, "lGetCapitalCity", 0);
    lua_setfield(L, t, "GetCapitalCity");
    hks_pushnamedcclosure(L, lGetOriginalCapitalCity, 0, "lGetOriginalCapitalCity", 0);
    lua_setfield(L, t, "GetOriginalCapitalCity");
    hks_pushnamedcclosure(L, lFindClosest, 0, "lFindClosest", 0);
    lua_setfield(L, t, "FindClosest");
    hks_pushnamedcclosure(L, lCreate, 0, "lCreate", 0);
    lua_setfield(L, t, "Create");
    hks_pushnamedcclosure(L, lDestroy, 0, "lDestroy", 0);
    lua_setfield(L, t, "Destroy");
    hks_pushnamedcclosure(L, lIsValidFoundLocation, 0, "lIsValidFoundLocation", 0);
    lua_setfield(L, t, "IsValidFoundLocation");
}

// Linux XP2 RVA 0x2cd6530
int32 IPlayerCities::lMembers(lua_State* L) {
    lua_pushvalue(L, -10003);
    lua_pushvalue(L, 1);
    lua_pushinteger(L, 0);
    return 3;
}

} // namespace GameCore::Lua
