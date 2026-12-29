#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/HashID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Reconstruction/inc/GameCore/Cache/Lua/Utility/Functions.hpp"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerResources.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.parts/ScopedVirtualInstance.inl"
#include "au/GameCore/Lua/IPlayerResources.cpp.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cdc2e0
void IPlayerResources::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_BASE_LUA("Lua_IPlayerResources.cpp"),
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
