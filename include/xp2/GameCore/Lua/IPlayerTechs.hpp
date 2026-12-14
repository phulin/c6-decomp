#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedInstance.hpp"

namespace xp2::GameCore::Lua {

class IPlayerTechs : public GameCore::Lua::ScopedInstance<xp2::Type<"GameCore::Lua::IPlayerTechs, GameCore::Player::Techs">> {
public:
    // XP2 declaration 0x2cd6220
    static const char * GetTypeName();
    // XP2 declaration 0x2cdcc30
    // DWARF: static void PushMethods(lua_State * L, int t);
    static void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x2cdcf60
    // DWARF: static int32 lResearchQueue(lua_State * L);
    static int32_t lResearchQueue(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdcfb0
    // DWARF: static int32 lResearchQueueAux(lua_State * L);
    static int32_t lResearchQueueAux(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdd080
    // DWARF: static int32 lGetTurnsLeft(lua_State * L);
    static int32_t lGetTurnsLeft(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdd0b0
    // DWARF: static int32 lGetTurnsToResearch(lua_State * L);
    static int32_t lGetTurnsToResearch(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdd100
    // DWARF: static int32 lSetResearchingTech(lua_State * L);
    static int32_t lSetResearchingTech(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2cdd240
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2cdd250
    // DWARF: static int32 lGetScienceYield(lua_State * L);
    static int32_t lGetScienceYield(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdd260
    // DWARF: static int32 lIsResearchingTech(lua_State * L);
    static int32_t lIsResearchingTech(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdd270
    // DWARF: static int32 lGetResearchingTech(lua_State * L);
    static int32_t lGetResearchingTech(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdd280
    // DWARF: static int32 lGetResearchCost(lua_State * L);
    static int32_t lGetResearchCost(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdd290
    // DWARF: static int32 lGetResearchProgress(lua_State * L);
    static int32_t lGetResearchProgress(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdd2a0
    // DWARF: static int32 lCanResearch(lua_State * L);
    static int32_t lCanResearch(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdd2b0
    // DWARF: static int32 lHasTech(lua_State * L);
    static int32_t lHasTech(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdd2c0
    // DWARF: static int32 lSetTech(lua_State * L);
    static int32_t lSetTech(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdd2d0
    // DWARF: static int32 lHasBoostBeenTriggered(lua_State * L);
    static int32_t lHasBoostBeenTriggered(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdd2e0
    // DWARF: static int32 lTriggerBoost(lua_State * L);
    static int32_t lTriggerBoost(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdd2f0
    // DWARF: static int32 lReverseBoost(lua_State * L);
    static int32_t lReverseBoost(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdd300
    // DWARF: static int32 lSetResearchProgress(lua_State * L);
    static int32_t lSetResearchProgress(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdd310
    // DWARF: static int32 lChangeCurrentResearchProgress(lua_State * L);
    static int32_t lChangeCurrentResearchProgress(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Lua
