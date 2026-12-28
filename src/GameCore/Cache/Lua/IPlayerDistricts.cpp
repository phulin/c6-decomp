#include "GameCore/Cache/Lua/IDistrict.hpp"
#include "GameCore/Cache/Lua/Functions.hpp"
#include "GameCore/Cache/Lua/IPlayerDistricts.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Player/Districts.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"
#include "au/GameCore/Cache/Lua/IPlayerDistricts.cpp.h"

namespace GameCore::Cache::Lua {





// Linux XP2 RVA 0x27a3520
void IPlayerDistricts::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerDistricts.cpp",
            27, 51, 0) IPlayerDistricts());
    }
}

// Linux XP2 RVA 0x27a35a0
void IPlayerDistricts::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lMembersAux, 0, "lMembersAux", 0);
    hks_pushnamedcclosure(L, lMembers, 1, "lMembers", 0);
    lua_setfield(L, t, "Members");
    hks_pushnamedcclosure(L, lGetCount, 0, "lGetCount", 0);
    lua_setfield(L, t, "GetCount");
    hks_pushnamedcclosure(L, lFindID, 0, "lFindID", 0);
    lua_setfield(L, t, "FindID");
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a3750
int32 IPlayerDistricts::lFindID(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    GameCore::Cache::Lua::IDistrict::Push(L, instance->Find(lua_tointeger(L, 2)));
    return 1;
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a3710
int32 IPlayerDistricts::lGetCount(lua_State * L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->GetList().Size());
    return 1;
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a36e0
int32 IPlayerDistricts::lMembers(lua_State * L) {
    lua_pushvalue(L, -10003);
    lua_pushvalue(L, 1);
    lua_pushinteger(L, 0);
    return 3;
}

} // namespace GameCore::Cache::Lua
