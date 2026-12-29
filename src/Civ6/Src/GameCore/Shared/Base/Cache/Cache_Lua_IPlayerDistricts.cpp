#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IDistrict.h"
#include "Reconstruction/inc/GameCore/Cache/Lua/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerDistricts.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Districts.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.inl"
#include "Civ6/Src/GameCore/XP2/Cache/ReflectedIDContainer.inl"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerDistricts.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Districts.inl"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a3520
void IPlayerDistricts::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_BASE_CACHE("Cache_Lua_IPlayerDistricts.cpp"),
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

// Linux XP2 RVA 0x27a3750
int32 IPlayerDistricts::lFindID(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    GameCore::Cache::Lua::IDistrict::Push(L, instance->Find(lua_tointeger(L, 2)));
    return 1;
}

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

#ifdef _MSC_VER
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IDistrict.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"

namespace GameCore::Cache::Lua {

int32 IPlayerDistricts::lMembersAux(lua_State* L) {
    auto* collection = GetInstance(L, 1, true);
    int index = lua_tointeger(L, 2);
    const auto& list = collection->GetList();
    const auto* member = index ? list.NextIndex(&index) : list.BeginIndex(&index);
    if (!member) return 0;
    lua_pushinteger(L, index);
    IDistrict::Push(L, const_cast<District::Instance*>(member));
    return 2;
}

} // namespace GameCore::Cache::Lua
#endif
