#pragma once

#include "Reconstruction/inc/Libraries.hpp"

struct lua_State;

#include "Civ6/Src/GameCore/Shared/XP1/Cache/Cache_Lua_ICityCulturalIdentity.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Cache::Lua::XP2 {

class ICityCulturalIdentity : public GameCore::Cache::Lua::ICityCulturalIdentity {
public:
    // XP2 declaration 0x280fc00
    static void Register(lua_State * L);
    // XP2 declaration 0x280fc70
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x280ff20
    static int32 lGetIdentitySourcesBreakdown(lua_State * L);
    // XP2 declaration 0x2810830
    static int32 lGetIdentitySourcesDetailedBreakdown(lua_State * L);
};

} // namespace GameCore::Cache::Lua::XP2
