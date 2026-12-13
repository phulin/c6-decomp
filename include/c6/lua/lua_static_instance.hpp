#pragma once

#if 0 // XP2 scaffold
// GameCore::Lua::StaticInstance<GameCore::Lua::IAutoplayManager, GameCore::Game::Autoplay::Manager>
namespace GameCore::Lua {
class StaticInstance<GameCore::Lua::IAutoplayManager, GameCore::Game::Autoplay::Manager> : public GameCore::Lua::MethodWrapper<GameCore::Lua::IAutoplayManager, GameCore::Game::Autoplay::Manager> {
private:
    /* template argument Derived = GameCore::Lua::IAutoplayManager */
    /* template argument InstanceType = GameCore::Game::Autoplay::Manager */
public:
    // XP2 declaration 0x2ce8f30
    static void Register(lua_State * L);
    // No separate body
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x2ce9960
    static int pRegister(lua_State * L);
    // XP2 declaration 0x2ca0770
    static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticInstance<GameCore::Lua::ICities, GameCore::Map::CityContainer>
namespace GameCore::Lua {
class StaticInstance<GameCore::Lua::ICities, GameCore::Map::CityContainer> : public GameCore::Lua::MethodWrapper<GameCore::Lua::ICities, GameCore::Map::CityContainer> {
private:
    /* template argument Derived = GameCore::Lua::ICities */
    /* template argument InstanceType = GameCore::Map::CityContainer */
public:
    // XP2 declaration 0x2ce8e90
    static void Register(lua_State * L);
    // No separate body
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x2ce9470
    static int pRegister(lua_State * L);
    // XP2 declaration 0x2ca1030
    static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticInstance<GameCore::Lua::ICombatManager, GameCore::Combat::Manager>
namespace GameCore::Lua {
class StaticInstance<GameCore::Lua::ICombatManager, GameCore::Combat::Manager> : public GameCore::Lua::MethodWrapper<GameCore::Lua::ICombatManager, GameCore::Combat::Manager> {
private:
    /* template argument Derived = GameCore::Lua::ICombatManager */
    /* template argument InstanceType = GameCore::Combat::Manager */
public:
    // XP2 declaration 0x2ce8f00
    static void Register(lua_State * L);
    // No separate body
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x2ce97e0
    static int pRegister(lua_State * L);
    // XP2 declaration 0x2ca8160
    static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticInstance<GameCore::Lua::IDealManager, GameCore::Diplomacy::Deal::Manager>
namespace GameCore::Lua {
class StaticInstance<GameCore::Lua::IDealManager, GameCore::Diplomacy::Deal::Manager> : public GameCore::Lua::MethodWrapper<GameCore::Lua::IDealManager, GameCore::Diplomacy::Deal::Manager> {
private:
    /* template argument Derived = GameCore::Lua::IDealManager */
    /* template argument InstanceType = GameCore::Diplomacy::Deal::Manager */
public:
    // XP2 declaration 0x2ce8f20
    static void Register(lua_State * L);
    // No separate body
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x2ce98e0
    static int pRegister(lua_State * L);
    // XP2 declaration 0x2cab780
    static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticInstance<GameCore::Lua::IGameCapabilities, GameCore::Game::Capabilities::Manager>
namespace GameCore::Lua {
class StaticInstance<GameCore::Lua::IGameCapabilities, GameCore::Game::Capabilities::Manager> : public GameCore::Lua::MethodWrapper<GameCore::Lua::IGameCapabilities, GameCore::Game::Capabilities::Manager> {
private:
    /* template argument Derived = GameCore::Lua::IGameCapabilities */
    /* template argument InstanceType = GameCore::Game::Capabilities::Manager */
public:
    // XP2 declaration 0x2ce8f50
    static void Register(lua_State * L);
    // No separate body
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x2ce9a60
    static int pRegister(lua_State * L);
    // XP2 declaration 0x2d3e8a0
    static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticInstance<GameCore::Lua::IGameClimate, GameCore::Game::Climate::Manager>
namespace GameCore::Lua {
class StaticInstance<GameCore::Lua::IGameClimate, GameCore::Game::Climate::Manager> : public GameCore::Lua::MethodWrapper<GameCore::Lua::IGameClimate, GameCore::Game::Climate::Manager> {
private:
    /* template argument Derived = GameCore::Lua::IGameClimate */
    /* template argument InstanceType = GameCore::Game::Climate::Manager */
public:
    // XP2 declaration 0x2ce8fb0
    static void Register(lua_State * L);
    // No separate body
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x2ce9d60
    static int pRegister(lua_State * L);
    // XP2 declaration 0x2cb72f0
    static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticInstance<GameCore::Lua::IGameConfiguration, GameCore::Configuration::Game::Instance>
namespace GameCore::Lua {
class StaticInstance<GameCore::Lua::IGameConfiguration, GameCore::Configuration::Game::Instance> : public GameCore::Lua::MethodWrapper<GameCore::Lua::IGameConfiguration, GameCore::Configuration::Game::Instance> {
private:
    /* template argument Derived = GameCore::Lua::IGameConfiguration */
    /* template argument InstanceType = GameCore::Configuration::Game::Instance */
public:
    // XP2 declaration 0x2ce8ed0
    static void Register(lua_State * L);
    // No separate body
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x2ce9670
    static int pRegister(lua_State * L);
    // XP2 declaration 0x2cb7890
    static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticInstance<GameCore::Lua::IGameRandomEvents, GameCore::Game::RandomEvents>
namespace GameCore::Lua {
class StaticInstance<GameCore::Lua::IGameRandomEvents, GameCore::Game::RandomEvents> : public GameCore::Lua::MethodWrapper<GameCore::Lua::IGameRandomEvents, GameCore::Game::RandomEvents> {
private:
    /* template argument Derived = GameCore::Lua::IGameRandomEvents */
    /* template argument InstanceType = GameCore::Game::RandomEvents */
public:
    // XP2 declaration 0x2ce8f60
    static void Register(lua_State * L);
    // No separate body
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x2ce9ae0
    static int pRegister(lua_State * L);
    // XP2 declaration 0x2cbeb00
    static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticInstance<GameCore::Lua::IGameSummary, GameCore::GameSummary::Instance>
namespace GameCore::Lua {
class StaticInstance<GameCore::Lua::IGameSummary, GameCore::GameSummary::Instance> : public GameCore::Lua::MethodWrapper<GameCore::Lua::IGameSummary, GameCore::GameSummary::Instance> {
private:
    /* template argument Derived = GameCore::Lua::IGameSummary */
    /* template argument InstanceType = GameCore::GameSummary::Instance */
public:
    // XP2 declaration 0x2ce8ea0
    static void Register(lua_State * L);
    // No separate body
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x2ce94f0
    static int pRegister(lua_State * L);
    // XP2 declaration 0x2cc02a0
    static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticInstance<GameCore::Lua::IHallofFame, GameCore::GameSummary::Instance>
namespace GameCore::Lua {
class StaticInstance<GameCore::Lua::IHallofFame, GameCore::GameSummary::Instance> : public GameCore::Lua::MethodWrapper<GameCore::Lua::IHallofFame, GameCore::GameSummary::Instance> {
private:
    /* template argument Derived = GameCore::Lua::IHallofFame */
    /* template argument InstanceType = GameCore::GameSummary::Instance */
public:
    // XP2 declaration 0x2ce8eb0
    static void Register(lua_State * L);
    // No separate body
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x2ce9570
    static int pRegister(lua_State * L);
    // XP2 declaration 0x2cc31e0
    static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticInstance<GameCore::Lua::IMap, GameCore::Map::Instance>
namespace GameCore::Lua {
class StaticInstance<GameCore::Lua::IMap, GameCore::Map::Instance> : public GameCore::Lua::MethodWrapper<GameCore::Lua::IMap, GameCore::Map::Instance> {
private:
    /* template argument Derived = GameCore::Lua::IMap */
    /* template argument InstanceType = GameCore::Map::Instance */
public:
    // XP2 declaration 0x2ce8e00
    static void Register(lua_State * L);
    // No separate body
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x2ce8ff0
    static int pRegister(lua_State * L);
    // XP2 declaration 0x2cc4ab0
    static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticInstance<GameCore::Lua::IMapAreaBuilder, GameCore::Map::Area::Builder>
namespace GameCore::Lua {
class StaticInstance<GameCore::Lua::IMapAreaBuilder, GameCore::Map::Area::Builder> : public GameCore::Lua::MethodWrapper<GameCore::Lua::IMapAreaBuilder, GameCore::Map::Area::Builder> {
private:
    /* template argument Derived = GameCore::Lua::IMapAreaBuilder */
    /* template argument InstanceType = GameCore::Map::Area::Builder */
public:
    // XP2 declaration 0x2ce8e60
    static void Register(lua_State * L);
    // No separate body
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x2ce92f0
    static int pRegister(lua_State * L);
    // XP2 declaration 0x2cc55c0
    static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticInstance<GameCore::Lua::IMapAreas, GameCore::Map::Area::Container>
namespace GameCore::Lua {
class StaticInstance<GameCore::Lua::IMapAreas, GameCore::Map::Area::Container> : public GameCore::Lua::MethodWrapper<GameCore::Lua::IMapAreas, GameCore::Map::Area::Container> {
private:
    /* template argument Derived = GameCore::Lua::IMapAreas */
    /* template argument InstanceType = GameCore::Map::Area::Container */
public:
    // XP2 declaration 0x2ce8e10
    static void Register(lua_State * L);
    // No separate body
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x2ce9070
    static int pRegister(lua_State * L);
    // XP2 declaration 0x2cc5890
    static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticInstance<GameCore::Lua::IMapConfiguration, GameCore::Configuration::Map::Instance>
namespace GameCore::Lua {
class StaticInstance<GameCore::Lua::IMapConfiguration, GameCore::Configuration::Map::Instance> : public GameCore::Lua::MethodWrapper<GameCore::Lua::IMapConfiguration, GameCore::Configuration::Map::Instance> {
private:
    /* template argument Derived = GameCore::Lua::IMapConfiguration */
    /* template argument InstanceType = GameCore::Configuration::Map::Instance */
public:
    // XP2 declaration 0x2ce8ee0
    static void Register(lua_State * L);
    // No separate body
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x2ce96f0
    static int pRegister(lua_State * L);
    // XP2 declaration 0x2cc5c40
    static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticInstance<GameCore::Lua::IMapFeatureManager, GameCore::Map::Feature::Manager>
namespace GameCore::Lua {
class StaticInstance<GameCore::Lua::IMapFeatureManager, GameCore::Map::Feature::Manager> : public GameCore::Lua::MethodWrapper<GameCore::Lua::IMapFeatureManager, GameCore::Map::Feature::Manager> {
private:
    /* template argument Derived = GameCore::Lua::IMapFeatureManager */
    /* template argument InstanceType = GameCore::Map::Feature::Manager */
public:
    // XP2 declaration 0x2ce8f90
    static void Register(lua_State * L);
    // No separate body
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x2ce9c60
    static int pRegister(lua_State * L);
    // XP2 declaration 0x2cc69c0
    static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticInstance<GameCore::Lua::IMapImprovementBuilder, GameCore::Map::Improvement::Builder>
namespace GameCore::Lua {
class StaticInstance<GameCore::Lua::IMapImprovementBuilder, GameCore::Map::Improvement::Builder> : public GameCore::Lua::MethodWrapper<GameCore::Lua::IMapImprovementBuilder, GameCore::Map::Improvement::Builder> {
private:
    /* template argument Derived = GameCore::Lua::IMapImprovementBuilder */
    /* template argument InstanceType = GameCore::Map::Improvement::Builder */
public:
    // XP2 declaration 0x2ce8e20
    static void Register(lua_State * L);
    // No separate body
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x2ce90f0
    static int pRegister(lua_State * L);
    // XP2 declaration 0x2cc6bb0
    static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticInstance<GameCore::Lua::IMapResourceBuilder, GameCore::Map::Resource::Builder>
namespace GameCore::Lua {
class StaticInstance<GameCore::Lua::IMapResourceBuilder, GameCore::Map::Resource::Builder> : public GameCore::Lua::MethodWrapper<GameCore::Lua::IMapResourceBuilder, GameCore::Map::Resource::Builder> {
private:
    /* template argument Derived = GameCore::Lua::IMapResourceBuilder */
    /* template argument InstanceType = GameCore::Map::Resource::Builder */
public:
    // XP2 declaration 0x2ce8e30
    static void Register(lua_State * L);
    // No separate body
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x2ce9170
    static int pRegister(lua_State * L);
    // XP2 declaration 0x2ccae70
    static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticInstance<GameCore::Lua::IMapRiverManager, GameCore::Map::River::Manager>
namespace GameCore::Lua {
class StaticInstance<GameCore::Lua::IMapRiverManager, GameCore::Map::River::Manager> : public GameCore::Lua::MethodWrapper<GameCore::Lua::IMapRiverManager, GameCore::Map::River::Manager> {
private:
    /* template argument Derived = GameCore::Lua::IMapRiverManager */
    /* template argument InstanceType = GameCore::Map::River::Manager */
public:
    // XP2 declaration 0x2ce8f80
    static void Register(lua_State * L);
    // No separate body
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x2ce9be0
    static int pRegister(lua_State * L);
    // XP2 declaration 0x2ccc3a0
    static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticInstance<GameCore::Lua::IMapRouteBuilder, GameCore::Map::Route::Builder>
namespace GameCore::Lua {
class StaticInstance<GameCore::Lua::IMapRouteBuilder, GameCore::Map::Route::Builder> : public GameCore::Lua::MethodWrapper<GameCore::Lua::IMapRouteBuilder, GameCore::Map::Route::Builder> {
private:
    /* template argument Derived = GameCore::Lua::IMapRouteBuilder */
    /* template argument InstanceType = GameCore::Map::Route::Builder */
public:
    // XP2 declaration 0x2ce8e40
    static void Register(lua_State * L);
    // No separate body
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x2ce91f0
    static int pRegister(lua_State * L);
    // XP2 declaration 0x2ccc690
    static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticInstance<GameCore::Lua::IMapRoutes, GameCore::Map::Route::Manager>
namespace GameCore::Lua {
class StaticInstance<GameCore::Lua::IMapRoutes, GameCore::Map::Route::Manager> : public GameCore::Lua::MethodWrapper<GameCore::Lua::IMapRoutes, GameCore::Map::Route::Manager> {
private:
    /* template argument Derived = GameCore::Lua::IMapRoutes */
    /* template argument InstanceType = GameCore::Map::Route::Manager */
public:
    // XP2 declaration 0x2ce8fd0
    static void Register(lua_State * L);
    // No separate body
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x2ce9e60
    static int pRegister(lua_State * L);
    // XP2 declaration 0x2ccc7a0
    static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticInstance<GameCore::Lua::IMapStartPositioner, GameCore::Map::StartPositioner>
namespace GameCore::Lua {
class StaticInstance<GameCore::Lua::IMapStartPositioner, GameCore::Map::StartPositioner> : public GameCore::Lua::MethodWrapper<GameCore::Lua::IMapStartPositioner, GameCore::Map::StartPositioner> {
private:
    /* template argument Derived = GameCore::Lua::IMapStartPositioner */
    /* template argument InstanceType = GameCore::Map::StartPositioner */
public:
    // XP2 declaration 0x2ce8e70
    static void Register(lua_State * L);
    // No separate body
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x2ce9370
    static int pRegister(lua_State * L);
    // XP2 declaration 0x2ccd650
    static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticInstance<GameCore::Lua::IMapTerrainBuilder, GameCore::Map::Terrain::Builder>
namespace GameCore::Lua {
class StaticInstance<GameCore::Lua::IMapTerrainBuilder, GameCore::Map::Terrain::Builder> : public GameCore::Lua::MethodWrapper<GameCore::Lua::IMapTerrainBuilder, GameCore::Map::Terrain::Builder> {
private:
    /* template argument Derived = GameCore::Lua::IMapTerrainBuilder */
    /* template argument InstanceType = GameCore::Map::Terrain::Builder */
public:
    // XP2 declaration 0x2ce8e50
    static void Register(lua_State * L);
    // No separate body
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x2ce9270
    static int pRegister(lua_State * L);
    // XP2 declaration 0x2cce610
    static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticInstance<GameCore::Lua::IMapTerrainManager, GameCore::Map::Terrain::Manager>
namespace GameCore::Lua {
class StaticInstance<GameCore::Lua::IMapTerrainManager, GameCore::Map::Terrain::Manager> : public GameCore::Lua::MethodWrapper<GameCore::Lua::IMapTerrainManager, GameCore::Map::Terrain::Manager> {
private:
    /* template argument Derived = GameCore::Lua::IMapTerrainManager */
    /* template argument InstanceType = GameCore::Map::Terrain::Manager */
public:
    // XP2 declaration 0x2ce8f70
    static void Register(lua_State * L);
    // No separate body
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x2ce9b60
    static int pRegister(lua_State * L);
    // XP2 declaration 0x2ccea40
    static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticInstance<GameCore::Lua::IMapTerritories, GameCore::Map::Territory::Container>
namespace GameCore::Lua {
class StaticInstance<GameCore::Lua::IMapTerritories, GameCore::Map::Territory::Container> : public GameCore::Lua::MethodWrapper<GameCore::Lua::IMapTerritories, GameCore::Map::Territory::Container> {
private:
    /* template argument Derived = GameCore::Lua::IMapTerritories */
    /* template argument InstanceType = GameCore::Map::Territory::Container */
public:
    // XP2 declaration 0x2ce8fc0
    static void Register(lua_State * L);
    // No separate body
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x2ce9de0
    static int pRegister(lua_State * L);
    // XP2 declaration 0x2ccecd0
    static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticInstance<GameCore::Lua::INotificationManager, GameCore::Reporting::Notification::Manager>
namespace GameCore::Lua {
class StaticInstance<GameCore::Lua::INotificationManager, GameCore::Reporting::Notification::Manager> : public GameCore::Lua::MethodWrapper<GameCore::Lua::INotificationManager, GameCore::Reporting::Notification::Manager> {
private:
    /* template argument Derived = GameCore::Lua::INotificationManager */
    /* template argument InstanceType = GameCore::Reporting::Notification::Manager */
public:
    // XP2 declaration 0x2ce8f10
    static void Register(lua_State * L);
    // No separate body
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x2ce9860
    static int pRegister(lua_State * L);
    // XP2 declaration 0x2cd1080
    static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticInstance<GameCore::Lua::IPlayerVisibilityManager, GameCore::Map::Player::Visibility::Manager>
namespace GameCore::Lua {
class StaticInstance<GameCore::Lua::IPlayerVisibilityManager, GameCore::Map::Player::Visibility::Manager> : public GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerVisibilityManager, GameCore::Map::Player::Visibility::Manager> {
private:
    /* template argument Derived = GameCore::Lua::IPlayerVisibilityManager */
    /* template argument InstanceType = GameCore::Map::Player::Visibility::Manager */
public:
    // XP2 declaration 0x2ce8ec0
    static void Register(lua_State * L);
    // No separate body
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x2ce95f0
    static int pRegister(lua_State * L);
    // XP2 declaration 0x2cdf330
    static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticInstance<GameCore::Lua::ITunerManager, GameCore::Tuner::Manager>
namespace GameCore::Lua {
class StaticInstance<GameCore::Lua::ITunerManager, GameCore::Tuner::Manager> : public GameCore::Lua::MethodWrapper<GameCore::Lua::ITunerManager, GameCore::Tuner::Manager> {
private:
    /* template argument Derived = GameCore::Lua::ITunerManager */
    /* template argument InstanceType = GameCore::Tuner::Manager */
public:
    // XP2 declaration 0x2ce8fa0
    static void Register(lua_State * L);
    // No separate body
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x2ce9ce0
    static int pRegister(lua_State * L);
    // XP2 declaration 0x2d3ec90
    static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticInstance<GameCore::Lua::IUnitManager, GameCore::Unit::Manager>
namespace GameCore::Lua {
class StaticInstance<GameCore::Lua::IUnitManager, GameCore::Unit::Manager> : public GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitManager, GameCore::Unit::Manager> {
private:
    /* template argument Derived = GameCore::Lua::IUnitManager */
    /* template argument InstanceType = GameCore::Unit::Manager */
public:
    // XP2 declaration 0x2ce8ef0
    static void Register(lua_State * L);
    // No separate body
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x2ce9760
    static int pRegister(lua_State * L);
    // XP2 declaration 0x2ce5970
    static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticInstance<GameCore::Lua::IUnits, GameCore::Map::UnitContainer>
namespace GameCore::Lua {
class StaticInstance<GameCore::Lua::IUnits, GameCore::Map::UnitContainer> : public GameCore::Lua::MethodWrapper<GameCore::Lua::IUnits, GameCore::Map::UnitContainer> {
private:
    /* template argument Derived = GameCore::Lua::IUnits */
    /* template argument InstanceType = GameCore::Map::UnitContainer */
public:
    // XP2 declaration 0x2ce8e80
    static void Register(lua_State * L);
    // No separate body
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x2ce93f0
    static int pRegister(lua_State * L);
    // XP2 declaration 0x2ce74b0
    static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticInstance<GameCore::Lua::IWorldBuilderManager, GameCore::WorldBuilder::Manager>
namespace GameCore::Lua {
class StaticInstance<GameCore::Lua::IWorldBuilderManager, GameCore::WorldBuilder::Manager> : public GameCore::Lua::MethodWrapper<GameCore::Lua::IWorldBuilderManager, GameCore::WorldBuilder::Manager> {
private:
    /* template argument Derived = GameCore::Lua::IWorldBuilderManager */
    /* template argument InstanceType = GameCore::WorldBuilder::Manager */
public:
    // XP2 declaration 0x2ce8f40
    static void Register(lua_State * L);
    // XP2 declaration 0x2d421b0
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x2ce99e0
    static int pRegister(lua_State * L);
    // XP2 declaration 0x2d411f0
    static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticInstance<GameCore::Lua::IWorldBuilderManager_Inactive, GameCore::WorldBuilder::Manager>
namespace GameCore::Lua {
class StaticInstance<GameCore::Lua::IWorldBuilderManager_Inactive, GameCore::WorldBuilder::Manager> : public GameCore::Lua::MethodWrapper<GameCore::Lua::IWorldBuilderManager_Inactive, GameCore::WorldBuilder::Manager> {
private:
    /* template argument Derived = GameCore::Lua::IWorldBuilderManager_Inactive */
    /* template argument InstanceType = GameCore::WorldBuilder::Manager */
public:
    // XP2 declaration 0x2ce8fe0
    static void Register(lua_State * L);
    // No separate body
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x2ce9ee0
    static int pRegister(lua_State * L);
    // XP2 declaration 0x2d420c0
    static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
};
}
#endif // XP2 scaffold
