#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedVirtualInstance.hpp"

namespace xp2::GameCore::Cache::Lua {

class IPlayerTechs : public GameCore::Lua::ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs">> {
public:
    // XP2 declaration 0x279e910
    static const char * GetTypeName();
    // XP2 declaration 0x27a81e0
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a8250
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a8260
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x27a8560
    // DWARF: static int32 lResearchQueue(lua_State * L);
    static int32_t lResearchQueue(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a85b0
    // DWARF: static int32 lResearchQueueAux(lua_State * L);
    static int32_t lResearchQueueAux(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a86b0
    // DWARF: static int32 lGetTurnsLeft(lua_State * L);
    static int32_t lGetTurnsLeft(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a86e0
    // DWARF: static int32 lGetTurnsToResearch(lua_State * L);
    static int32_t lGetTurnsToResearch(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a8730
    // DWARF: static int32 lGetResearchPath(lua_State * L);
    static int32_t lGetResearchPath(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a88b0
    // DWARF: static int32 lGetResearchQueue(lua_State * L);
    static int32_t lGetResearchQueue(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x27a8950
    IPlayerTechs();
protected:
    // XP2 declaration 0x27a8970
    // DWARF: static int32 lGetScienceYield(lua_State * L);
    static int32_t lGetScienceYield(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a8980
    // DWARF: static int32 lGetScienceYieldToolTip(lua_State * L);
    static int32_t lGetScienceYieldToolTip(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a8990
    // DWARF: static int32 lIsResearchingTech(lua_State * L);
    static int32_t lIsResearchingTech(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a89a0
    // DWARF: static int32 lGetResearchingTech(lua_State * L);
    static int32_t lGetResearchingTech(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a89b0
    // DWARF: static int32 lGetResearchCost(lua_State * L);
    static int32_t lGetResearchCost(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a89c0
    // DWARF: static int32 lGetResearchProgress(lua_State * L);
    static int32_t lGetResearchProgress(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a89d0
    // DWARF: static int32 lCanResearch(lua_State * L);
    static int32_t lCanResearch(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a89e0
    // DWARF: static int32 lHasTech(lua_State * L);
    static int32_t lHasTech(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a89f0
    // DWARF: static int32 lHasBoostBeenTriggered(lua_State * L);
    static int32_t lHasBoostBeenTriggered(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a8a00
    // DWARF: static int32 lCanTriggerBoost(lua_State * L);
    static int32_t lCanTriggerBoost(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a8a10
    // DWARF: static int32 lIsTechRevealed(lua_State * L);
    static int32_t lIsTechRevealed(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Cache::Lua
