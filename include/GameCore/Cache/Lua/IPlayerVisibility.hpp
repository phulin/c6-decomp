#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"

namespace GameCore::Cache::Lua {

class IPlayerVisibility : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerVisibility, GameCore::Lua::PlayerReference> {
public:
    // XP2 declaration 0x27a9fa0
    static void Register(lua_State * L);
protected:
    // XP2 declaration 0x27aa020
    static int pRegister(lua_State * L);
public:
    // XP2 declaration 0x27aa0e0
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x27aa1d0
    static int32_t lIsRevealed(lua_State * L);
    // XP2 declaration 0x27aa260
    static int32_t lIsVisible(lua_State * L);
    // XP2 declaration 0x27aa2f0
    static int32_t lIsUnitVisible(lua_State * L);
    // XP2 declaration 0x27aa350
    static int32_t lGetState(lua_State * L);
    // XP2 declaration 0x27aa3e0
    static int32_t lGetLayerValue(lua_State * L);
public:
    // Linux XP2 RVA 0x27aa470
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    // XP2 declaration 0x27aa4c0
    IPlayerVisibility();
    // Linux XP2 RVA 0x27aa910
    static const char* GetTypeName() { return "CachePlayerVisibility"; }
};

} // namespace GameCore::Cache::Lua
