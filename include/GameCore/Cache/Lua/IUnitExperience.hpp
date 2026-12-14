#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"

namespace GameCore::Cache::Lua {

class IUnitExperience : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitExperience, GameCore::Cache::Unit::Experience> {
public:
    // Linux XP2 RVA 0x27af6a0
    static const char* GetTypeName() { return "CacheUnitExperience"; }
    // XP2 declaration 0x27b04f0
    static void Register(lua_State * L);
    // Linux XP2 RVA 0x27b0560
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    // XP2 declaration 0x27b0570
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x27b06c0
    static int32_t lGetUnit(lua_State * L);
    // XP2 declaration 0x27b06f0
    static int32_t lGetExperiencePoints(lua_State * L);
    // XP2 declaration 0x27b0720
    static int32_t lGetExperienceForNextLevel(lua_State * L);
    // XP2 declaration 0x27b0750
    static int32_t lGetLevel(lua_State * L);
    // XP2 declaration 0x27b0780
    static int32_t lHasPromotion(lua_State * L);
    // XP2 declaration 0x27b07d0
    static int32_t lGetPromotions(lua_State * L);
    // XP2 declaration 0x27b08a0
    static int32_t lGetVeteranName(lua_State * L);
public:
    // XP2 declaration 0x27b08d0
    IUnitExperience();
};

} // namespace GameCore::Cache::Lua
