#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::Lua::IGameHeroesManager
namespace GameCore::Cache::Lua {
class IGameHeroesManager : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager> {
public:
    // XP2 declaration 0x278fd90
    IGameHeroesManager();
    // XP2 declaration 0x278fae0
    static void Register(lua_State * L);
    // XP2 declaration 0x278fb60
    virtual void PushMethods(lua_State * L, int t);  // virtual slot 0
    // XP2 declaration 0x278fb50
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x278b220
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x278fdb0
    static int32 lGetUnitHeroClass(lua_State * L);
    // XP2 declaration 0x278fdc0
    static int32 lIsHeroDiscovered(lua_State * L);
    // XP2 declaration 0x278fdd0
    static int32 lGetHeroClaimPlayer(lua_State * L);
    // XP2 declaration 0x278fc80
    static int32 lGetHeroOriginCityID(lua_State * L);
    // XP2 declaration 0x278fd00
    static int32 lGetPlayerHeroOriginBuildingType(lua_State * L);
    // XP2 declaration 0x278fd50
    static int32 lGetHeroClassBaseCharges(lua_State * L);
};
}
#endif // XP2 scaffold
