#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedVirtualInstance.hpp"

namespace xp2::GameCore::Cache::Lua {

class IPlayerResources : public GameCore::Lua::ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IPlayerResources, GameCore::Cache::Player::Resources">> {
public:
    // XP2 declaration 0x279e920
    static const char * GetTypeName();
    // XP2 declaration 0x27a6df0
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a6e60
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a6e70
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x27a7010
    // DWARF: static int32 lGetResourceAmount(lua_State * L);
    static int32_t lGetResourceAmount(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a7070
    // DWARF: static int32 lHasResource(lua_State * L);
    static int32_t lHasResource(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a70d0
    // DWARF: static int32 lGetExportedResourceAmount(lua_State * L);
    static int32_t lGetExportedResourceAmount(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a7130
    // DWARF: static int32 lHasExportedResource(lua_State * L);
    static int32_t lHasExportedResource(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a7190
    // DWARF: static int32 lGetResourceAllocationCities(lua_State * L);
    static int32_t lGetResourceAllocationCities(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a72d0
    // DWARF: static int32 lGetCityResourceAllocations(lua_State * L);
    static int32_t lGetCityResourceAllocations(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a7400
    // DWARF: static int32 lIsResourceExtractableAt(lua_State * L);
    static int32_t lIsResourceExtractableAt(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a7450
    // DWARF: static int32 lGetResourcesExtractedByCity(lua_State * L);
    static int32_t lGetResourcesExtractedByCity(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x27a7710
    IPlayerResources();
protected:
    // XP2 declaration 0x27a7730
    // DWARF: static int32 lIsResourceVisible(lua_State * L);
    static int32_t lIsResourceVisible(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Cache::Lua
