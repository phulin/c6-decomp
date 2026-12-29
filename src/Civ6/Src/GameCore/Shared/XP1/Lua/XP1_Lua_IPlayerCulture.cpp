#include "Civ6/Src/GameCore/Shared/XP1/Lua/XP1_Lua_IPlayerCulture.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.parts/ScopedVirtualInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "au/GameCore/Lua/XP1/IPlayerCulture.cpp.h"

namespace GameCore::Lua::XP1 {

// Linux XP2 RVA 0x2ceaad0
void IPlayerCulture::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_XP1_LUA("XP1_Lua_IPlayerCulture.cpp"),
            27, 51, 0) IPlayerCulture());
    }
}

// Linux XP2 RVA 0x2ceab40
void IPlayerCulture::PushMethods(lua_State* L, int t) {
    GameCore::Lua::IPlayerCulture::PushMethods(L, t);
    hks_pushnamedcclosure(L, lGetPolicyToUnlock, 0, "lGetPolicyToUnlock", 0);
    lua_setfield(L, t, "GetPolicyToUnlock");
}

} // namespace GameCore::Lua::XP1
