#include "GameCore/Cache/Player/Culture.hpp"
#include "GameCore/Cache/Lua/XP1/IPlayerCulture.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"

namespace GameCore::Cache::Lua::XP1 {

// Linux XP2 RVA 0x280f170
void IPlayerCulture::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP1/Cache/XP1_Cache_Lua_IPlayerCulture.cpp",
            19, 51, 0) IPlayerCulture());
    }
}

// Linux XP2 RVA 0x280f1e0
void IPlayerCulture::PushMethods(lua_State* L, int t) {
    GameCore::Cache::Lua::IPlayerCulture::PushMethods(L, t);
    hks_pushnamedcclosure(L, lGetPolicyToUnlock, 0, "lGetPolicyToUnlock", 0);
    lua_setfield(L, t, "GetPolicyToUnlock");
}

} // namespace GameCore::Cache::Lua::XP1

namespace GameCore::Cache::Lua::XP1 {

// Linux XP2 RVA 0x280f240
int32 IPlayerCulture::lGetPolicyToUnlock(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Culture::GetPolicyToUnlock);
}

} // namespace GameCore::Cache::Lua::XP1
