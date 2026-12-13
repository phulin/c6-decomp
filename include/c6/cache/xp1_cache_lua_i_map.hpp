#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::Lua::XP1::IMap
namespace GameCore::Cache::Lua::XP1 {
class IMap : public GameCore::Cache::Lua::IMap {
public:
    // XP2 declaration 0x280ebf0
    IMap();
    // XP2 declaration 0x280e970
    static void Register(lua_State * L);
    // XP2 declaration 0x280e9e0
    virtual void RegisterMembers(lua_State * L);  // virtual slot 0
protected:
    // XP2 declaration 0x280ea00
    static int32 lGetContinentPlotsLoyalty(lua_State * L);
};
}
#endif // XP2 scaffold
