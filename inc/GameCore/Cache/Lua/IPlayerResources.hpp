#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::Player { class Resources; }
struct lua_State;

#include "GameCore/Lua/ScopedVirtualInstance.hpp"
#include "int32.hpp"

namespace GameCore::Cache::Lua {

class IPlayerResources : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerResources, GameCore::Cache::Player::Resources> {
public:
    // XP2 declaration 0x27a6df0
    static void Register(lua_State * L);
    // XP2 declaration 0x27a6e70
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x27a6e60
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x279e920
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x27a7010
    static int32 lGetResourceAmount(lua_State * L);
    // XP2 declaration 0x27a7070
    static int32 lHasResource(lua_State * L);
    // XP2 declaration 0x27a70d0
    static int32 lGetExportedResourceAmount(lua_State * L);
    // XP2 declaration 0x27a7130
    static int32 lHasExportedResource(lua_State * L);
    // XP2 declaration 0x27a7190
    static int32 lGetResourceAllocationCities(lua_State * L);
    // XP2 declaration 0x27a72d0
    static int32 lGetCityResourceAllocations(lua_State * L);
    // XP2 declaration 0x27a7400
    static int32 lIsResourceExtractableAt(lua_State * L);
    // XP2 declaration 0x27a7730
    static int32 lIsResourceVisible(lua_State * L);
    // XP2 declaration 0x27a7450
    static int32 lGetResourcesExtractedByCity(lua_State * L);
};

} // namespace GameCore::Cache::Lua
