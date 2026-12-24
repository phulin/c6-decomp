#include "GameCore/Lua/IPlayerResources.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Player/Resources.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cd62a0
const char * IPlayerResources::GetTypeName() { return "PlayerResources"; }

// Linux XP2 RVA 0x2cdc350
void IPlayerResources::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2cdc2e0
void IPlayerResources::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerResources.cpp",
            28, 51, 0) IPlayerResources());
    }
}

// Linux XP2 RVA 0x2cdc360
void IPlayerResources::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetResourceAmount, 0, "lGetResourceAmount", 0);
    lua_setfield(L, t, "GetResourceAmount");
    hks_pushnamedcclosure(L, lHasResource, 0, "lHasResource", 0);
    lua_setfield(L, t, "HasResource");
}

} // namespace GameCore::Lua
