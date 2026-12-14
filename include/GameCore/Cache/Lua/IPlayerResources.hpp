#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"

namespace GameCore::Cache::Lua {

class IPlayerResources : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerResources, GameCore::Cache::Player::Resources> {
public:
    // Linux XP2 RVA 0x279e920
    static const char* GetTypeName() { return "CachePlayerResources"; }
    // XP2 declaration 0x27a6df0
    static void Register(lua_State * L);
    // Linux XP2 RVA 0x27a6e60
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    // XP2 declaration 0x27a6e70
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x27a7010
    static int32_t lGetResourceAmount(lua_State * L);
    // XP2 declaration 0x27a7070
    static int32_t lHasResource(lua_State * L);
    // XP2 declaration 0x27a70d0
    static int32_t lGetExportedResourceAmount(lua_State * L);
    // XP2 declaration 0x27a7130
    static int32_t lHasExportedResource(lua_State * L);
    // XP2 declaration 0x27a7190
    static int32_t lGetResourceAllocationCities(lua_State * L);
    // XP2 declaration 0x27a72d0
    static int32_t lGetCityResourceAllocations(lua_State * L);
    // XP2 declaration 0x27a7400
    static int32_t lIsResourceExtractableAt(lua_State * L);
    // XP2 declaration 0x27a7450
    static int32_t lGetResourcesExtractedByCity(lua_State * L);
public:
    // XP2 declaration 0x27a7710
    IPlayerResources();
protected:
    // XP2 declaration 0x27a7730
    static int32_t lIsResourceVisible(lua_State * L);
};

} // namespace GameCore::Cache::Lua
