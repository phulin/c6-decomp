#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IDistrict.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IDefinitions.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerDistricts.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Districts.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "CivTech/SDKSources/HavokScript/source/lua.h"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "Civ6/Src/GameCore/XP2/Cache/ReflectedIDContainer.h"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a3520
void IPlayerDistricts::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_GAME_FILE(R"(Shared\Base\Cache\Cache_Lua_IPlayerDistricts.cpp)", "Shared/Base/Cache/Cache_Lua_IPlayerDistricts.cpp"),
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

// Linux XP2 RVA 0x27a3750
int32 IPlayerDistricts::lFindID(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    GameCore::Cache::Lua::IDistrict::Push(L, instance->Find(lua_tointeger(L, 2)));
    return 1;
}

// Linux XP2 RVA 0x27a3710
int32 IPlayerDistricts::lGetCount(lua_State * L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->GetList().Size());
    return 1;
}

// Linux XP2 RVA 0x27a36e0
int32 IPlayerDistricts::lMembers(lua_State * L) {
    lua_pushvalue(L, -10003);
    lua_pushvalue(L, 1);
    lua_pushinteger(L, 0);
    return 3;
}

} // namespace GameCore::Cache::Lua

#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a3650
int32 IPlayerDistricts::lMembersAux(lua_State* L) {
    Player::Districts* pkInstance = GetInstance(L, 1, true);
    int index = lua_tointeger(L, 2);

    const District::Instance* pkDistrict;
    if (index == 0) {
        pkDistrict = pkInstance->GetList().BeginIndex(&index);
    } else {
        pkDistrict = pkInstance->GetList().NextIndex(&index);
    }

    if (pkDistrict) {
        lua_pushinteger(L, index);
        IDistrict::Push(L, const_cast<District::Instance*>(pkDistrict));
        return 2;
    }
    return 0;
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a3590
void IPlayerDistricts::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
