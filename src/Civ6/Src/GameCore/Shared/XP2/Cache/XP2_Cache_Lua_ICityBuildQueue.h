#pragma once

#include "Reconstruction/inc/Libraries.hpp"

struct lua_State;

#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICityBuildQueue.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Cache::Lua::XP2 {

class ICityBuildQueue : public GameCore::Cache::Lua::ICityBuildQueue {
public:
    // XP2 declaration 0x280fad0
    static void Register(lua_State * L);
    // XP2 declaration 0x280fb40
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x280fb80
    static int32 lGetUnitResourceCost(lua_State * L);
};

} // namespace GameCore::Cache::Lua::XP2
