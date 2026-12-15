#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"

namespace GameCore::Lua {

class IUnitExperience : public GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitExperience, GameCore::Unit::Experience> {
public:
    static const char* GetTypeName();
    static void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2ce4190
    static int32_t lGetVeteranName(lua_State * L);
    // XP2 declaration 0x2ce41d0
    static int32_t lSetVeteranName(lua_State * L);
public:
    static void HandleMissingInstance(lua_State* L);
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
