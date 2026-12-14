#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedInstance.hpp"

namespace xp2::GameCore::Lua {

class IUnitExperience : public GameCore::Lua::ScopedInstance<xp2::Type<"GameCore::Lua::IUnitExperience, GameCore::Unit::Experience">> {
public:
    // XP2 declaration 0x2ce39d0
    static const char * GetTypeName();
    // XP2 declaration 0x2ce3fc0
    // DWARF: static void PushMethods(lua_State * L, int t);
    static void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x2ce4190
    // DWARF: static int32 lGetVeteranName(lua_State * L);
    static int32_t lGetVeteranName(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce41d0
    // DWARF: static int32 lSetVeteranName(lua_State * L);
    static int32_t lSetVeteranName(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2ce4280
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2ce4290
    // DWARF: static int32 lGetExperiencePoints(lua_State * L);
    static int32_t lGetExperiencePoints(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce42a0
    // DWARF: static int32 lGetExperienceForNextLevel(lua_State * L);
    static int32_t lGetExperienceForNextLevel(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce42b0
    // DWARF: static int32 lChangeExperience(lua_State * L);
    static int32_t lChangeExperience(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce42c0
    // DWARF: static int32 lSetExperienceLocked(lua_State * L);
    static int32_t lSetExperienceLocked(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce42d0
    // DWARF: static int32 lHasPromotion(lua_State * L);
    static int32_t lHasPromotion(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce42e0
    // DWARF: static int32 lSetPromotion(lua_State * L);
    static int32_t lSetPromotion(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce42f0
    // DWARF: static int32 lChangeStoredPromotions(lua_State * L);
    static int32_t lChangeStoredPromotions(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce4300
    // DWARF: static int32 lCanPromote(lua_State * L);
    static int32_t lCanPromote(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Lua
