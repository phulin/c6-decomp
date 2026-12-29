#pragma once

#include "Reconstruction/inc/Libraries.hpp"

struct lua_State;

#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IFalloutManager.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Cache::Lua::XP2 {

class IGameFalloutManager : public GameCore::Cache::Lua::IGameFalloutManager {
public:
    // XP2 declaration 0x28121e0
    static void Register(lua_State * L);
    // XP2 declaration 0x2812250
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2812320
    static int32 lGetReactorAge(lua_State * L);
    // XP2 declaration 0x2812380
    static int32 lGetReactorAccidentThreshold(lua_State * L);
    // XP2 declaration 0x2812650
    static int32 lGetReactorCount(lua_State * L);
    // XP2 declaration 0x28123e0
    static int32 lGetReactorByIndex(lua_State * L);
};

} // namespace GameCore::Cache::Lua::XP2
