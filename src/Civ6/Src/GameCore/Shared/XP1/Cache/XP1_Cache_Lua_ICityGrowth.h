#pragma once

#include "Reconstruction/inc/Libraries.hpp"

struct lua_State;

#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICityGrowth.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Cache::Lua::XP1 {

class ICityGrowth : public GameCore::Cache::Lua::ICityGrowth {
public:
    // XP2 declaration 0x280ddd0
    static void Register(lua_State * L);
    // XP2 declaration 0x280de40
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x280ded0
    static int32 lGetLoyaltyGrowthModifier(lua_State * L);
    // XP2 declaration 0x280dee0
    static int32 lGetAmenitiesFromGovernors(lua_State * L);
};

} // namespace GameCore::Cache::Lua::XP1
