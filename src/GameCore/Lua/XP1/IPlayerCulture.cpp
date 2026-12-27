#include "GameCore/Lua/XP1/IPlayerCulture.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"
#include "GameCore/Player/Culture.hpp"
#include "au/GameCore/Lua/XP1/IPlayerCulture.cpp.h"

namespace GameCore::Lua::XP1 {

// Linux XP2 RVA 0x2ceaad0
void IPlayerCulture::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP1/Lua/XP1_Lua_IPlayerCulture.cpp",
            27, 51, 0) IPlayerCulture());
    }
}

// Linux XP2 RVA 0x2ceab40
void IPlayerCulture::PushMethods(lua_State* L, int t) {
    GameCore::Lua::IPlayerCulture::PushMethods(L, t);
    hks_pushnamedcclosure(L, lGetPolicyToUnlock, 0, "lGetPolicyToUnlock", 0);
    lua_setfield(L, t, "GetPolicyToUnlock");
}

// Linux XP2 RVA 0x2ceaba0
int32 IPlayerCulture::lGetPolicyToUnlock(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Player::Culture::GetPolicyToUnlock);
}

} // namespace GameCore::Lua::XP1
