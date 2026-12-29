#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Player { class Resources; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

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

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Resources.h"
namespace GameCore::Cache::Lua {
inline const char * IPlayerResources::GetTypeName() { return "CachePlayerResources"; }
}

namespace GameCore::Cache::Lua {
inline int32 IPlayerResources::lIsResourceVisible(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Resources::IsResourceVisible);
}
}
