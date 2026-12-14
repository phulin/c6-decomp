#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"

namespace GameCore::Cache::Lua {

class IGameNationalParks : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameNationalParks, GameCore::Cache::Game::NationalParks> {
public:
    // Linux XP2 RVA 0x278b240
    static const char* GetTypeName() { return "CacheGameNationalParks"; }
    // XP2 declaration 0x2795470
    static void Register(lua_State * L);
    // Linux XP2 RVA 0x27954e0
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    // XP2 declaration 0x27954f0
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2795640
    static int32_t lIsNationalPark(lua_State * L);
    // XP2 declaration 0x27956d0
    static int32_t lGetNationalParkName(lua_State * L);
    // XP2 declaration 0x27957a0
    static int32_t lGetCount(lua_State * L);
    // XP2 declaration 0x27957d0
    static int32_t lGetAtIndex(lua_State * L);
    // XP2 declaration 0x2795830
    static int32_t lGetAtLocation(lua_State * L);
    // XP2 declaration 0x27958c0
    static int32_t lGetPossibleParkTiles(lua_State * L);
    // XP2 declaration 0x2795ae0
    static int32_t lEnumerateNationalParks(lua_State * L);
public:
    // XP2 declaration 0x2795f30
    IGameNationalParks();
};

} // namespace GameCore::Cache::Lua
