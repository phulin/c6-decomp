#include "GameCore/Cache/Player/Culture.hpp"
#include "GameCore/Cache/Lua/XP1/IPlayerCulture.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"
#include "au/GameCore/Cache/Lua/XP1/IPlayerCulture.cpp.h"

namespace GameCore::Cache::Lua::XP1 {



// Linux XP2 RVA 0x280f1e0
void IPlayerCulture::PushMethods(lua_State* L, int t) {
    GameCore::Cache::Lua::IPlayerCulture::PushMethods(L, t);
    hks_pushnamedcclosure(L, lGetPolicyToUnlock, 0, "lGetPolicyToUnlock", 0);
    lua_setfield(L, t, "GetPolicyToUnlock");
}

} // namespace GameCore::Cache::Lua::XP1

namespace GameCore::Cache::Lua::XP1 {



} // namespace GameCore::Cache::Lua::XP1
