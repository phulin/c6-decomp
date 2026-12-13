#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::Lua::IInfluenceMap
namespace GameCore::Cache::Lua {
class IInfluenceMap : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IInfluenceMap, GameCore::Cache::AI::InfluenceMap> {
public:
    // XP2 declaration 0x2797800
    IInfluenceMap();
    // XP2 declaration 0x27976f0
    static void Register(lua_State * L);
    // XP2 declaration 0x2797770
    virtual void PushMethods(lua_State * L, int t);  // virtual slot 0
    // XP2 declaration 0x2797760
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2797920
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x27977b0
    static int32 lFind(lua_State * L);
};
}
#endif // XP2 scaffold
