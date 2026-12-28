#include "auto/GameCore/HashID.inl"
#include "GameCore/HashID.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Cache/Lua/Utility/Functions.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/ResourceTypes.hpp"
#include "GameCore/ResourceOwnershipTypes.hpp"
#include "GameCore/Lua/IPlayerResources.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Player/Resources.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"
#include "au/GameCore/Lua/IPlayerResources.cpp.h"

namespace GameCore::Lua {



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

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cdc3d0
int32 IPlayerResources::lGetResourceAmount(lua_State * L) {
    GameCore::HashID hashID(GameCore::Cache::Lua::Utility::GetTypeHash(L, 2));
    auto* instance = GetInstance(L, 1, true);
    lua_pushinteger(L, instance->GetResourceAmount(GameCore::Types::GetIndex(static_cast<GameCore::ResourceTypes>(hashID.ID)), static_cast<GameCore::ResourceOwnershipTypes>(0), true));
    return 1;
}

// Linux XP2 RVA 0x2cdc430
int32 IPlayerResources::lHasResource(lua_State * L) {
    GameCore::HashID hashID(GameCore::Cache::Lua::Utility::GetTypeHash(L, 2));
    auto* instance = GetInstance(L, 1, true);
    lua_pushboolean(L, instance->GetResourceAmount(GameCore::Types::GetIndex(static_cast<GameCore::ResourceTypes>(hashID.ID)), static_cast<GameCore::ResourceOwnershipTypes>(0), true) != 0);
    return 1;
}

} // namespace GameCore::Lua
