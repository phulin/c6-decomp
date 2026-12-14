#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"

namespace GameCore::Lua {

class IUnitExperience : public GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitExperience, GameCore::Unit::Experience> {
public:
    // Linux XP2 RVA 0x2ce39d0
    static const char* GetTypeName() { return "Unit::Experience"; }
    static void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2ce4190
    static int32_t lGetVeteranName(lua_State * L);
    // XP2 declaration 0x2ce41d0
    static int32_t lSetVeteranName(lua_State * L);
public:
    // Linux XP2 RVA 0x2ce4280
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
protected:
    static int32_t lGetExperiencePoints(lua_State * L);
    static int32_t lGetExperienceForNextLevel(lua_State * L);
    static int32_t lChangeExperience(lua_State * L);
    static int32_t lSetExperienceLocked(lua_State * L);
    static int32_t lHasPromotion(lua_State * L);
    static int32_t lSetPromotion(lua_State * L);
    static int32_t lChangeStoredPromotions(lua_State * L);
    static int32_t lCanPromote(lua_State * L);
};

} // namespace GameCore::Lua
