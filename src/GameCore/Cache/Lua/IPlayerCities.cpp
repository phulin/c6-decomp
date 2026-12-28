#include "GameCore/PlotCoord.hpp"
#include "GameCore/Cache/Lua/IPlayerCities.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Player/Cities.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"
#include "au/GameCore/Cache/Lua/IPlayerCities.cpp.h"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x279e980
const char * IPlayerCities::GetTypeName() { return "CachePlayerCities"; }

// Linux XP2 RVA 0x279ecb0
void IPlayerCities::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x279ec40
void IPlayerCities::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerCities.cpp",
            28, 51, 0) IPlayerCities());
    }
}

// Linux XP2 RVA 0x279ecc0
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
    hks_pushnamedcclosure(L, lGetNextCapturedCity, 0, "lGetNextCapturedCity", 0);
    lua_setfield(L, t, "GetNextCapturedCity");
    hks_pushnamedcclosure(L, lGetFirstRangedAttackCity, 0, "lGetFirstRangedAttackCity", 0);
    lua_setfield(L, t, "GetFirstRangedAttackCity");
    hks_pushnamedcclosure(L, lFindClosest, 0, "lFindClosest", 0);
    lua_setfield(L, t, "FindClosest");
    hks_pushnamedcclosure(L, lIsCityWithinRange, 0, "lIsCityWithinRange", 0);
    lua_setfield(L, t, "IsCityWithinRange");
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x279ef10
int32 IPlayerCities::lGetCount(lua_State * L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->GetList().Size());
    return 1;
}

} // namespace GameCore::Cache::Lua
