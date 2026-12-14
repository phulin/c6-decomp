#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"

namespace GameCore::Lua {

class IPlayerTechs : public GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerTechs, GameCore::Player::Techs> {
public:
    // Linux XP2 RVA 0x2cd6220
    static const char* GetTypeName() { return "PlayerTechs"; }
    // XP2 declaration 0x2cdcc30
    static void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2cdcf60
    static int32_t lResearchQueue(lua_State * L);
    // XP2 declaration 0x2cdcfb0
    static int32_t lResearchQueueAux(lua_State * L);
    // XP2 declaration 0x2cdd080
    static int32_t lGetTurnsLeft(lua_State * L);
    // XP2 declaration 0x2cdd0b0
    static int32_t lGetTurnsToResearch(lua_State * L);
    // XP2 declaration 0x2cdd100
    static int32_t lSetResearchingTech(lua_State * L);
public:
    // Linux XP2 RVA 0x2cdd240
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
protected:
    // XP2 declaration 0x2cdd250
    static int32_t lGetScienceYield(lua_State * L);
    // XP2 declaration 0x2cdd260
    static int32_t lIsResearchingTech(lua_State * L);
    // XP2 declaration 0x2cdd270
    static int32_t lGetResearchingTech(lua_State * L);
    // XP2 declaration 0x2cdd280
    static int32_t lGetResearchCost(lua_State * L);
    // XP2 declaration 0x2cdd290
    static int32_t lGetResearchProgress(lua_State * L);
    // XP2 declaration 0x2cdd2a0
    static int32_t lCanResearch(lua_State * L);
    // XP2 declaration 0x2cdd2b0
    static int32_t lHasTech(lua_State * L);
    // XP2 declaration 0x2cdd2c0
    static int32_t lSetTech(lua_State * L);
    // XP2 declaration 0x2cdd2d0
    static int32_t lHasBoostBeenTriggered(lua_State * L);
    // XP2 declaration 0x2cdd2e0
    static int32_t lTriggerBoost(lua_State * L);
    // XP2 declaration 0x2cdd2f0
    static int32_t lReverseBoost(lua_State * L);
    // XP2 declaration 0x2cdd300
    static int32_t lSetResearchProgress(lua_State * L);
    // XP2 declaration 0x2cdd310
    static int32_t lChangeCurrentResearchProgress(lua_State * L);
};

} // namespace GameCore::Lua
