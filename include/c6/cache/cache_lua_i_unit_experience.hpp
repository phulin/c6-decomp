#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::Lua::IUnitExperience
namespace GameCore::Cache::Lua {
class IUnitExperience : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitExperience, GameCore::Cache::Unit::Experience> {
public:
    // XP2 declaration 0x27b08d0
    IUnitExperience();
    // XP2 declaration 0x27b04f0
    static void Register(lua_State * L);
    // XP2 declaration 0x27b0570
    virtual void PushMethods(lua_State * L, int t);  // virtual slot 0
    // XP2 declaration 0x27b0560
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x27af6a0
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x27b06c0
    static int32 lGetUnit(lua_State * L);
    // XP2 declaration 0x27b06f0
    static int32 lGetExperiencePoints(lua_State * L);
    // XP2 declaration 0x27b0720
    static int32 lGetExperienceForNextLevel(lua_State * L);
    // XP2 declaration 0x27b0750
    static int32 lGetLevel(lua_State * L);
    // XP2 declaration 0x27b0780
    static int32 lHasPromotion(lua_State * L);
    // XP2 declaration 0x27b07d0
    static int32 lGetPromotions(lua_State * L);
    // XP2 declaration 0x27b08a0
    static int32 lGetVeteranName(lua_State * L);
};
}
#endif // XP2 scaffold
