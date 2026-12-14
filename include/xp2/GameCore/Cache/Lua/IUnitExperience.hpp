#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedVirtualInstance.hpp"

namespace xp2::GameCore::Cache::Lua {

class IUnitExperience : public GameCore::Lua::ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IUnitExperience, GameCore::Cache::Unit::Experience">> {
public:
    // XP2 declaration 0x27af6a0
    static const char * GetTypeName();
    // XP2 declaration 0x27b04f0
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27b0560
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27b0570
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x27b06c0
    // DWARF: static int32 lGetUnit(lua_State * L);
    static int32_t lGetUnit(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27b06f0
    // DWARF: static int32 lGetExperiencePoints(lua_State * L);
    static int32_t lGetExperiencePoints(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27b0720
    // DWARF: static int32 lGetExperienceForNextLevel(lua_State * L);
    static int32_t lGetExperienceForNextLevel(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27b0750
    // DWARF: static int32 lGetLevel(lua_State * L);
    static int32_t lGetLevel(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27b0780
    // DWARF: static int32 lHasPromotion(lua_State * L);
    static int32_t lHasPromotion(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27b07d0
    // DWARF: static int32 lGetPromotions(lua_State * L);
    static int32_t lGetPromotions(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27b08a0
    // DWARF: static int32 lGetVeteranName(lua_State * L);
    static int32_t lGetVeteranName(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x27b08d0
    IUnitExperience();
};

} // namespace xp2::GameCore::Cache::Lua
