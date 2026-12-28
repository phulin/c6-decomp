#include "auto/GameCore/HashID.inl"
#include "GameCore/HashID.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Cache/Lua/Utility/Functions.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/ResourceTypes.hpp"
#include "GameCore/Lua/IMapPlot.hpp"
#include "GameCore/Lua/Functions.hpp"
#include "GameCore/Cache/Lua/IPlayerResources.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Player/Resources.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"
#include "au/GameCore/Cache/Lua/IPlayerResources.cpp.h"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x279e920
const char * IPlayerResources::GetTypeName() { return "CachePlayerResources"; }

// Linux XP2 RVA 0x27a6e60
void IPlayerResources::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x27a6df0
void IPlayerResources::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerResources.cpp",
            28, 51, 0) IPlayerResources());
    }
}

// Linux XP2 RVA 0x27a6e70
void IPlayerResources::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetResourceAmount, 0, "lGetResourceAmount", 0);
    lua_setfield(L, t, "GetResourceAmount");
    hks_pushnamedcclosure(L, lHasResource, 0, "lHasResource", 0);
    lua_setfield(L, t, "HasResource");
    hks_pushnamedcclosure(L, lGetExportedResourceAmount, 0, "lGetExportedResourceAmount", 0);
    lua_setfield(L, t, "GetExportedResourceAmount");
    hks_pushnamedcclosure(L, lHasExportedResource, 0, "lHasExportedResource", 0);
    lua_setfield(L, t, "HasExportedResource");
    hks_pushnamedcclosure(L, lGetResourceAllocationCities, 0, "lGetResourceAllocationCities", 0);
    lua_setfield(L, t, "GetResourceAllocationCities");
    hks_pushnamedcclosure(L, lGetCityResourceAllocations, 0, "lGetCityResourceAllocations", 0);
    lua_setfield(L, t, "GetCityResourceAllocations");
    hks_pushnamedcclosure(L, lIsResourceVisible, 0, "lIsResourceVisible", 0);
    lua_setfield(L, t, "IsResourceVisible");
    hks_pushnamedcclosure(L, lIsResourceExtractableAt, 0, "lIsResourceExtractableAt", 0);
    lua_setfield(L, t, "IsResourceExtractableAt");
    hks_pushnamedcclosure(L, lGetResourcesExtractedByCity, 0, "lGetResourcesExtractedByCity", 0);
    lua_setfield(L, t, "GetResourcesExtractedByCity");
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a7730
int32 IPlayerResources::lIsResourceVisible(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Resources::IsResourceVisible);
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a70d0
int32 IPlayerResources::lGetExportedResourceAmount(lua_State * L) {
    GameCore::HashID hashID(GameCore::Cache::Lua::Utility::GetTypeHash(L, 2));
    auto* instance = GetInstance(L, 1, true);
    lua_pushinteger(L, instance->GetExportedResourceAmount(GameCore::Types::GetIndex(static_cast<GameCore::ResourceTypes>(hashID.ID))));
    return 1;
}

// Linux XP2 RVA 0x27a7010
int32 IPlayerResources::lGetResourceAmount(lua_State * L) {
    GameCore::HashID hashID(GameCore::Cache::Lua::Utility::GetTypeHash(L, 2));
    auto* instance = GetInstance(L, 1, true);
    lua_pushinteger(L, instance->GetResourceAmount(GameCore::Types::GetIndex(static_cast<GameCore::ResourceTypes>(hashID.ID))));
    return 1;
}

// Linux XP2 RVA 0x27a7130
int32 IPlayerResources::lHasExportedResource(lua_State * L) {
    GameCore::HashID hashID(GameCore::Cache::Lua::Utility::GetTypeHash(L, 2));
    auto* instance = GetInstance(L, 1, true);
    lua_pushboolean(L, instance->HasExportedResource(GameCore::Types::GetIndex(static_cast<GameCore::ResourceTypes>(hashID.ID))));
    return 1;
}

// Linux XP2 RVA 0x27a7070
int32 IPlayerResources::lHasResource(lua_State * L) {
    GameCore::HashID hashID(GameCore::Cache::Lua::Utility::GetTypeHash(L, 2));
    auto* instance = GetInstance(L, 1, true);
    lua_pushboolean(L, instance->HasResource(GameCore::Types::GetIndex(static_cast<GameCore::ResourceTypes>(hashID.ID))));
    return 1;
}

} // namespace GameCore::Cache::Lua
