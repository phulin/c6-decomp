#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"

namespace GameCore::Cache::Lua {

class IPlayerTechs : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs> {
public:
    // Linux XP2 RVA 0x279e910
    static const char* GetTypeName() { return "CachePlayerTechs"; }
    // XP2 declaration 0x27a81e0
    static void Register(lua_State * L);
    // Linux XP2 RVA 0x27a8250
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    // XP2 declaration 0x27a8260
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x27a8560
    static int32_t lResearchQueue(lua_State * L);
    // XP2 declaration 0x27a85b0
    static int32_t lResearchQueueAux(lua_State * L);
    // XP2 declaration 0x27a86b0
    static int32_t lGetTurnsLeft(lua_State * L);
    // XP2 declaration 0x27a86e0
    static int32_t lGetTurnsToResearch(lua_State * L);
    // XP2 declaration 0x27a8730
    static int32_t lGetResearchPath(lua_State * L);
    // XP2 declaration 0x27a88b0
    static int32_t lGetResearchQueue(lua_State * L);
public:
    // XP2 declaration 0x27a8950
    IPlayerTechs();
protected:
    // XP2 declaration 0x27a8970
    static int32_t lGetScienceYield(lua_State * L);
    // XP2 declaration 0x27a8980
    static int32_t lGetScienceYieldToolTip(lua_State * L);
    // XP2 declaration 0x27a8990
    static int32_t lIsResearchingTech(lua_State * L);
    // XP2 declaration 0x27a89a0
    static int32_t lGetResearchingTech(lua_State * L);
    // XP2 declaration 0x27a89b0
    static int32_t lGetResearchCost(lua_State * L);
    // XP2 declaration 0x27a89c0
    static int32_t lGetResearchProgress(lua_State * L);
    // XP2 declaration 0x27a89d0
    static int32_t lCanResearch(lua_State * L);
    // XP2 declaration 0x27a89e0
    static int32_t lHasTech(lua_State * L);
    // XP2 declaration 0x27a89f0
    static int32_t lHasBoostBeenTriggered(lua_State * L);
    // XP2 declaration 0x27a8a00
    static int32_t lCanTriggerBoost(lua_State * L);
    // XP2 declaration 0x27a8a10
    static int32_t lIsTechRevealed(lua_State * L);
};

} // namespace GameCore::Cache::Lua
