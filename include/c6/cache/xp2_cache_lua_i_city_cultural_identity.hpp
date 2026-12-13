#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::Lua::XP2::ICityCulturalIdentity
namespace GameCore::Cache::Lua::XP2 {
class ICityCulturalIdentity : public GameCore::Cache::Lua::ICityCulturalIdentity {
public:
    // XP2 declaration 0x28121c0
    ICityCulturalIdentity();
    // XP2 declaration 0x280fc00
    static void Register(lua_State * L);
    // XP2 declaration 0x280fc70
    virtual void PushMethods(lua_State * L, int t);  // virtual slot 0
protected:
    // XP2 declaration 0x280ff20
    static int32 lGetIdentitySourcesBreakdown(lua_State * L);
    // XP2 declaration 0x2810830
    static int32 lGetIdentitySourcesDetailedBreakdown(lua_State * L);
};
}
#endif // XP2 scaffold
