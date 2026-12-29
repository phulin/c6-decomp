#pragma once

#include "Reconstruction/inc/Libraries.hpp"

struct lua_State;

#include "Civ6/Src/GameCore/Shared/XP1/Cache/XP1_Cache_Lua_IGame.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Cache::Lua::XP2 {

class IGame : public GameCore::Cache::Lua::XP1::IGame {
public:
    // XP2 declaration 0x2812670
    static void Register(lua_State * L);
    // XP2 declaration 0x28126e0
    virtual void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2812700
    static int32 lGetWorldCongress(lua_State * L);
};

} // namespace GameCore::Cache::Lua::XP2
